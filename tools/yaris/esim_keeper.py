#!/usr/bin/env python3
# esim_keeper: keeps the Orange eSIM profile enabled on a comma four despite the Webbing eUICC auto-fallback.
# The fallback fires ~10 s after the new profile registers and on every modem reset; switching the radio off
# right at registration for 45 s stops it until the next reset (found 2026-11-22, see 03-esim.md).
# Remove once comma puts the eUICC into "manual" mode (commaai/openpilot#34924).
# Pause: touch /data/esim_keeper/disable. Log: /data/esim_keeper/keeper.log
# Started from /data/continue.sh:
#   PYTHONPATH=/data/openpilot nohup /usr/local/venv/bin/python /data/openpilot/tools/yaris/esim_keeper.py >/dev/null 2>&1 &
import fcntl
import json
import os
import time

# shortcut: uses private LPA internals (_client, _acquire_lock, _reset_modem); recheck after openpilot updates
from openpilot.common.esim.lpa import (LPA, es10x_command, encode_tlv, string_to_tbcd, require_tag,
                                       TAG_ENABLE_PROFILE, TAG_OK, TAG_ICCID, TAG_STATUS)

# the Orange "flex" ICCID stays out of git: one line in /data/esim_keeper/target_iccid
TARGET_ICCID = open("/data/esim_keeper/target_iccid").read().strip()
WEBBING_PREFIX = "8985235"
DIR = "/data/esim_keeper"
LOG = f"{DIR}/keeper.log"
MODEM_STATE = "/dev/shm/modem"
RADIO_OFF_S = 45
ENABLE_OK = (0x00, 0x02)  # ok, profileNotInDisabledState


def log(msg):
  if os.path.exists(LOG) and os.path.getsize(LOG) > 1_000_000:
    os.replace(LOG, LOG + ".1")
  with open(LOG, "a") as f:
    f.write(f"{time.strftime('%F %T')} {msg}\n")


def modem_state():
  try:
    with open(MODEM_STATE) as f:
      return json.load(f)
  except (OSError, ValueError):
    return {}


def at(c, cmd):
  """AT command -> response lines, None on any error (port gone, ERROR, timeout)."""
  try:
    return c.query(cmd)
  except Exception:
    return None


def registered(c):
  line = next((l for l in at(c, "AT+CREG?") or [] if l.startswith("+CREG:")), "")
  fields = line.split(":", 1)[-1].split(",")
  return len(fields) > 1 and fields[1].strip() in ("1", "5"), line


def wait_modem(c, timeout=40):
  t0 = time.monotonic()
  while not os.path.exists("/dev/modem_at0") or at(c, "ATE0") is None:
    if time.monotonic() - t0 > timeout:
      raise RuntimeError("modem did not come back after reset")
    time.sleep(0.2)
    if os.path.exists("/dev/modem_at0"):
      c._ensure_serial(reconnect=True)


def switch_with_radio_trick(lpa):
  c = lpa._client
  with lpa._acquire_lock():  # modem.py backs off while we hold it
    try:
      c._reset_modem()  # the eUICC sits in catBusy after boot; a fresh modem start clears it
      c.open_isdr()
      inner = encode_tlv(TAG_OK, encode_tlv(TAG_ICCID, string_to_tbcd(TARGET_ICCID))) + b'\x01\x01\x00'  # refreshFlag=0
      resp = es10x_command(c, encode_tlv(TAG_ENABLE_PROFILE, inner))
      code = require_tag(require_tag(resp, TAG_ENABLE_PROFILE, "EnableProfileResponse"), TAG_STATUS, "status")[0]
      at(c, f"AT+CCHC={c.channel}")
      c.channel = None
      if code not in ENABLE_OK:
        raise RuntimeError(f"EnableProfile status {code}")

      c._reset_modem()  # restart the UICC on the target profile
      wait_modem(c)
      iccid = " ".join(at(c, "AT+QCCID") or [])
      if TARGET_ICCID not in iccid:
        raise RuntimeError(f"after reset the card reports {iccid!r}")

      t0 = time.monotonic()
      while not (reg := registered(c))[0]:
        if time.monotonic() - t0 > 90:
          raise RuntimeError(f"no registration within 90 s ({reg[1]})")
        time.sleep(0.3)
      at(c, "AT+CFUN=4")
      log(f"registered ({reg[1]}), radio off for {RADIO_OFF_S} s")
      time.sleep(RADIO_OFF_S)
    finally:
      if c.channel:
        at(c, f"AT+CCHC={c.channel}")
        c.channel = None
      at(c, "AT+CFUN=1")  # never leave the radio off


def main():
  os.makedirs(DIR, exist_ok=True)
  lock = open(f"{DIR}/keeper.lock", "w")
  try:
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
  except OSError:
    return  # another keeper is running

  log("start")
  lpa = LPA()
  attempts, next_try, notified = 0, 0.0, True
  while True:
    time.sleep(5)
    if os.path.exists(f"{DIR}/disable"):
      continue
    s = modem_state()
    iccid = s.get("iccid", "")

    if iccid == TARGET_ICCID and s.get("state") == "CONNECTED":
      if attempts:
        log(f"connected on Orange, ip {s.get('ip_address')}")
        attempts = 0
      if not notified:  # each switch queues enable/disable notifications on the eUICC; send them once online
        notified = True
        try:
          lpa.process_notifications()
          log("eUICC notifications sent")
        except Exception as e:
          log(f"notifications failed: {e!r}")
      continue

    if not iccid.startswith(WEBBING_PREFIX) or time.monotonic() < next_try:
      continue
    attempts += 1
    log(f"on Webbing ({s.get('state')}, {s.get('registration')}), switching to Orange, attempt {attempts}")
    try:
      switch_with_radio_trick(lpa)
      log("radio back on, waiting for modem.py to connect")
      notified = False
    except Exception as e:
      log(f"attempt failed: {e!r}")
    next_try = time.monotonic() + 60 * min(attempts, 10)  # 1 min, 2 min, ... at most 10 min between attempts


if __name__ == "__main__":
  main()
