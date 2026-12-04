import unittest

from opendbc.can import CANPacker
from opendbc.car import Bus, DT_CTRL, structs
from opendbc.car.structs import CarParams
from opendbc.car.fw_versions import build_fw_dict
from opendbc.car.toyota import toyotacan
from opendbc.car.toyota.fingerprints import FW_VERSIONS
from opendbc.car.toyota.values import CAR, DBC, ToyotaFlags, FW_QUERY_CONFIG, PLATFORM_CODE_ECUS, \
                                                  FUZZY_EXCLUDED_PLATFORMS, get_platform_codes, match_fw_to_car_fuzzy
from opendbc.car.toyota.interface import CarInterface
from opendbc.testing import fuzzy_test

Ecu = CarParams.Ecu
LongCtrlState = structs.CarControl.Actuators.LongControlState


def check_fw_version(fw_version: bytes) -> bool:
  # TODO: just use the FW patterns, need to support all chunks
  return b'?' not in fw_version and b'!' not in fw_version


def cars_with(flags):
  return {c for c in CAR if c.config.flags & flags}


class TestToyotaInterfaces(unittest.TestCase):
  def test_car_flags(self):
    # Angle and radar-ACC cars are always TSS2 cars
    assert not (cars_with(ToyotaFlags.ANGLE_CONTROL | ToyotaFlags.RADAR_ACC) - cars_with(ToyotaFlags.TSS2))

  def test_lta_platforms(self):
    # At this time, only RAV4 2023 is expected to use LTA/angle control
    assert cars_with(ToyotaFlags.ANGLE_CONTROL) == {CAR.TOYOTA_RAV4_TSS2_2023}

  def test_tss2_dbc(self):
    # We make some assumptions about TSS2 platforms,
    # like looking up certain signals only in this DBC
    for car_model in CAR:
      if car_model.config.flags & ToyotaFlags.TSS2 and not (car_model.config.flags & ToyotaFlags.SECOC):
        assert DBC[car_model][Bus.pt] == "toyota_nodsu_pt_generated"

  def test_essential_ecus(self):
    # Asserts standard ECUs exist for each platform
    common_ecus = {Ecu.fwdRadar, Ecu.fwdCamera}
    for car_model, ecus in FW_VERSIONS.items():
      with self.subTest(car_model=car_model.value):
        present_ecus = {ecu[0] for ecu in ecus}
        missing_ecus = common_ecus - present_ecus
        assert len(missing_ecus) == 0

        # Some exceptions for other common ECUs
        if car_model not in (CAR.TOYOTA_ALPHARD_TSS2,):
          assert Ecu.abs in present_ecus

        if car_model not in (CAR.TOYOTA_MIRAI,):
          assert Ecu.engine in present_ecus

        if car_model not in (CAR.TOYOTA_PRIUS_V, CAR.LEXUS_CTH):
          assert Ecu.eps in present_ecus


