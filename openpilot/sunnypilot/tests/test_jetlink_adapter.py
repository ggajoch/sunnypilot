import os
import sys
import tempfile
from types import SimpleNamespace
from unittest import mock

import numpy as np

from openpilot.cereal import log
from openpilot.common.basedir import BASEDIR
from openpilot.common.params import Params
from openpilot.common.test import OpenpilotTestCase
from openpilot.sunnypilot import jetlink_adapter

# launch_chffrplus.sh links jetlink in on device
sys.path.insert(0, os.path.join(BASEDIR, 'jetlink_repo'))

from jetlink.openpilot.models import Models
from jetlink.openpilot.settings import FileParams, Settings
from jetlink.openpilot.testing import FakeSubMaster, check_adapter, check_fallback, check_seam


def native_state():
  """modeld's recurrent state, and the swap with its next_ output that every frame makes."""
  from tinygrad import Tensor
  state = SimpleNamespace(state_pairs={'features': 'next_features'}, packed_input=np.ones(4, dtype=np.uint8),
                          input_queues={'features': Tensor.ones(3, device='CPU').contiguous().realize()},
                          outputs={'next_features': Tensor.ones(3, device='CPU').contiguous().realize()})

  def swap():
    state.input_queues['features'], state.outputs['next_features'] = state.outputs['next_features'], state.input_queues['features']
  return state, swap


class TestJetlinkAdapter(OpenpilotTestCase):
  def setup_method(self):
    jetlink_adapter.hooks.cache_clear()

  def test_jetlink_contract(self):
    heavy = ('openpilot.common.params', 'openpilot.common.swaglog', 'openpilot.cereal')
    assert check_adapter(jetlink_adapter, heavy=heavy) == []
    for path in ('openpilot/selfdrive/modeld/modeld.py', 'openpilot/sunnypilot/modeld_v2/modeld.py'):
      assert check_seam(os.path.join(BASEDIR, path)) == []
    hooks = ('should_run', 'status', 'reason', 'prepare', 'attach', 'handed_over', 'swap_events')
    assert check_fallback(jetlink_adapter.NoJetlink('missing'), hooks, link_on=jetlink_adapter.link_on) == []

  def test_link_setting(self):
    assert not jetlink_adapter.link_on()
    assert jetlink_adapter.status() is None
    assert not jetlink_adapter.should_run(False, None, None)

    Params().put("JetlinkLink", 1, block=True)
    assert jetlink_adapter.link_on()
    assert jetlink_adapter.status().mode == 'usb'
    assert jetlink_adapter.should_run(False, None, None)

  def test_big_model_pick_goes_both_ways(self):
    here, there = 'a' * 40, 'b' * 40
    adapter = jetlink_adapter.adapter()
    Params().put(adapter.KEYS.catalog, {'bundles': [{'ref': here}, {'ref': there}]}, block=True)
    Params().put(adapter.KEYS.big_model, {'ref': here, 'displayName': 'Here'}, block=True)
    assert adapter.KEYS.big_model in Settings(FileParams(adapter.params_dir()), adapter.KEYS).marks()  # jetlinkd connects when it changes

    with tempfile.TemporaryDirectory() as root, mock.patch.object(adapter, 'model_root', return_value=root), \
         mock.patch.object(adapter, 'put') as put:
      models = Models(adapter)
      asked = models.hello_pick()
      assert asked is not None and asked['ref'] == here
      models.heard({'pick': {'ref': here, 'age_s': 0}}, asked)
      models.adopt()
      put.assert_not_called()

      models.heard({'pick': {'ref': there, 'name': 'There', 'age_s': 0}}, asked)
      models.adopt()
      put.assert_called_once_with('ModelManager_DownloadRef', there)  # the model manager fills the slot

  def test_engaged_counts_mads(self):
    adapter = jetlink_adapter.adapter()
    for enabled, mads in ((False, False), (True, False), (False, True)):
      sm = FakeSubMaster(carControl=SimpleNamespace(enabled=enabled), carControlSP=SimpleNamespace(mads=SimpleNamespace(enabled=mads)))
      assert adapter.engaged(sm) == (enabled or mads)

  def test_small_reset_zeroes_the_state_the_next_frame_reads(self):
    for wrap in (lambda s: s, lambda s: SimpleNamespace(adapter=s)):  # modeld, modeld_v2
      for steps in (0, 1):
        state, swap = native_state()
        small = wrap(state)
        small.prev_desire = np.ones(8, dtype=np.float32)
        reset = jetlink_adapter.adapter().small_reset(small)
        for q in (state.input_queues['features'], state.outputs['next_features']):
          q.assign(1).realize()
        for _ in range(steps):
          swap()
        reset()
        assert not state.input_queues['features'].numpy().any()
        assert not small.prev_desire.any() and not state.packed_input.any()

  def test_action_takes_blendful(self):
    action = jetlink_adapter.adapter().action_function()
    output = {'action': np.array([[0.1, 0.5]]), 'plan': np.zeros((1, 33, 15))}
    prev = log.ModelDataV2.Action()
    plain = action(output, prev, 0.2, 0.3, 10.)
    assert abs(action(output, prev, 0.2, 0.3, 10., lambda curvature: 0.01).desiredCurvature - plain.desiredCurvature - 0.01) < 1e-6
    assert action(output, prev, 0.2, 0.3, 0., lambda curvature: 0.01).desiredCurvature == prev.desiredCurvature
