"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.cereal import custom
from opendbc.car.car_helpers import interfaces
from opendbc.car.structs import car
from opendbc.car.toyota.values import CAR as TOYOTA
from openpilot.common.constants import CV
from openpilot.common.params import Params
from openpilot.common.realtime import DT_MDL
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.car.cruise import V_CRUISE_UNSET
from openpilot.sunnypilot.selfdrive.car import interfaces as sunnypilot_interfaces
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.common import Mode
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_assist import SpeedLimitAssist, DISABLED_GUARD_PERIOD
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP

ButtonType = car.CarState.ButtonEvent.Type
SpeedLimitAssistState = custom.LongitudinalPlanSP.SpeedLimit.AssistState

LIMIT = 50 * CV.KPH_TO_MS
GUARD_FRAMES = int(DISABLED_GUARD_PERIOD / DT_MDL) + 2


class TestSpeedLimitAssistButton(OpenpilotTestCase):
  def setup_method(self):
    self.params = Params()
    self.params.put("SpeedLimitMode", int(Mode.assist), block=True)
    self.params.put_bool("IsMetric", True, block=True)
    self.params.put("SpeedLimitOffsetType", 0, block=True)
    self.params.put("SpeedLimitValueOffset", 0, block=True)
    self.events_sp = EventsSP()
    self.release_toggle = 0
    self.sla = self._sla(TOYOTA.TOYOTA_YARIS)

  def _sla(self, car_name):
    CarInterface = interfaces[car_name]
    CP = CarInterface.get_non_essential_params(car_name)
    CP_SP = CarInterface.get_non_essential_params_sp(CP, car_name)
    CI = CarInterface(CP, CP_SP)
    CI.CP.openpilotLongitudinalControl = True
    sunnypilot_interfaces.setup_interfaces(CI, self.params)
    return SpeedLimitAssist(CI.CP, CI.CP_SP)

  def press(self):
    self.release_toggle ^= 1 << ButtonType.altButton2
    self.sla.update_buttons(self.release_toggle)

  def run_frames(self, n, engaged, set_speed_kph, limit=LIMIT):
    for _ in range(n):
      self.sla.update(engaged, False, 40 * CV.KPH_TO_MS, 0., set_speed_kph * CV.KPH_TO_MS, limit, limit, limit > 0, 0., self.events_sp,
                      cruise_engaged=engaged)

  def engage(self, set_speed_kph=90, limit=LIMIT):
    self.run_frames(GUARD_FRAMES, True, set_speed_kph, limit)

  def test_button_mode_only_for_secoc_radar_acc(self):
    assert self.sla.button_mode
    assert not self._sla(TOYOTA.TOYOTA_RAV4_TSS2).button_mode

  def test_off_until_pressed(self):
    self.engage()
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_toggle_while_engaged(self):
    self.engage()
    self.press()
    self.run_frames(1, True, 90)
    assert self.sla.is_active
    assert abs(self.sla.output_v_target - LIMIT) < 1e-3
    self.press()
    self.run_frames(1, True, 90)
    assert self.sla.state == SpeedLimitAssistState.disabled
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_no_speed_limit_keeps_set_speed_as_ceiling(self):
    self.engage(limit=0.)
    self.press()
    self.run_frames(1, True, 90, limit=0.)
    assert self.sla.state == SpeedLimitAssistState.pending
    assert self.sla.is_enabled and not self.sla.is_active
    assert self.sla.output_v_target == V_CRUISE_UNSET

  def test_disengage_turns_off_and_resume_restores(self):
    self.engage()
    self.press()
    self.run_frames(1, True, 90)
    assert self.sla.is_active

    self.run_frames(5, False, 90)
    assert self.sla.state == SpeedLimitAssistState.disabled

    # RES: the set speed comes back at the last one
    self.engage(set_speed_kph=90)
    assert self.sla.is_active

  def test_set_after_disengage_starts_without_sla(self):
    self.engage()
    self.press()
    self.run_frames(1, True, 90)
    self.run_frames(5, False, 90)

    # SET: the set speed is the current speed, not the last one
    self.engage(set_speed_kph=63)
    assert self.sla.state == SpeedLimitAssistState.disabled

  def test_press_while_disengaged_arms_resume(self):
    self.engage()
    self.run_frames(5, False, 90)
    self.press()
    self.run_frames(1, False, 90)
    assert self.sla.state == SpeedLimitAssistState.disabled

    self.engage(set_speed_kph=90)
    assert self.sla.is_active

  def test_needs_assist_mode(self):
    self.params.put("SpeedLimitMode", int(Mode.warning), block=True)
    self.sla.enabled = False
    self.engage()
    self.press()
    self.run_frames(1, True, 90)
    assert self.sla.state == SpeedLimitAssistState.disabled
