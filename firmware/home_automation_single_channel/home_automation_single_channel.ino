/*
 * Bluetooth Home Automation - Single Channel
 * ------------------------------------------
 * Switches one relay from a phone over a serial Bluetooth module:
 *   send '1'  -> relay ON
 *   send '0'  -> relay OFF
 * Any other character is ignored.
 *
 * Originally stored as home_automation_single_chinal/; renamed to fix the
 * spelling and to match the sketch folder (required by the Arduino IDE).
 * Logic is unchanged - only comments were added.
 *
 * Board : not recorded in the original files
 * Libs  : SoftwareSerial (bundled with the Arduino IDE)
 */

#include <SoftwareSerial.h>

#define DEVICE_PIN  8   // relay input pin (relay is switched ON by a LOW signal)
#define BT_RX       2   // Arduino receives here  (Bluetooth module TX)
#define BT_TX       3   // Arduino transmits here (Bluetooth module RX)

SoftwareSerial bluetooth(BT_RX, BT_TX);

bool deviceState = false;   // false = OFF, true = ON

void setup() {
  pinMode(DEVICE_PIN, OUTPUT);
  digitalWrite(DEVICE_PIN, HIGH); // Relay OFF at start

  Serial.begin(9600);       // USB serial monitor
  bluetooth.begin(9600);    // Bluetooth module baud rate

  Serial.println("Bluetooth Home Automation Ready");
  bluetooth.println("System Ready");
}

void loop() {
  if (bluetooth.available()) {
    char cmd = bluetooth.read();

    if (cmd == '1') {
      deviceState = true;
      updateDevice();
    }
    else if (cmd == '0') {
      deviceState = false;
      updateDevice();
    }
  }
}

// Drive the relay pin: LOW = relay ON, HIGH = relay OFF
void updateDevice() {
  digitalWrite(DEVICE_PIN, deviceState ? LOW : HIGH);
  Serial.println(deviceState ? "RELAY ON" : "RELAY OFF");
}
