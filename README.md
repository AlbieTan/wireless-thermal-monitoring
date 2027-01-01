# Wireless Thermal Monitoring & Digital Twin

A wireless temperature-monitoring prototype connecting a physical RTD sensor to a building model of Republic Polytechnic's Sustainable Built Environment Lab (SBEL). It combines NodeMCU ESP8266 firmware, Azure IoT Hub and Autodesk Tandem so readings can be viewed in the context of the space being monitored.

**Status:** Completed prototype project, 2024. This repository preserves the available firmware, integration notes, model and test records.

[My contribution](#my-contribution) · [Why link readings to the model](#product-decisions-and-learnings)

| Physical sensing device | Temperature stream in Autodesk Tandem |
| --- | --- |
| ![RTD sensing device with its microcontroller and wiring housed in a polypropylene enclosure](assets/images/sensor-device.png) | ![Archived Tandem interface showing a temperature reading attached to the SBEL model and a historical chart](assets/images/tandem-temperature-stream.png) |

**Explore:** [Firmware](firmware/README.md) · [Hardware and Revit model](hardware/README.md) · [Cloud-to-model integration](docs/integration.md) · [Test data](data/README.md)

## The problem

SBEL is exposed to changing outdoor conditions, making the location of a temperature measurement important to its interpretation. The project explored a compact wireless device and a central interface that could connect readings with the relevant building element, rather than leaving them as isolated values in a serial monitor.

![Digital building model of the Sustainable Built Environment Lab](assets/images/sbel-building-model.png)

## My contribution

I contributed to the firmware, Blynk and Azure integration, Autodesk Tandem configuration and testing. My work involved connecting temperature readings from the physical device to the cloud and building model, alongside testing the sensing and data-transfer workflow.

The building model and other project material provide context for that integration. My contribution described here focuses on firmware, connectivity, Tandem and testing.

## How it works

```mermaid
flowchart LR
    A["PT100 RTD probe"] --> B["MAX31865 interface"]
    B --> C["NodeMCU ESP8266"]
    C -->|"MQTT over TLS"| D["Azure IoT Hub"]
    D --> E["Event Grid / webhook"]
    E --> F["Autodesk Tandem stream"]
    F --> G["Reading linked to a model element"]
```

The archived Azure sketch samples the RTD through the MAX31865 and schedules telemetry at a configured 10-second interval. The documented cloud integration routes device telemetry to Tandem, where a reading is mapped to a temperature parameter on a model element.

Earlier Arduino/ESP8266-shield experiments used Blynk to explore wireless readings. Blynk is an earlier development path, not an extra step in the Azure-to-Tandem route above.

The saved sketches and interface screenshots capture different stages of development. In particular, the saved Azure sketch emits a plain-text `Temperature: ...` payload, while the integration documentation describes payload mapping in Tandem. See the [firmware notes](firmware/README.md) for these archive limitations.

## Development and integration

| Stage | Work explored |
| --- | --- |
| Sensor selection and bench testing | Compared temperature-sensing approaches and tested a PT100 RTD with a MAX31865 interface |
| Arduino and Blynk trials | Read the sensor locally and sent values to a connected dashboard through an ESP8266 shield |
| NodeMCU and Azure | Moved to an ESP8266-based board and integrated RTD readings with Azure IoT Hub telemetry |
| Tandem configuration | Imported the building model, configured a temperature parameter and associated an incoming stream with a model element |
| Physical testing | Recorded an ice-water check, indoor-air readings and trials on normal and cool-painted wall panels |

### Early hardware and wireless trials

| Arduino, RTD interface and ESP8266 shield | Close-up of the shield and sensor wiring |
| --- | --- |
| ![Early Arduino-based assembly connected to the MAX31865 RTD interface and ESP8266 shield](assets/images/early-arduino-rtd-assembly.png) | ![Close-up of the stacked Arduino and ESP8266 shield used in the earlier connectivity trials](assets/images/esp8266-shield-closeup.png) |

| Blynk temperature trial | Enclosure before electronics installation |
| --- | --- |
| ![Archived Blynk dashboard showing online status and a temperature gauge during the earlier trial](assets/images/blynk-temperature-trial.png) | ![Polypropylene prototype enclosure before the electronics were fitted](assets/images/prototype-enclosure.png) |

These images document the earlier shield-based development path and the enclosure used for the prototype. The NodeMCU/Azure firmware and assembled sensing device are documented separately above.

### Giving the readings a location

| Model dashboard | Exploded building view and stream table |
| --- | --- |
| ![Tandem dashboard with classified model components and a temperature parameter](assets/images/tandem-dashboard.png) | ![Exploded SBEL model with its configured stream list; several entries have no data](assets/images/tandem-exploded-model.png) |

These are archived project screenshots, not a live public dashboard. Some entries shown in the stream table were unpopulated; their presence does not establish additional connected sensors or humidity monitoring.

<details>
<summary>Additional model views: interior and section inspection</summary>

| Interior view | Section view |
| --- | --- |
| ![Interior perspective of the SBEL building model in the Tandem test facility](assets/images/tandem-interior-view.png) | ![Section inspection of the SBEL building model in the Tandem test facility](assets/images/tandem-section-view.png) |

These views show the model environment explored during Tandem configuration; they are not additional sensing results.

</details>

## Product decisions and learnings

**Connecting data to its physical context.** A reading becomes easier to interpret when someone can see which part of the building it relates to. Linking the stream to the model was an important part of the interface, beyond getting a sensor online.

**Developing the connection in stages.** Local sensor tests and the Blynk trial helped separate sensing and wireless communication before the Azure and Tandem integration introduced additional configuration and payload-mapping work.

**Checking the whole path.** A temperature appearing in the serial monitor does not establish that it has reached the model correctly. Testing involved the sensor reading, cloud delivery and the value shown in Tandem.

**Understanding what a comparison measures.** Indoor-air comparisons and wall-surface trials answer different questions. In the wall tests, the RTD measured the panel while the reference instrument measured outdoor air, so the difference is not a direct sensor-accuracy error.

## Testing and observations

The data archive contains five runs with 12 readings each, recorded at 10-second spacing: an ice-water check, a W13F indoor sample, an SBEL indoor run, a normal wall panel and a cool-painted wall panel.

| Wall-panel testing | SBEL indoor-air comparison |
| --- | --- |
| ![Probe positioned at an external wall panel during physical testing](assets/images/wall-panel-testing.jpeg) | ![Project graph comparing the RTD and DeltaOHM indoor temperature readings](assets/images/indoor-temperature-comparison.png) |

- In the saved ice-water check, RTD readings ranged from **−0.08°C to +0.05°C**, while the reference thermometer recorded 0.0°C.
- In the SBEL indoor-air run, RTD readings were **0.02–0.20°C higher** than the DeltaOHM readings. This describes that short trial, not a certified accuracy specification.
- The wall-panel runs recorded surface temperature alongside outdoor-air temperature. They document the test conditions without establishing cooling performance or energy savings.

The [CSV and spreadsheet](data/README.md) retain all 60 recorded readings. These are short project trials, not evidence of long-term deployment reliability. The configured telemetry interval is also not a measured end-to-end latency guarantee.

<details>
<summary>View the original zero-point calibration table and graph</summary>

![Original two-minute ice-water check showing the RTD readings and the reference thermometer readings](assets/images/zero-point-calibration.png)

The chart corresponds to the `zero_point_check` rows in the data files. It records a one-point comparison in the project setup, rather than a full-range calibration certificate.

</details>

## Technical files

| Location | Contents |
| --- | --- |
| [Azure monitor firmware](firmware/azure_monitor/azure_monitor.ino) | Archived NodeMCU RTD-to-Azure sketch |
| [Configuration example](firmware/azure_monitor/iot_configs.example.h) | Wi-Fi and Azure placeholders; no original credentials |
| [Blynk hardware-serial trial](firmware/blynk_hardware_serial/blynk_hardware_serial.ino) · [software-serial trial](firmware/blynk_software_serial/blynk_software_serial.ino) | Earlier connectivity experiments with different board/serial assumptions |
| [NodeMCU RTD test](firmware/rtd_nodemcu_test/rtd_nodemcu_test.ino) · [Arduino RTD test](firmware/rtd_arduino_test/rtd_arduino_test.ino) | Sensor-reading and fault-reporting sketches |
| [Native Revit model](hardware/revit/sbel-lab-model.rvt) | Available SBEL building model used as integration context |
| [CSV](data/temperature-tests.csv) · [spreadsheet](data/temperature-tests.xlsx) | Values-only exports of the original experimental records |
| [Integration notes](docs/integration.md) · [hardware guide](hardware/README.md) | Data path, model mapping, component roles and archived pin assignments |
| [Media sources](docs/media-sources.md) | Source records for the selected project images |

## Reuse and current limits

The repository is an archive, not a turnkey deployment. The firmware has not been compiled, reconnected to cloud accounts or tested on hardware for this portfolio release. Original dependency versions were not recorded, and the Azure sketch depends on SDK/certificate headers that are not bundled here.

The modified enclosure has no verified ingress-protection rating in this repository. Long-duration operation, automatic recovery and broader environmental performance need further testing. Additional sensing, alerts, predictive analytics and building-control automation discussed in the source material are future ideas, not implemented features claimed here.

See [firmware notes](firmware/README.md) before reusing a sketch. Original library and example-code notices are retained in the technical files; [third-party notices](THIRD_PARTY_NOTICES.md) describe the scope of those dependencies.
