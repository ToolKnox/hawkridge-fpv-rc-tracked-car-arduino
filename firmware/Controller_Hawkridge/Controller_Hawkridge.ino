// Controller sketch for the FPV RC tracked car (Arduino Nano + nRF24L01 + two joysticks).
// Modified by Hawkridge from "Controller Code.ino" by Morrisl4 (Instructables, CC BY-NC-SA 4.0):
// https://www.instructables.com/3D-Printed-Arduino-FPV-RC-Tracked-Car-With-Control/
// This modified file is shared under the same licence, CC BY-NC-SA 4.0.
// Changes: the three joystick values go out in ONE radio packet (the original sent three
// packets, so a lost packet could swap drive and steering on the car), and the String
// objects are replaced by plain integers. Pins, radio address and power level are unchanged.
// Flash this together with TrackedCar_Hawkridge.ino; it does not work with the original car sketch.

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(8, 9);  // CE, CSN (unchanged)
const byte address[6] = "00001";

int16_t packet[3];  // [0] left stick X (drive), [1] left stick Y (turn), [2] right stick Y (camera servo)

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
  pinMode(2, INPUT_PULLUP);  // right stick button (read, not sent)
  pinMode(3, INPUT_PULLUP);  // left stick button (read, not sent)
}

void loop() {
  packet[0] = analogRead(A0);  // left stick X
  packet[1] = analogRead(A1);  // left stick Y
  packet[2] = analogRead(A5);  // right stick Y
  bool ok = radio.write(&packet, sizeof(packet));

  Serial.print("LXJ: "); Serial.print(packet[0]);
  Serial.print(" | LYJ: "); Serial.print(packet[1]);
  Serial.print(" | RYJ: "); Serial.print(packet[2]);
  Serial.print(" | Rpot: "); Serial.print(analogRead(A3));
  Serial.print(" | Lpot: "); Serial.print(analogRead(A2));
  Serial.print(" | sent: "); Serial.println(ok ? "ok" : "no ack");
  delay(40);  // about 25 packets per second
}
