# Firmware archive

These are historical project snapshots, not a maintained or hardware-verified release. Publication changes are limited to filenames, an archive notice, normalised trailing whitespace and replacement of Wi-Fi/Blynk/Azure configuration values with placeholders. The saved sensing and networking logic is retained.

| Sketch | Board and connection assumptions | Sensor pins (constructor order: CS, DI, DO, CLK) |
| --- | --- | --- |
| [azure_monitor](azure_monitor/azure_monitor.ino) | NodeMCU ESP8266, native Wi-Fi, MQTT/TLS to Azure IoT Hub | D1, D2, D3, D4 |
| [rtd_nodemcu_test](rtd_nodemcu_test/rtd_nodemcu_test.ino) | ESP8266 bench test, Serial at 9600 | D1, D2, D3, D4 |
| [rtd_arduino_test](rtd_arduino_test/rtd_arduino_test.ino) | Arduino-style bench test, Serial at 115200 | 10, 11, 12, 13 |
| [blynk_hardware_serial](blynk_hardware_serial/blynk_hardware_serial.ino) | ESP8266 AT shield using `Serial1`; not an Arduino Uno configuration | 10, 11, 12, 13 |
| [blynk_software_serial](blynk_software_serial/blynk_software_serial.ino) | ESP8266 AT shield using SoftwareSerial RX/TX 2/3 | 10, 11, 12, 13 |

All saved RTD sketches specify a 100-ohm nominal PT100, a 430-ohm reference resistor and `MAX31865_4WIRE`. Check these against the actual probe and interface board before reuse; board labels from different sketches are not interchangeable.

## Configuration

For the Azure snapshot, copy `azure_monitor/iot_configs.example.h` to `azure_monitor/iot_configs.h` and enter your own Wi-Fi and Azure device configuration locally. The real configuration filename is gitignored. The example retains the original 10,000 ms telemetry setting.

The two Blynk snapshots contain explicit configuration placeholders. They refer to separate shield/serial arrangements and are alternatives, not code to concatenate into the Azure sketch.

## Dependencies

- ESP8266 Arduino core: Wi-Fi, TLS and BearSSL support used by the Azure sketch.
- Adafruit MAX31865 library and its dependencies: RTD measurements.
- Azure SDK for Embedded C (`az_core.h`, `az_iot.h`) and the compatible sample's certificate header (`azure_ca.h`). The certificate header is absent from the supplied archive.
- PubSubClient and the base64 interfaces used by the Azure sample.
- Blynk/ESP8266 AT-shield support, and SoftwareSerial for the software-serial trial.

The original versions and a dependency lockfile were not supplied. This repository does not claim that installing the latest libraries reproduces the original build.

## Snapshot limitations

- `getTelemetryPayload()` in the saved Azure sketch produces a **plain-text** message beginning `Temperature: `, not a JSON object. The cloud documentation describes payload mapping from a later integration stage. Matching payload formatting and cloud mapping must be checked together before reuse.
- The source generates a SAS token with a one-hour lifetime and contains no complete proactive token-renewal routine. Long-duration operation was not validated for this release.
- RTD fault flags are printed and cleared, but the loop still sends a reading. A production implementation would need an explicit invalid-reading policy.
- The software-serial Blynk snapshot sends an AT command before calling `EspSerial.begin()`. This ordering is retained from the archive, not presented as a recommended implementation.
- The saved Blynk loops use blocking one-second delays. They do not share the Azure sketch's 10-second telemetry schedule.
- No cloud account, live Tandem facility, credentials or deployed webhook is distributed with these files.

Validation for publication covers source selection, credential replacement, file links and configuration references. No compile or physical-device test has been performed.
