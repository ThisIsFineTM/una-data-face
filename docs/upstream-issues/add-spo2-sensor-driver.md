<!--
Filed as https://github.com/UNAWatch/una-kernel-public/issues/62
Checked against una-kernel-public 8d86b89, una-sdk 1b8994f8 and una-hardware 21fafbe.
-->

# Feature request: add a sensor driver for blood-oxygen saturation (SpO2)

## Summary

The SDK defines `Sensor::Type::SPO2` and ships a parser for it, but the kernel
registers no driver for that type. An app that asks for SpO2 gets no data.

## Use case

Showing the SPO2 reading on the watch face.

## What happens today

SensorView on my watch reports the following. `PPG` is the same.

```text
SPO2 NO DRIVER
kernel resolved no driver at all
```

In the source:

- `SensorTypes.hpp` defines `PPG` (`0xF0`) and `SPO2` (`0xF1`), and
  `SensorDataParserSpo2.hpp` parses SpO2 samples.
- `InstanceSensorLayer.cpp` registers only heart rate, extended heart rate and
  touch for the PAH8316LS.
- `PAH8316LS.cpp` starts the sensor with `PAH831X_PPG_REG_SETTING_1` (green
  LEDs) only.

## What appears to be in place already

- **Hardware:** the `UNAbody_PAH8316` Rev1.0 schematic wires two SFH 7016
  packages (green, red and infrared) and four SFH 2703 photodiodes to the
  PAH8316LS. The BOM describes the chip as a "PPG AFE for HRD and SP02".
- **Algorithm:** `libuna_vendor.a` includes PixArt SpO2 V587 and SHRD. Its
  README lists `PAH831X_PPG_REG_SETTING_2` (25 Hz, two red and two infrared
  channels) for them, and says SpO2 needs a heart rate through
  `SpO2_SetHrValue()`.

## Request

Register a driver for `Sensor::Type::SPO2` that publishes samples the existing
SDK parser can read.

## Questions for the maintainers

- Is SpO2 planned? Is anything besides the driver blocking it, such as
  calibration, validation or regulatory limits?
- The sensor runs one register profile at a time. How should SpO2 share it with
  heart rate: spot measurements on request, or periodic sampling?
- What threshold does the trust level use?
- How much battery would the red and infrared LEDs cost at a given sampling
  interval?


## Reference

- PixArt product page: https://www.pixart.com/products-detail/151/PAH8316LS
