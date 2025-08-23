#define E32_TTL_1W // Enable for E32 30d modules
#include <SoftwareSerial.h>
#include "LoRa_E32.h"

SoftwareSerial ss(10, 11); // RX, TX for serial monitor
SoftwareSerial mySerial(2, 3); // RX, TX for LoRa module
LoRa_E32 FixajSS(&mySerial);

#define M0 5
#define M1 4

#define ADDRESS 1   // Set a unique address (0-65000)
#define CHANNEL 20  // Channel value (0-31). Must match other modules.

#define TARGET_ADDRESS 2 // Destination LoRa module address

struct Signal {
  char password[9]; // 8 characters + null terminator
  char msg[50];
} data;

struct Signal2 {
  char msg2[49];
  char password2[9]; 
} data2;

void setup() {
  pinMode(M0, OUTPUT);
  pinMode(M1, OUTPUT);

  Serial.begin(9600);
  FixajSS.begin();

  configureLoRaE32();

  digitalWrite(M0, LOW);
  digitalWrite(M1, LOW);

  delay(500);


  // Assign initial data
  strcpy(data.password, "password");
  strcpy(data.msg, "the message");
}

void loop() {
  ss.listen();
  ss.begin(9600);
  delay(1000);

  mySerial.listen();
  FixajSS.begin();

  ResponseStatus rs = FixajSS.sendFixedMessage(highByte(TARGET_ADDRESS), lowByte(TARGET_ADDRESS), CHANNEL, &data, sizeof(Signal));
  delay(3000);

  ResponseStructContainer rsc = FixajSS.receiveMessage(sizeof(Signal2));
  struct Signal2 data2 = *(Signal2*)rsc.data;
  rsc.close();

  if (strcmp(data2.password2, "aves2024") == 0) {
    Serial.print("<");
    Serial.print(data2.msg2);
    Serial.println(">");
  }
}

void configureLoRaE32() {
  digitalWrite(M0, HIGH);
  digitalWrite(M1, HIGH);

  ResponseStructContainer c;
  c = FixajSS.getConfiguration();
  Configuration configuration = *(Configuration*)c.data;

  // Configurable settings
  configuration.ADDL = lowByte(ADDRESS);
  configuration.ADDH = highByte(ADDRESS);
  configuration.CHAN = CHANNEL;

  // Optional settings
  configuration.SPED.airDataRate = AIR_DATA_RATE_010_24; // 2.4 kbps
  configuration.OPTION.transmissionPower = POWER_30;     // Max power for E32 30d modules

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
