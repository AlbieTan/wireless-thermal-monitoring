# Hardware and building model

## Physical sensing device

![Assembled sensing device in its enclosure](../assets/images/sensor-device.png)

| Component | Role |
| --- | --- |
| PT100 RTD probe | Temperature sensing |
| MAX31865 interface | Read the RTD via SPI |
| NodeMCU ESP8266 | Run the final archived sensing/networking sketch |
| USB power connection | Power the demonstrated assembly |
| Polypropylene storage-box enclosure | House the prototype electronics |

Earlier Blynk trials used an Arduino-style board with an ESP8266 AT shield. The final Azure snapshot uses the ESP8266 board's native Wi-Fi. The [firmware guide](../firmware/README.md) records the different serial and sensor pins.

For the NodeMCU snapshot, the MAX31865 constructor order is CS → D1, DI → D2, DO → D3, CLK → D4. The code configures a four-wire PT100 and a 430-ohm reference resistor. This is a record of the saved configuration, not a complete verified reproduction wiring diagram.

The archive contains no native enclosure CAD, PCB design or manufacturing package. Its photographs show a modified storage box; no tested enclosure ingress-protection rating is established here.

## Native building model

[Download or inspect the Revit archive](revit/sbel-lab-model.rvt)

![SBEL model](../assets/images/sbel-building-model.png)

The file is copied from the supplied project archive, originally named `FYP_SBE_Lab_Model (2).rvt`. It provides the building geometry used as context for the Tandem integration. The portfolio owner's stated contribution is firmware, connectivity, Tandem configuration and testing; this model's inclusion does not attribute its modelling to him.

Open the file in a compatible Autodesk Revit installation, using a copy if conversion is required. The file has not been opened, upgraded or validated in Revit for this release. Live Tandem connections and their configuration are not reproduced simply by opening the RVT file.