class TestToyotaFingerprint(unittest.TestCase):
  def test_non_essential_ecus(self):
    # Ensures only the cars that have multiple engine ECUs are in the engine non-essential ECU list
    for car_model, ecus in FW_VERSIONS.items():
      with self.subTest(car_model=car_model.value):
        engine_ecus = {ecu for ecu in ecus if ecu[0] == Ecu.engine}
        assert (len(engine_ecus) > 1) == (car_model in FW_QUERY_CONFIG.non_essential_ecus[Ecu.engine]), \
          f"Car model unexpectedly {'not ' if len(engine_ecus) > 1 else ''}in non-essential list"

  def test_valid_fw_versions(self):
    # Asserts all FW versions are valid
    for car_model, ecus in FW_VERSIONS.items():
      with self.subTest(car_model=car_model.value):
        for fws in ecus.values():
          for fw in fws:
            assert check_fw_version(fw), fw

  # Tests for part numbers, platform codes, and sub-versions which Toyota will use to fuzzy
  # fingerprint in the absence of full FW matches:
  @fuzzy_test(max_examples=100)
  def test_platform_codes_fuzzy_fw(self, fuzzy):
    get_platform_codes(fuzzy.list(fuzzy.binary))

  def test_platform_code_ecus_available(self):
    # Asserts ECU keys essential for fuzzy fingerprinting are available on all platforms
    for car_model, ecus in FW_VERSIONS.items():
      with self.subTest(car_model=car_model.value):
        for platform_code_ecu in PLATFORM_CODE_ECUS:
          if platform_code_ecu == Ecu.eps and car_model in (CAR.TOYOTA_PRIUS_V, CAR.LEXUS_CTH,):
            continue
          if platform_code_ecu == Ecu.abs and car_model in (CAR.TOYOTA_ALPHARD_TSS2,):
            continue
          assert platform_code_ecu in [e[0] for e in ecus]

  def test_fw_format(self):
    # Asserts:
    # - every supported ECU FW version returns one platform code
    # - every supported ECU FW version has a part number
    # - expected parsing of ECU sub-versions

    for car_model, ecus in FW_VERSIONS.items():
      with self.subTest(car_model=car_model.value):
        for ecu, fws in ecus.items():
          if ecu[0] not in PLATFORM_CODE_ECUS:
            continue

          codes = dict()
          for fw in fws:
            result = get_platform_codes([fw])
            # Check only one platform code and sub-version
            assert 1 == len(result), f"Unable to parse FW: {fw}"
            assert 1 == len(list(result.values())[0]), f"Unable to parse FW: {fw}"
            codes |= result

          # Toyota places the ECU part number in their FW versions, assert all parsable
          # Note that there is only one unique part number per ECU across the fleet, so this
          # is not important for identification, just a sanity check.
          assert all(code.count(b"-") > 1 for code in codes), f"FW does not have part number: {fw} {codes}"

  def test_platform_codes_spot_check(self):
    # Asserts basic platform code parsing behavior for a few cases
    results = get_platform_codes([
      b"F152607140\x00\x00\x00\x00\x00\x00",
      b"F152607171\x00\x00\x00\x00\x00\x00",
      b"F152607110\x00\x00\x00\x00\x00\x00",
      b"F152607180\x00\x00\x00\x00\x00\x00",
    ])
    assert results == {b"F1526-07-1": {b"10", b"40", b"71", b"80"}}

    results = get_platform_codes([
      b"\x028646F4104100\x00\x00\x00\x008646G5301200\x00\x00\x00\x00",
      b"\x028646F4104100\x00\x00\x00\x008646G3304000\x00\x00\x00\x00",
    ])
    assert results == {b"8646F-41-04": {b"100"}}

    # Short version has no part number
    results = get_platform_codes([
      b"\x0235870000\x00\x00\x00\x00\x00\x00\x00\x00A0202000\x00\x00\x00\x00\x00\x00\x00\x00",
      b"\x0235883000\x00\x00\x00\x00\x00\x00\x00\x00A0202000\x00\x00\x00\x00\x00\x00\x00\x00",
    ])
    assert results == {b"58-70": {b"000"}, b"58-83": {b"000"}}

    results = get_platform_codes([
      b"F152607110\x00\x00\x00\x00\x00\x00",
      b"F152607140\x00\x00\x00\x00\x00\x00",
      b"\x028646F4104100\x00\x00\x00\x008646G5301200\x00\x00\x00\x00",
      b"\x0235879000\x00\x00\x00\x00\x00\x00\x00\x00A4701000\x00\x00\x00\x00\x00\x00\x00\x00",
    ])
    assert results == {b"F1526-07-1": {b"10", b"40"}, b"8646F-41-04": {b"100"}, b"58-79": {b"000"}}

  def test_fuzzy_excluded_platforms(self):
    # Asserts a list of platforms that will not fuzzy fingerprint with platform codes due to them being shared.
    platforms_with_shared_codes = set()
    for platform, fw_by_addr in FW_VERSIONS.items():
      car_fw = []
      for ecu, fw_versions in fw_by_addr.items():
        ecu_name, addr, sub_addr = ecu
        for fw in fw_versions:
          car_fw.append(CarParams.CarFw(ecu=ecu_name, fwVersion=fw, address=addr,
                                        subAddress=0 if sub_addr is None else sub_addr))

      CP = CarParams(carFw=car_fw)
      matches = match_fw_to_car_fuzzy(build_fw_dict(CP.carFw), CP.carVin, FW_VERSIONS)
      if len(matches) == 1:
        assert list(matches)[0] == platform
      else:
        # If a platform has multiple matches, add it and its matches
        platforms_with_shared_codes |= {str(platform), *matches}

    assert platforms_with_shared_codes == FUZZY_EXCLUDED_PLATFORMS, (len(platforms_with_shared_codes), len(FW_VERSIONS))


