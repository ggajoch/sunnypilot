#!/usr/bin/env bash
# /data/continue.sh for the 2020 EU Yaris comma four. It lives outside the repo, so updates don't touch it:
#   cp /data/openpilot/tools/yaris/continue.sh /data/continue.sh
# Secrets stay out of git:
#   /data/secrets.env               MAPBOX_TOKEN='pk...'   (navd routes straight through api.mapbox.com)
#   /data/esim_keeper/target_iccid  the Orange eSIM ICCID   (see esim_keeper.py)

[ -f /data/secrets.env ] && set -a && . /data/secrets.env && set +a

# eSIM: re-enable the Orange profile after the eUICC's auto-fallback to Webbing
if [ -f /data/esim_keeper/target_iccid ]; then
  PYTHONPATH=/data/openpilot nohup /usr/local/venv/bin/python /data/openpilot/tools/yaris/esim_keeper.py >/dev/null 2>&1 </dev/null &
fi

cd /data/openpilot
exec ./launch_openpilot.sh
