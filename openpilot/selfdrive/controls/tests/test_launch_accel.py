from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longitudinal_planner import LAUNCH_ACCEL_MAX, get_launch_accel


class TestLaunchAccel(OpenpilotTestCase):
  def test_lead_pulls_away_from_stop(self):
    # the model's timid start is replaced by the lead's plan, capped
    assert get_launch_accel(0.2, False, 1.2, 0.0, 2.0) == 1.2
    assert get_launch_accel(0.2, False, 2.0, 0.0, 2.0) == LAUNCH_ACCEL_MAX

  def test_model_keeps_its_veto(self):
    assert get_launch_accel(0.0, True, 1.2, 0.0, 2.0) == 0.0  # model wants to stay stopped
    assert get_launch_accel(-0.3, False, 1.2, 0.0, 2.0) == -0.3  # model brakes
    assert get_launch_accel(0.8, False, 0.4, 0.0, 2.0) == 0.8  # never less than the model

  def test_lead_not_pulling_away(self):
    assert get_launch_accel(0.2, False, 1.2, 1.0, 1.5) == 0.2

  def test_fades_back_to_model(self):
    assert abs(get_launch_accel(0.2, False, 1.2, 4.0, 8.0) - 0.7) < 1e-6  # halfway between 3 and 5 m/s
    assert get_launch_accel(0.2, False, 1.2, 5.0, 8.0) == 0.2