class TestToyotaSecOcRadarLaunch(unittest.TestCase):
  # stopped car (no wheel speed frames = standstill), openpilot long on the Yaris (SecOC, radar ACC, radar disabled)
  def run_launch(self, accel, long_control_state, frames=150, stop_frames=0):
    fingerprints = dict.fromkeys(range(7), {})
    CP = CarInterface.get_params(CAR.TOYOTA_YARIS, fingerprints, [], alpha_long=True, is_release=False, docs=False)
    CP_SP = CarInterface.get_params_sp(CP, CAR.TOYOTA_YARIS, fingerprints, [], alpha_long=True, is_release_sp=False, docs=False)
    CI = CarInterface(CP, CP_SP)
    CC = structs.CarControl(enabled=True, longActive=True)
    cmds = []  # (time, ACC_CONTROL_2.ACCEL_CMD)
    for frame in range(stop_frames + frames):
      # first a stop: longcontrol holds its stopping accel, -2 m/s^2 on the Yaris
      stop = frame < stop_frames
      CC.actuators.accel = -2.0 if stop else accel
      CC.actuators.longControlState = LongCtrlState.stopping if stop else long_control_state
      CI.update([])
      _, sends = CI.apply(CC.as_reader(), structs.CarControlSP(), int(frame * DT_CTRL * 1e9))
      cmds += [(frame * DT_CTRL, int.from_bytes(dat[:2], 'big', signed=True) * 0.001) for addr, dat, _ in sends if addr == 0x183]
    return CI, cmds

  def test_launch_from_stop(self):
    CI, cmds = self.run_launch(0.2, LongCtrlState.pid)
    assert CI.CP.flags & ToyotaFlags.SECOC and CI.CP.flags & ToyotaFlags.RADAR_ACC and CI.CP.openpilotLongitudinalControl
    assert CI.CS.out.standstill
    # the small request is raised to the start accel, the PID integral stays at zero against the held brakes
    assert abs(cmds[-1][1] - 1.0) < 0.002, cmds[-5:]
    assert CI.CC.long_pid.i == 0.0

    # no launch: stopping, or the planner wants to stay
    _, cmds = self.run_launch(-0.5, LongCtrlState.pid)
    assert abs(cmds[-1][1] + 0.5) < 0.002, cmds[-5:]
    _, cmds = self.run_launch(0.2, LongCtrlState.stopping)
    assert abs(cmds[-1][1] - 0.2) < 0.002, cmds[-5:]

  def test_launch_after_a_stop(self):
    # the brakes hold the car, so the first frame after the stop already carries the start accel instead of
    # winding up from the stopping accel (-2 to 0.6 m/s^2 took 0.65 s, Yaris route 0x38 t=1307 s)
    _, cmds = self.run_launch(0.1, LongCtrlState.pid, frames=100, stop_frames=100)
    t_launch = 100 * DT_CTRL
    assert min(a for t, a in cmds if t < t_launch) < -1.9
    first = next(a for t, a in cmds if t >= t_launch)
    assert abs(first - 1.0) < 0.002, [(round(t, 2), a) for t, a in cmds if t >= t_launch][:10]


class TestToyotaRoadSign(unittest.TestCase):
  def test_rsa_pcm(self):
    # the PCM never gets a sign, whatever the cluster shows: our 0x6EF must match the 2020 EU Yaris camera's
    # no-sign frames (routes 0x2f, 0x33) byte for byte
    packer = CANPacker(DBC[CAR.TOYOTA_YARIS][Bus.pt])
    stock = {"STATE": 10, "UNKNOWN": 0x80}
    for speed_limit, counter, frame in ((0, 0, "0000000014800091"), (0, 1, "00000000548000d1"),
                                        (70, 2, "0000000094800011"), (75, 3, "00000000d4800051")):
      msgs = toyotacan.create_rsa_commands(packer, {}, {}, stock, speed_limit, 1, counter)
      dat = next(m for m in msgs if m[0] == 0x6EF)[1]
      assert dat.hex() == frame, (speed_limit, counter, dat.hex())
