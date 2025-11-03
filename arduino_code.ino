// #include <Servo.h>

// // Joystick
// int joyX = A4;
// int joyY = A5;
// int joyBtn = 13;

// // Servá
// Servo baseServo;
// Servo armServo;
// Servo elbowServo;
// Servo wristServo;
// Servo wristServo2;
// Servo gripperServo;

// int basePin = 11;
// int armPin = 2;
// int elbowPin = 13;
// int wristPin = 8;
// int wristPin2 = 9;
// int gripperPin = 10;

// // Ovládací mód (0–4)
// int mode = 0;
// bool lastBtnState = HIGH;

// // Počiatočné uhly
// int baseAngle = 90;
// int armAngle = 0;
// int elbowAngle = 90;
// int wristAngle = 90;
// int wristAngle2 = 90;
// int gripperAngle = 90;

// void setup() {
//   baseServo.attach(basePin);
//   armServo.attach(armPin);
//   elbowServo.attach(elbowPin);
//   wristServo.attach(wristPin);
//   wristServo2.attach(wristPin2);
//   gripperServo.attach(gripperPin);

//   baseServo.write(baseAngle);
//   armServo.write(armAngle);
//   elbowServo.write(elbowAngle);
//   wristServo2.write(wristAngle2);
//   wristServo.write(wristAngle);
//   gripperServo.write(gripperAngle);

//   pinMode(joyBtn, INPUT_PULLUP);
//   Serial.begin(9600);
//   Serial.println("Starting robotic arm control...");
// }

// void loop() {
//   int btnState = digitalRead(joyBtn);
//   if (btnState == LOW && lastBtnState == HIGH) {
//     mode = (mode + 1) % 6;
//     Serial.print("Switched to mode "); 
//     Serial.println(mode);
//     delay(300);
//   }
//   lastBtnState = btnState;

//   int xVal = analogRead(joyX);
//   int yVal = analogRead(joyY);
//   int deadzone = 80;

//   if (mode == 0) {
//     if (xVal > 512 + deadzone) baseAngle += 2;
//     if (xVal < 512 - deadzone) baseAngle -= 2;
//     baseAngle = constrain(baseAngle, 0, 180);
//     baseServo.write(baseAngle);
//     Serial.print("Mode 0 → Base: "); 
//     Serial.println(baseAngle);
//   }

//   else if (mode == 1) {
//     if (yVal > 512 + deadzone) armAngle += 2;
//     if (yVal < 512 - deadzone) armAngle -= 2;
//     armAngle = constrain(armAngle, 0, 120);
//     armServo.write(armAngle);
//     Serial.print("Mode 1 → Arm: "); 
//     Serial.println(armAngle);
//   }


//   else if (mode == 2) {
//     if (yVal > 512 + deadzone) elbowAngle += 2;
//     if (yVal < 512 - deadzone) elbowAngle -= 2;
//     elbowAngle = constrain(elbowAngle, 0, 180);
//     elbowServo.write(elbowAngle);
//     Serial.print("Mode 2 → Elbow: "); 
//     Serial.println(elbowAngle);
//   }

//   else if (mode == 3) {
//     if (yVal > 512 + deadzone) wristAngle += 2;
//     if (yVal < 512 - deadzone) wristAngle -= 2;
//     wristAngle = constrain(wristAngle, 0, 180);
//     wristServo.write(wristAngle);
//     Serial.print("Mode 3 → Wrist: "); 
//     Serial.println(wristAngle);
//   }

//   else if (mode == 4) {
//     if (yVal > 512 + deadzone) wristAngle2 += 2;
//     if (yVal < 512 - deadzone) wristAngle2 -= 2;
//     wristAngle2 = constrain(wristAngle2, 0, 180);
//     wristServo2.write(wristAngle2);
//     Serial.print("Mode 4 → Wrist 2: "); 
//     Serial.println(wristAngle2);
//   }

//   else if (mode == 5) {
//     if (xVal > 512 + deadzone) gripperAngle += 2; 
//     if (xVal < 512 - deadzone) gripperAngle -= 2; 
//     gripperAngle = constrain(gripperAngle, 40, 120);
//     gripperServo.write(gripperAngle);
//     Serial.print("Mode 5 → Gripper: "); 
//     Serial.println(gripperAngle);
//   }

//   delay(50);
// }


#include <SoftwareSerial.h>
#include "WiFly.h"
#define SSID "" 
#define KEY ""
// WIFLY_AUTH_OPEN / WIFLY_AUTH_WPA1 / WIFLY_AUTH_WPA1_2 / WIFLY_AUTH_WPA2_PSK
#define AUTH WIFLY_AUTH_WPA2_PSK

SoftwareSerial uart(2, 3); // sériové pripojenie k pinom TX a RX pre WiFi shield.
WiFly wifly(&uart);  //objekt knižnice WiFly. Ako parameter je sériové pripojenie k WiFi shield vytvoreného vyššie


void setup()
{
  uart.begin(9600); // sériové pripojenie k WiFi shield -u
  Serial.begin(9600); // pripojenie k sériovej konzole Arduina
  wifly.reset(); // reset shield -u

  while(wifly.join(SSID, KEY, AUTH) == false)
  {
    Serial.println("Failed to connect to accesspoint. Will try again.");
  }

  Serial.println("Connected to access point!");
}

void loop()
{

}