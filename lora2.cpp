#define E32_TTL_1W // Enable for E32 30d modules
#include <SoftwareSerial.h>
#include "LoRa_E32.h"

SoftwareSerial ss(10, 11); // RX, TX for serial monitor
SoftwareSerial mySerial(2, 3); // RX, TX for LoRa module
LoRa_E32 FixajSS(&mySerial);

#define M0 5
#define M1 4

#define ADDRESS 2   // Unique address (0-65000)
#define CHANNEL 20  // Channel value (0-31). Must match receiver

#define TARGET_ADDRESS 1 // Destination LoRa module address

struct Signal {
  char msg[4]; // 3 characters + null terminator
} data;

void setup() {
  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);

  Serial.begin(9600);
  FixajSS.begin();

  configureLoRaE32();

  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);

  delay(500);
  Serial.println("Starting sender...");

  // Assign initial data
  strcpy(data.msg, "efe");
}

void loop() {
  mySerial.listen();
  FixajSS.begin();

  ResponseStatus rs = FixajSS.sendFixedMessage(highByte(TARGET_ADDRESS), lowByte(TARGET_ADDRESS), CHANNEL, &data, sizeof(Signal));
  delay(2100);
}

void configureLoRaE32() {
  digitalWrite(M0, HIGH);
  digitalWrite(M1, HIGH);

  ResponseStructContainer c = FixajSS.getConfiguration();
  Configuration configuration = *(Configuration*)c.data;

  // Configurable settings
  configuration.ADDL = lowByte(ADDRESS);
  configuration.ADDH = highByte(ADDRESS);
  configuration.CHAN = CHANNEL;

  // Optional settings
  configuration.SPED.airDataRate = AIR_DATA_RATE_010_24; // 2.4 kbps
  configuration.OPTION.transmissionPower = POWER_30;     // Max power

  // Advanced settings
  configuration.SPED.uartBaudRate = UART_BPS_9600;
  configuration.SPED.uartParity = MODE_00_8N1;
  configuration.OPTION.fec = FEC_0_OFF;
  configuration.OPTION.fixedTransmission = FT_FIXED_TRANSMISSION;
  configuration.OPTION.wirelessWakeupTime = WAKE_UP_250;
  configuration.OPTION.ioDriveMode = IO_D_MODE_PUSH_PULLS_PULL_UPS;

  // Save configuration
  ResponseStatus rs = FixajSS.setConfiguration(configuration, WRITE_CFG_PWR_DWN_SAVE);
  c.close();
}
