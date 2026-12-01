"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
LIMIT_ADAPT_ACC = -1.  # m/s^2 Ideal acceleration for the adapting (braking) phase when approaching speed limits.
LIMIT_MAX_MAP_DATA_AGE = 10.  # s Maximum time to hold to map data, then consider it invalid inside limits controllers.

# Offset bands (OffsetType.bands): a posted limit up to OFFSET_BAND_EDGES[i] takes SpeedLimitOffsetBand{i + 1},
# a limit above the last edge takes the last band. km/h when metric, mph otherwise.
OFFSET_BAND_EDGES = {
  True: (30, 40, 50, 70, 90, 120),
  False: (25, 35, 45, 55, 65, 70),
}
OFFSET_BAND_PARAMS = tuple(f"SpeedLimitOffsetBand{i + 1}" for i in range(len(OFFSET_BAND_EDGES[True]) + 1))
OFFSET_LIMITS = (-30, 30)  # km/h or mph, the same range as SpeedLimitValueOffset in the settings
MAP_LOOKAHEAD_MAX = 10  # s, SpeedLimitMapLookaheadHigher

# Speed Limit Assist constants
PCM_LONG_REQUIRED_MAX_SET_SPEED = {
  True: (33.3333, 36.1111),  # km/h, (120, 130)
  False: (31.2928, 35.7632),  # mph, (70, 80)
}

CONFIRM_SPEED_THRESHOLD = {
  True: 80,   # km/h
  False: 50,  # mph
}
