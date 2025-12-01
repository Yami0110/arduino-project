// Testovanie ramena pomocou joystick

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





// Testovanie farebneho senzora s ramenom

// #include <Servo.h>

// // ==== SERVÁ ====
// Servo gripperServo;

// // Gripper pin
// int gripperPin = 10;

// // Gripper rozsahy
// int gripperOpen = 120;   // otvorené
// int gripperClosed = 40;  // zatvorené

// // ==== TCS3200 SENZOR ====
// int S0 = 4;
// int S1 = 5;
// int S2 = 7;
// int S3 = 11;
// int sensorOut = 6;

// void setup() {
//   Serial.begin(9600);

//   // Servo
//   gripperServo.attach(gripperPin);
//   gripperServo.write(gripperOpen);  // začni otvorený

//   // Sensor pins
//   pinMode(S0, OUTPUT);
//   pinMode(S1, OUTPUT);
//   pinMode(S2, OUTPUT);
//   pinMode(S3, OUTPUT);
//   pinMode(sensorOut, INPUT);

//   // Nastav frekvenciu na 20%
//   digitalWrite(S0, HIGH);
//   digitalWrite(S1, LOW);

//   Serial.println("=== SENSOR + GRIPPER TEST START ===");
// }

// void loop() {

//   // ---- MERANIE FARIEB ----

//   // Red
//   digitalWrite(S2, LOW);
//   digitalWrite(S3, LOW);
//   delay(20);
//   int red = pulseIn(sensorOut, LOW);

//   // Green
//   digitalWrite(S2, HIGH);
//   digitalWrite(S3, HIGH);
//   delay(20);
//   int green = pulseIn(sensorOut, LOW);

//   // Blue
//   digitalWrite(S2, LOW);
//   digitalWrite(S3, HIGH);
//   delay(20);
//   int blue = pulseIn(sensorOut, LOW);

//   // Výpis hodnôt
//   Serial.print("R: "); Serial.print(red);
//   Serial.print("  G: "); Serial.print(green);
//   Serial.print("  B: "); Serial.println(blue);

//   // ---- DETEKCIA BIELEJ ----

//   bool isWhite = false;

//   // Biela = všetky hodnoty nízke a podobné
//   if (red < 500 && green < 500 && blue < 500) {
//     int maxDiff = max(max(abs(red - green), abs(green - blue)), abs(red - blue));
    
//     if (maxDiff < 120) { 
//       isWhite = true;
//     }
//   }

//   // ---- REAKCIA GRIPPERA ----
//   if (isWhite) {
//     Serial.println("BIELA zistena → zatvaram gripper");
//     gripperServo.write(gripperOpen);
//   } else {
//     Serial.println("Nie je biela → otvaram gripper");
//     gripperServo.write(gripperClosed);
//   }

//   delay(200);
// }







// #include <SoftwareSerial.h>
// #include "WiFly.h"

// SoftwareSerial wiflyUart(2, 3);
// WiFly wifly(&wiflyUart);

// void setup() {
//   wiflyUart.begin(9600);
//   Serial.begin(9600);

//   delay(1000);
//   wifly.reset();
//   delay(1500);

//   // Force DHCP
//   wifly.sendCommand("set ip dhcp 1\r");
//   delay(200);
//   wifly.sendCommand("set ip address 0.0.0.0\r");
//   delay(200);
//   wifly.sendCommand("save\r");
//   delay(300);

//   // Set web port
//   wifly.sendCommand("set ip local 80\r");
//   delay(100);

//   // No auto text on connect
//   wifly.sendCommand("set comm remote 0\r");
//   delay(100);

//   // Mark connection start
//   wifly.sendCommand("set comm open *OPEN*\r");
//   delay(100);

//   Serial.println("Pripajam sa...");
//   if (wifly.join("IAmAtomicWifi", "kagenou159", WIFLY_AUTH_WPA2_PSK)) {
//     Serial.println("WiFi OK");
//   } else {
//     Serial.println("WiFi FAILED");
//   }

//   Serial.println("IP:");
//   wifly.sendCommand("get ip\r");
//   delay(300);

//   char c;
//   while (wifly.receive((uint8_t*)&c, 1, 50) > 0) {
//     Serial.print(c);
//   }

//   Serial.println("\nSERVER READY");
// }

// void loop() {
//   if (wifly.available()) {
//     if (wiflyUart.find("*OPEN*")) {
//       Serial.println("New HTTP request...");

