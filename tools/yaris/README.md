# 2020 EU Yaris (TOYOTA_YARIS, SecOC, radar ACC) on a comma four

What this branch adds on top of sunnypilot, and the files that stay on the device.

## In the code

- `opendbc_repo` points to [ggajoch/opendbc](https://github.com/ggajoch/opendbc), branch `yaris-dev`:
  1. openpilot longitudinal on SecOC radar-ACC cars: radar tester present + PCS_HUD in panda safety,
     the radar's SecOC heartbeats (0x283/0x344) and its idle frames sent while it is disabled
  2. distance and LKAS buttons read from the camera (bus 1, 0x101): distance = personality,
     LKAS short = speed limit assist, LKAS long (1 s) = MADS
  3. the cluster/HUD road sign shows openpilot's speed limit (`CarControlSP.hudSpeedLimit`)
  4. ARS510 radar ACC target as a radar point (ds-sebastian/ars510-radar, MIT)
- Speed limit assist button mode (`speed_limit_assist.py`): the set speed is the ceiling, LKAS short switches SLA,
  cruise off turns it off, RES restores it, SET starts without it. The road sign shows SLA's target while it is on,
  the set speed when it has no speed limit yet, and nothing while it is off.
- The onroad UI draws the radar lead with stock ACC too.

## On the device, outside the repo

- `continue.sh` here is the template for `/data/continue.sh` (Mapbox token from `/data/secrets.env`).
- `esim_keeper.py` keeps the Orange eSIM profile enabled (ICCID in `/data/esim_keeper/target_iccid`).
- SecOC key: `/data/params/d/SecOCKey` (never in git).
