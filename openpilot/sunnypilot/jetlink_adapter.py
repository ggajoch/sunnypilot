"""
jetlink (https://github.com/zoompilot/jetlink) on this fork: a PC on the USB-C port runs the big driving model.

After jetlink's docs/porting.md and zoompilot's adapter. manager imports this module and runs it as jetlinkd, the
resident USB gadget owner, so the top level is the standard library only.
"""
import functools
import os
from dataclasses import replace

API = 4  # the jetlink.openpilot API this adapter is written to
OWNER = 'jetlinkd'


@functools.cache
def _adapter_class():
  from jetlink.openpilot.stock import Stock

  class Adapter(Stock):
    # the model manager's big-model slot. Never without catalog: jetlink would then write its own short dict into it
    KEYS = replace(Stock.KEYS, big_model='ModelManager_ActiveBundleChestnut', catalog='ModelManager_ModelsCache_Chestnut',
                   select='ModelManager_DownloadRef')
    IN_CONTROL_SERVICES = ('carState', 'carControl', 'carControlSP')

    def engaged(self, sm) -> bool:
      # MADS counts with its lateral paused: it steers again on its own
      return bool(sm['carControl'].enabled or sm['carControlSP'].mads.enabled)

    def model_constants(self):
      # modeld_v2 reads these off the model that drives
      from openpilot.sunnypilot.modeld_v2.constants import ModelConstants
      return ModelConstants

    def action_function(self):
      # modeld_v2 passes Blendful's correction, which stock modeld's function doesn't take
      from openpilot.selfdrive.modeld.modeld import MIN_LAT_CONTROL_SPEED, get_action_from_model

      def action(model_output, prev_action, lat_action_t, long_action_t, v_ego, blendful=None):
        ret = get_action_from_model(model_output, prev_action, lat_action_t, long_action_t, v_ego)
        if blendful is not None:
          correction = blendful(ret.desiredCurvature)
          if v_ego > MIN_LAT_CONTROL_SPEED:
            ret.desiredCurvature += correction
        return ret
      return action

    def small_reset(self, small):
      # modeld and modeld_v2's native adapter swap each recurrent state with its next_ output every frame, so the
      # next frame may read either buffer: zero both. jetlink's own reset holds only the ones it saw at the start
      keeper = getattr(small, 'adapter', small)
      if not all(hasattr(keeper, name) for name in ('input_queues', 'state_pairs', 'packed_input', 'outputs')):
        return super().small_reset(small)
      from jetlink.openpilot.warp import reset_queues
      queues = [q for name, next_name in keeper.state_pairs.items() for q in (keeper.input_queues[name], keeper.outputs[next_name])]
      return reset_queues(queues, (keeper.packed_input,), getattr(small, 'prev_desire', None))

  return Adapter


def adapter():
  return _adapter_class()()


def owner_config():
  return _adapter_class().owner_config()


def main() -> None:
  _adapter_class().main()


def link_on() -> bool:
  """The JetlinkLink setting, read as a file, so it works with no jetlink at all."""
  prefix = os.environ.get('OPENPILOT_PREFIX', '')
  root = os.environ.get('PARAMS_ROOT') or ('/data/params' if os.path.isfile('/AGNOS') else os.path.expanduser(f'~/.comma{prefix}/params'))
  try:
    with open(os.path.join(root, prefix or 'd', 'JetlinkLink')) as f:
      return f.read().strip() not in ('', '0')
  except OSError:
    return False


def _cloudlog():
  from openpilot.common.swaglog import cloudlog
  return cloudlog


class NoJetlink:
  """The hooks without a usable jetlink checkout: the link is off."""
  def __init__(self, why: str):
    self._why = why

  def should_run(self, started, params, CP): return False
  def status(self): return None
  def reason(self): return self._why if link_on() else None
  def prepare(self, chestnut): return False
  def attach(self, model, small, cam_w, cam_h): return model
  def handed_over(self, model): return False
  def swap_events(self, tick_s): return None


@functools.cache
def hooks():
  """What every hook line calls, one per process. Never raises."""
  try:
    from jetlink.openpilot.hooks import Hooks
    return Hooks(API, adapter, link_on=link_on, log=_cloudlog)
  except Exception as e:
    return NoJetlink(f"jetlink is missing or too old: {e}")


def should_run(started, params, CP) -> bool:
  return hooks().should_run(started, params, CP)


def status():
  """jetlink's snapshot for the UI, None with the link off."""
  return hooks().status() if link_on() else None
