from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.controls.lib.longitudinal_planner import get_stop_accel


class TestStopAccel(OpenpilotTestCase):
  def test_model_stops_short_of_the_lead(self):
    # close and slow, the lead's plan replaces the model's harder braking
    assert get_stop_accel(-0.4, 0.1, 1.0, 6.0) == 0.1
    assert get_stop_accel(-0.4, -0.2, 2.9, 7.9) == -0.2

  def test_model_keeps_harder_braking_of_the_lead_plan(self):
    assert get_stop_accel(-0.2, -0.8, 1.0, 6.0) == -0.2  # never less than the model
    assert get_stop_accel(0.3, 0.1, 1.0, 6.0) == 0.3

  def test_fades_back_to_model(self):
    assert abs(get_stop_accel(-0.4, 0.0, 4.0, 6.0) - -0.2) < 1e-6  # halfway between 3 and 5 m/s
    assert abs(get_stop_accel(-0.4, 0.0, 1.0, 9.0) - -0.2) < 1e-6  # halfway between 8 and 10 m
    assert get_stop_accel(-0.4, 0.0, 5.0, 6.0) == -0.4
    assert get_stop_accel(-0.4, 0.0, 1.0, 10.0) == -0.4
