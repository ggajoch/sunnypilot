from types import SimpleNamespace

from opendbc.car.structs import car
from openpilot.cereal import custom, log, messaging
from openpilot.common.test import OpenpilotTestCase
from openpilot.selfdrive.selfdrived.selfdrived import SelfdriveD

EventName = log.OnroadEvent.EventName
EventNameSP = custom.OnroadEventSP.EventName


class TestJetlinkSwaps(OpenpilotTestCase):
  def test_swap_flags_become_events(self):
    sd = SelfdriveD(CP=car.CarParams.new_message(brand='mock').as_reader(), CP_SP=custom.CarParamsSP.new_message().as_reader())
    events = {'offer': (sd.events_sp, EventNameSP.bigModelAvailable), 'link_lost': (sd.events_sp, EventNameSP.bigModelLinkLost),
              'no_entry': (sd.events, EventName.bigModelLoading), 'chime': (sd.events_sp, EventNameSP.bigModelReady)}
    in_control = []
    for flag in (*events, None):
      flags = SimpleNamespace(**{name: name == flag for name in events})
      sd.jetlink_swaps = SimpleNamespace(update=lambda fresh, big, control, flags=flags: in_control.append(control) or flags, settling=False)
      sd.mads.enabled = flag == 'offer'
      sd.update_events(messaging.new_message('carState').carState.as_reader())
      assert {name: holder.has(event) for name, (holder, event) in events.items()} == vars(flags)
    # MADS alone counts as in control
    assert in_control == [True, False, False, False, False]
