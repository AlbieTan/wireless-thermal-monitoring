// Archived project sketch; configuration sanitised for publication. See firmware/README.md.
#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <ESP8266_Lib.h>
#include <BlynkSimpleShieldEsp8266.h>

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Software Serial on Uno, Nano...
#include <SoftwareSerial.h>
SoftwareSerial EspSerial(2, 3); // RX, TX

// Your ESP8266 baud rate:
#define ESP8266_BAUD 9600

ESP8266 wifi(&EspSerial);

//RTD Sensor codes
#include <Adafruit_MAX31865.h>

// Using software SPI: CS, DI, DO, CLK
Adafruit_MAX31865 thermo = Adafruit_MAX31865(10, 11, 12, 13);

// The value of the Rref resistor (430.0 for PT100)
#define RREF 430.0

// The 'nominal' 0-degrees-C resistance of the sensor (100.0 for PT100)
#define RNOMINAL  100.0

void setup()
{
  // Debug console
  Serial.begin(9600);
  delay(10);

  EspSerial.println("AT+RST");
  delay(1000);
  while (EspSerial.available()) {
    EspSerial.read();
  }

  // Set ESP8266 baud rate
  EspSerial.begin(ESP8266_BAUD);
  delay(10);

  Blynk.begin(BLYNK_AUTH_TOKEN, wifi, ssid, pass);

  //Leaving a line in between each reading
  Serial.println();

  Serial.println("Adafruit MAX31865 PT100 Sensor Temperature Reading");
  thermo.begin(MAX31865_4WIRE);  // Initialising sensor to 4WIRE
}

void loop()
{
  Blynk.run();

  float t = thermo.temperature(RNOMINAL, RREF);

  //Reading and printing temperature reading
  Serial.print("Temperature = ");
  Serial.println(t);

  Blynk.virtualWrite(V0, t);

  // Check and print any faults
  uint8_t fault = thermo.readFault();
  if (fault) {
    Serial.print("Fault 0x"); Serial.println(fault, HEX);
    if (fault & MAX31865_FAULT_HIGHTHRESH) {
      Serial.println("RTD High Threshold");
    }
    if (fault & MAX31865_FAULT_LOWTHRESH) {
      Serial.println("RTD Low Threshold");
    }
    if (fault & MAX31865_FAULT_REFINLOW) {
      Serial.println("REFIN- > 0.85 x Bias");
    }
    if (fault & MAX31865_FAULT_REFINHIGH) {
      Serial.println("REFIN- < 0.85 x Bias - FORCE- open");
    }
    if (fault & MAX31865_FAULT_RTDINLOW) {
      Serial.println("RTDIN- < 0.85 x Bias - FORCE- open");
    }
    if (fault & MAX31865_FAULT_OVUV) {
      Serial.println("Under/Over voltage");
    }
    thermo.clearFault();
  }

  //Leaving a line in between each reading
  Serial.println();

  //Leave a delay
  delay(1000);
}