//       delay(1000);

//       String response = 
//         "HTTP/1.1 200 OK\r\n"
//         "Content-Type: text/plain\r\n\r\n"
//         "Arduino WebServer OK";

//       wiflyUart.print(response);
//     }
//   }
// }










// // Base 90° dolava a spat

// #include <Servo.h>

// Servo baseServo;
// int basePin = 11;

// void setup() {
//   Serial.begin(9600);
//   baseServo.attach(basePin);

//   int center = 90;
//   int left = 150;   // cca 90° doľava (upravíš podľa mechaniky)

//   // štart v strede
//   baseServo.write(center);
//   delay(2000);

//   Serial.println("Otacam 90 stupnov dolava");

//   // pomaly dolava
//   for (int a = center; a <= left; a++) {
//     baseServo.write(a);
//     delay(20);
//   }

//   delay(1000); // pausa v lavom krajnom bode

//   Serial.println("Vraciam sa naspat");

//   // pomaly naspäť do stredu
//   for (int a = left; a >= center; a--) {
//     baseServo.write(a);
//     delay(20);
//   }

//   Serial.println("Hotovo");
// }

// void loop() {
//   // nic nerobíme
// }





// #include <Servo.h>

// Servo armServo;
// int armPin = 2;

// void setup() {
//   Serial.begin(9600);
//   armServo.attach(armPin);

//   int armHigh = 30;  // ✅ HORE (nastav podľa seba: 15–30)
//   int armLow  = 80;  // ✅ DOLE

//   // 1️⃣ ŠTART – RAMENO HORE
//   armServo.write(armHigh);
//   delay(2000);

//   Serial.println("Klesam ramenom dole");

//   // 2️⃣ POMALY DOLE
//   for (int a = armHigh; a <= armLow; a++) {
//     armServo.write(a);
//     delay(20);
//   }

//   delay(1000);

//   Serial.println("Vraciam rameno hore");

//   // 3️⃣ POMALY SPÄŤ HORE
//   for (int a = armLow; a >= armHigh; a--) {
//     armServo.write(a);
//     delay(20);
//   }

//   Serial.println("Hotovo");
// }

// void loop() {
// }



// #include <Servo.h>

// Servo armServo;
// int armPin = 2;

// void setup() {
//   Serial.begin(9600);
//   armServo.attach(armPin);

//   int armHigh = 0;  // ✅ poloha HORE (doladíš podľa mechaniky)

//   armServo.write(armHigh);

//   Serial.println("Rameno nastavene do hornej polohy");
// }

// void loop() {
//   // nič nerobíme
// }


// #include <Servo.h>

// Servo armServo;
// int armPin = 2;

// void setup() {
//   Serial.begin(9600);
//   armServo.attach(armPin);

//   int armHigh = 0;  

//   armServo.write(armHigh);

//   Serial.println("Rameno nastavene do hornej polohy");
// }

// void loop() {
//   // nič nerobíme
// }

















// #include <Servo.h>
// #include <SoftwareSerial.h>
// #include "WiFly.h"

// // ================= WIFI =================
// #define WIFI_SSID "Dns"
// #define WIFI_PASS "00000001"

// SoftwareSerial wifiSerial(2, 3); // RX, TX
// WiFly wifly(&wifiSerial);

// // ================= SERVÁ =================
// Servo baseServo;
// Servo armServo;
// Servo elbowServo;
// Servo gripperServo;

// int baseAngle = 90;
// int armAngle = 30;
// int elbowAngle = 90;
// int gripperAngle = 110;

// #define BASE_MIN 0
// #define BASE_MAX 180
// #define ARM_MIN 20
// #define ARM_MAX 80
// #define ELBOW_MIN 60
// #define ELBOW_MAX 140
// #define GRIP_MIN 40
// #define GRIP_MAX 120

// void setup() {
//   Serial.begin(9600);
//   wifiSerial.begin(9600);

//   // === Servá ===
//   baseServo.attach(11);
//   armServo.attach(2);
//   elbowServo.attach(13);
//   gripperServo.attach(10);

//   baseServo.write(baseAngle);
//   armServo.write(armAngle);
//   elbowServo.write(elbowAngle);
//   gripperServo.write(gripperAngle);

//   delay(1000);
//   wifly.reset();
//   delay(2000);

