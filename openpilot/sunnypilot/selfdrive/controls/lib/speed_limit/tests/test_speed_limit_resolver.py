"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import random
import time

from openpilot.common.constants import CV
from openpilot.common.parameterized import parameterized

from openpilot.cereal import custom
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import LIMIT_MAX_MAP_DATA_AGE

from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_resolver import SpeedLimitResolver, ALL_SOURCES
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Policy, OffsetType
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase

SpeedLimitSource = custom.LongitudinalPlanSP.SpeedLimit.Source


def create_mock(properties, mocker):
  mock = mocker.MagicMock()
  for _property, value in properties.items():
    setattr(mock, _property, value)
  return mock


def setup_sm_mock(mocker):
  cruise_speed_limit = random.uniform(0, 120)
  live_map_data_limit = random.uniform(0, 120)

  car_state = create_mock({
    'gasPressed': False,
    'brakePressed': False,
    'standstill': False,
  }, mocker)
  car_state_sp = create_mock({
    'speedLimit': cruise_speed_limit,
  }, mocker)
  live_map_data = create_mock({
    'speedLimit': live_map_data_limit,
    'speedLimitValid': True,
    'speedLimitAhead': 0.,
    'speedLimitAheadValid': 0.,
    'speedLimitAheadDistance': 0.,
  }, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.__getitem__.side_effect = lambda key: {
    'carState': car_state,
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
  }[key]
  sm_mock.recv_time = {'gpsLocation': time.monotonic(), 'liveMapDataSP': time.monotonic()}
  return sm_mock


parametrized_policies = parameterized.expand(
  [
    (Policy.car_state_only, 'carStateSP', SpeedLimitSource.car),
    (Policy.car_state_priority, 'carStateSP', SpeedLimitSource.car),
    (Policy.map_data_only, 'liveMapDataSP', SpeedLimitSource.map),
    (Policy.map_data_priority, 'liveMapDataSP', SpeedLimitSource.map),
  ],
  names=["policy", "sm_key", "function_key"]
)


def resolver_class():
  return SpeedLimitResolver


class TestSpeedLimitResolverValidation(OpenpilotTestCase):

  @parameterized.expand(list(Policy), names=["policy"])
  def test_initial_state(self, resolver_class, policy):
    resolver = resolver_class()
    resolver.policy = policy
    for source in ALL_SOURCES:
      if source in resolver.limit_solutions:
        assert resolver.limit_solutions[source] == 0.
        assert resolver.distance_solutions[source] == 0.

  @parametrized_policies
  def test_resolver(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the resolver
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.speed_limit == source_speed_limit
    assert resolver.source == ALL_SOURCES[function_key]

  def test_resolver_combined(self, resolver_class, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.combined
    sm_mock = setup_sm_mock(mocker)
    socket_to_source = {'carStateSP': SpeedLimitSource.car, 'liveMapDataSP': SpeedLimitSource.map}
    minimum_key, minimum_speed_limit = min(
      ((key, sm_mock[key].speedLimit) for key in
       socket_to_source.keys()), key=lambda x: x[1])

    # Assert the resolver
    resolver.update(minimum_speed_limit, sm_mock)
    assert resolver.speed_limit == minimum_speed_limit
    assert resolver.source == socket_to_source[minimum_key]

  @parametrized_policies
  def test_parser(self, resolver_class, policy, sm_key, function_key, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    source_speed_limit = sm_mock[sm_key].speedLimit

    # Assert the parsing
    resolver.update(source_speed_limit, sm_mock)
    assert resolver.limit_solutions[ALL_SOURCES[function_key]] == source_speed_limit
    assert resolver.distance_solutions[ALL_SOURCES[function_key]] == 0.

  @parameterized.expand(list(Policy), names=["policy"])
  def test_resolve_interaction_in_update(self, resolver_class, policy, mocker):
    v_ego = 50
    resolver = resolver_class()
    resolver.policy = policy

    sm_mock = setup_sm_mock(mocker)
    resolver.update(v_ego, sm_mock)

    # After resolution
    assert resolver.speed_limit is not None
    assert resolver.distance is not None
    assert resolver.source is not None

  @parameterized.expand(list(Policy), names=["policy"])
  def test_old_map_data_ignored(self, resolver_class, policy, mocker):
    resolver = resolver_class()
    resolver.policy = policy
    sm_mock = setup_sm_mock(mocker)
    sm_mock.recv_time['gpsLocation'] = time.monotonic() - 2 * LIMIT_MAX_MAP_DATA_AGE
    resolver._get_from_map_data(sm_mock)
    assert resolver.limit_solutions[SpeedLimitSource.map] == 0.
    assert resolver.distance_solutions[SpeedLimitSource.map] == 0.

  @parameterized.expand([
    (80., 300., 0., 80., 0.),  # beyond the braking distance: still the current limit
    (80., 50., 0., 50., 50.),  # within it: the lower limit ahead, with its distance
    (80., 50., 1., 50., 50. - 80 * CV.KPH_TO_MS),  # less the distance driven since the map data was received
    (45., 50., 0., 50., 50.),  # already slower than the limit ahead: it holds
    (45., 300., 0., 80., 0.),  # but not before the braking distance from the current limit
  ], names=["v_kph", "ahead_distance", "map_data_age", "limit_kph", "distance"])
  def test_map_data_lower_limit_ahead(self, resolver_class, v_kph, ahead_distance, map_data_age, limit_kph, distance, mocker):
    resolver = resolver_class()
    resolver.policy = Policy.map_data_only
    sm_mock = setup_sm_mock(mocker)
    live_map_data = sm_mock['liveMapDataSP']
    live_map_data.speedLimit = 80 * CV.KPH_TO_MS
    live_map_data.speedLimitAhead = 50 * CV.KPH_TO_MS
    live_map_data.speedLimitAheadValid = True
    live_map_data.speedLimitAheadDistance = ahead_distance
    sm_mock.recv_time['liveMapDataSP'] = time.monotonic() - map_data_age

    resolver.update(v_kph * CV.KPH_TO_MS, sm_mock)
    assert resolver.source == SpeedLimitSource.map
    self.assertAlmostEqual(resolver.speed_limit, limit_kph * CV.KPH_TO_MS, places=5)
    self.assertAlmostEqual(resolver.distance, distance, delta=0.1)


def map_sm_mock(mocker, limit_kph, ahead_kph=0, ahead_distance=0., map_age=0.):
  live_map_data = create_mock({
    'speedLimit': limit_kph * CV.KPH_TO_MS,
    'speedLimitValid': limit_kph > 0,
    'speedLimitAhead': ahead_kph * CV.KPH_TO_MS,
    'speedLimitAheadValid': ahead_kph > 0,
    'speedLimitAheadDistance': ahead_distance,
  }, mocker)
  car_state_sp = create_mock({'speedLimit': 0.}, mocker)
  sm_mock = mocker.MagicMock()
  sm_mock.__getitem__.side_effect = lambda key: {
    'liveMapDataSP': live_map_data,
    'carStateSP': car_state_sp,
  }[key]
  sm_mock.recv_time = {'gpsLocation': time.monotonic(), 'liveMapDataSP': time.monotonic() - map_age}
  return sm_mock


def map_resolver(**params):
  p = Params()
  p.put_bool("IsMetric", True, block=True)
  p.put("SpeedLimitPolicy", int(Policy.map_data_only), block=True)
  for key, value in params.items():
    p.put(key, value, block=True)
  return SpeedLimitResolver()


class TestSpeedLimitOffsetBands(OpenpilotTestCase):
  def test_band_per_limit(self, mocker):
    bands = {f"SpeedLimitOffsetBand{i + 1}": i + 1 for i in range(7)}
    resolver = map_resolver(SpeedLimitOffsetType=int(OffsetType.bands), **bands)
    for limit_kph, band in ((20, 1), (30, 1), (40, 2), (50, 3), (60, 4), (70, 4), (80, 5), (90, 5), (100, 6), (120, 6), (140, 7)):
      for _ in range(25):  # past a params reload, which must keep the bands
        resolver.update(10., map_sm_mock(mocker, limit_kph))
      self.assertAlmostEqual(resolver.speed_limit_offset, band * CV.KPH_TO_MS, places=6, msg=(limit_kph, band))
      self.assertAlmostEqual(resolver.speed_limit_final, (limit_kph + band) * CV.KPH_TO_MS, places=6)

  def test_band_offsets_clipped(self, mocker):
    resolver = map_resolver(SpeedLimitOffsetType=int(OffsetType.bands), SpeedLimitOffsetBand3=45, SpeedLimitOffsetBand4=-50)
    resolver.update(10., map_sm_mock(mocker, 50))
    self.assertAlmostEqual(resolver.speed_limit_offset, 30 * CV.KPH_TO_MS, places=6)
    resolver.update(10., map_sm_mock(mocker, 60))
    self.assertAlmostEqual(resolver.speed_limit_offset, -30 * CV.KPH_TO_MS, places=6)


def kph(resolver):
  return round(resolver.speed_limit * CV.MS_TO_KPH)


class TestMapLimitLookaheadHigher(OpenpilotTestCase):
  def test_off_by_default(self, mocker):
    resolver = map_resolver()
    resolver.update(14., map_sm_mock(mocker, 50, ahead_kph=70, ahead_distance=1.))
    assert kph(resolver) == 50
    resolver.update(14., map_sm_mock(mocker, 50, ahead_kph=70, ahead_distance=10., map_age=1.))
    assert kph(resolver) == 50  # the car is past the change point since mapd measured it, the map hasn't switched yet

  def test_higher_limit_early(self, mocker):
    resolver = map_resolver(SpeedLimitMapLookaheadHigher=3)
    resolver.update(15., map_sm_mock(mocker, 50, ahead_kph=70, ahead_distance=46.))
    assert kph(resolver) == 50  # 3 s at 15 m/s is 45 m
    resolver.update(15., map_sm_mock(mocker, 50, ahead_kph=70, ahead_distance=45.))
    assert kph(resolver) == 70

  def test_driving_away_from_the_change_lets_it_go(self, mocker):
    # passed the point without the map switching (a turn, or the point is off): back to the current limit
    resolver = map_resolver(SpeedLimitMapLookaheadHigher=5)
    resolver.update(14., map_sm_mock(mocker, 50, ahead_kph=90, ahead_distance=20.))
    assert kph(resolver) == 90
    resolver.update(14., map_sm_mock(mocker, 50, ahead_kph=90, ahead_distance=75.))
    assert kph(resolver) == 50

  def test_leaves_lower_limits_to_the_braking_distance(self, mocker):
    resolver = map_resolver(SpeedLimitMapLookaheadHigher=10)
    resolver.update(20., map_sm_mock(mocker, 70, ahead_kph=50, ahead_distance=150.))
    assert kph(resolver) == 70  # 10 s at 20 m/s would be 200 m, the braking distance is 103.5 m
    resolver.update(20., map_sm_mock(mocker, 70, ahead_kph=50, ahead_distance=103.))
    assert kph(resolver) == 50
