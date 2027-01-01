# From sensor reading to building element

This is a summary of the implementation documented in the supplied project material. It records the historical architecture rather than current service-specific setup instructions.

## Development paths

1. **Bench sensing:** read the PT100 through the MAX31865 and inspect serial output and fault flags.
2. **Blynk connectivity trial:** send temperature readings to Blynk virtual pin V0 through an ESP8266 shield.
3. **Azure telemetry:** use NodeMCU's Wi-Fi and an Azure-SDK-based MQTT/TLS client to send RTD readings to an IoT Hub device endpoint.
4. **Model integration:** use Azure event delivery and a Tandem connection to associate incoming readings with a model element's temperature parameter.

The supplied Azure-to-Tandem documentation describes an IoT Hub device-telemetry event subscription, an Event Grid webhook endpoint supplied by Tandem and an authorization header. The building model was imported into a Tandem facility and a temperature parameter configured before incoming stream data was mapped to it.

![Archived connected temperature stream](../assets/images/tandem-temperature-stream.png)

## Interpreting the screens

The connected-stream image demonstrates a project temperature value and historical chart in the model interface. Other saved views contain additional named streams with no data. These names do not demonstrate connected humidity sensors, complete building coverage or active control of equipment.

## Payload and mapping

The saved sketch's payload is a string of the form `Temperature: 25.22`. The integration documents describe selecting a temperature value from a payload and assigning it to the model parameter. The archive does not contain a complete versioned cloud configuration tying every saved sketch to every screenshot. These are documented development stages; reproducing the route requires aligning the device payload with the connection's parsing and mapping.

## What would need to be configured again

- A Wi-Fi network, IoT Hub device identity and local device configuration.
- A compatible firmware dependency set and certificate configuration.
- An appropriate telemetry subscription/delivery route and Tandem connection.
- Model import, parameter setup, element/stream association and payload mapping.
- Verification that serial, cloud and model readings correspond, including stale readings and disconnections.

No original service keys, connection strings, webhook addresses or access tokens are included. The cloud resources have not been recreated for this portfolio release.