//   wifly.sendCommand("set ip local 80\r");
//   wifly.sendCommand("set comm remote 0\r");
//   wifly.sendCommand("set comm open *OPEN*\r");

//   Serial.println("Connecting WiFi...");
//   if (wifly.join(WIFI_SSID, WIFI_PASS, WIFLY_AUTH_WPA2_PSK)) {
//     Serial.println("WiFi OK");
//   } else {
//     Serial.println("WiFi FAILED");
//   }

//   wifly.sendCommand("get ip\r");
//   delay(500);

//   char c;
//   while (wifly.receive((uint8_t*)&c, 1, 100) > 0) {
//     Serial.print(c);
//   }

//   Serial.println("\nREADY");
// }

// void loop() {
//   if (!wifly.available()) return;

//   if (!wifiSerial.find("*OPEN*")) return;

//   delay(500);

//   String req = "";
//   while (wifly.available()) {
//     char c = wifly.read();
//     req += c;
//   }

//   Serial.println(req);

//   // ======= PARSER URL =======
//   if (req.indexOf("base_left") > 0)   baseAngle = max(BASE_MIN, baseAngle - 5);
//   if (req.indexOf("base_right") > 0)  baseAngle = min(BASE_MAX, baseAngle + 5);
//   if (req.indexOf("arm_up") > 0)      armAngle  = max(ARM_MIN, armAngle - 5);
//   if (req.indexOf("arm_down") > 0)    armAngle  = min(ARM_MAX, armAngle + 5);
//   if (req.indexOf("elbow_up") > 0)    elbowAngle = max(ELBOW_MIN, elbowAngle - 5);
//   if (req.indexOf("elbow_down") > 0)  elbowAngle = min(ELBOW_MAX, elbowAngle + 5);
//   if (req.indexOf("grip_open") > 0)   gripperAngle = min(GRIP_MAX, gripperAngle + 5);
//   if (req.indexOf("grip_close") > 0)  gripperAngle = max(GRIP_MIN, gripperAngle - 5);

//   baseServo.write(baseAngle);
//   armServo.write(armAngle);
//   elbowServo.write(elbowAngle);
//   gripperServo.write(gripperAngle);

//   // ======= HTTP RESPONSE =======
//   wifiSerial.println("HTTP/1.1 200 OK");
//   wifiSerial.println("Content-Type: text/plain");
//   wifiSerial.println("Connection: close");
//   wifiSerial.println();
//   wifiSerial.println("OK");
// }



#include <Servo.h>
#include <SoftwareSerial.h>
#include "WiFly.h"

// ========= WIFI =========
#define WIFI_SSID "Dns"
#define WIFI_PASS "00000001"

SoftwareSerial wifiSerial(2, 3);  // RX, TX
WiFly wifly(&wifiSerial);

// ========= SERVO =========
Servo baseServo;

void setup() {
  Serial.begin(9600);
  wifiSerial.begin(9600);

  Serial.println("=== BOOT ===");

  // Servo – iba pripojíme, nehýbeme
  baseServo.attach(11);
  baseServo.write(90);
  Serial.println("Servo OK");

  delay(1000);

  Serial.println("Reset WiFly...");
  wifly.reset();
  delay(3000);

  Serial.println("Joining WiFi...");
  bool ok = wifly.join(WIFI_SSID, WIFI_PASS, WIFLY_AUTH_WPA2_PSK);

  if (ok) {
    Serial.println("✅ WIFI CONNECTED");
  } else {
    Serial.println("❌ WIFI FAILED");
  }

  Serial.println("=== READY ===");
}

void loop() {
  // zatiaľ nič
}





// #include <SoftwareSerial.h>
// #include "WiFly.h"

// #define WIFI_SSID "Dns"
// #define WIFI_PASS "00000001"

// SoftwareSerial wifiSerial(2, 3);  // RX, TX
// WiFly wifly(&wifiSerial);

// void setup() {
//   Serial.begin(9600);
//   wifiSerial.begin(9600);

//   Serial.println("=== WIFI TEST ===");
//   delay(1000);

//   wifly.reset();
//   delay(3000);

//   Serial.println("Trying to join WiFi...");

//   if (wifly.join(WIFI_SSID, WIFI_PASS, WIFLY_AUTH_WPA2_PSK)) {
//     Serial.println("✅ WIFI CONNECTED");
//   } else {
//     Serial.println("❌ WIFI FAILED");
//   }
// }

// void loop() {
//   // nič nerobíme
// }



