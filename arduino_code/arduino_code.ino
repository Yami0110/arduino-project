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


// #include <SoftwareSerial.h>
// #include "WiFly.h"

// #define SSID      "I-am-atomic-wifi"
// #define KEY       "kagenou159"
// // check your access point's security mode, mine was WPA20-PSK
// // if yours is different you'll need to change the AUTH constant, see the file WiFly.h for avalable security codes
// #define AUTH      WIFLY_AUTH_WPA2_PSK

// int flag = 0;

// // Pins' connection
// // Arduino       WiFly
// //  2    <---->    TX
// //  3    <---->    RX

// SoftwareSerial wiflyUart(2, 3); // create a WiFi shield serial object
// WiFly wifly(&wiflyUart); // pass the wifi siheld serial object to the WiFly class

// void setup()
// {
//     wiflyUart.begin(9600); // start wifi shield uart port
//     Serial.begin(9600); // start the arduino serial port
//     Serial.println("--------- WIFLY Webserver --------");

//     // wait for initilization of wifly
//     delay(1000);

//     wifly.reset(); // reset the shield
//     delay(1000);
//     //set WiFly params

//     wifly.sendCommand("set ip local 80\r"); // set the local comm port to 80
//     delay(100);

//     wifly.sendCommand("set comm remote 0\r"); // do not send a default string when a connection opens
//     delay(100);

//     wifly.sendCommand("set comm open *OPEN*\r"); // set the string that the wifi shield will output when a connection is opened
//     delay(100);

//     Serial.println("Join " SSID );
//     if (wifly.join(SSID, KEY, AUTH)) {
//         Serial.println("OK");
//     } else {
//         Serial.println("Failed");
//     }

//     delay(5000);

//     wifly.sendCommand("get ip\r");
//     char c;

//     while (wifly.receive((uint8_t *)&c, 1, 300) > 0) { // print the response from the get ip command
//         Serial.print((char)c);
//     }

//     Serial.println("Web server ready");

// }

// void loop()
// {

//     if(wifly.available())
//     { // the wifi shield has data available
//         if(wiflyUart.find("*OPEN*")) // see if the data available is from an open connection by looking for the *OPEN* string
//         {
//             Serial.println("New Browser Request!");
//             delay(1000); // delay enough time for the browser to complete sending its HTTP request string
//             // send HTTP header
//             wiflyUart.println("HTTP/1.1 200 OK");
//             wiflyUart.println("Content-Type: text/html; charset=UTF-8");
//             wiflyUart.println("Content-Length: 244"); // length of HTML code
//             wiflyUart.println("Connection: close");
//             wiflyUart.println();

//             // send webpage's HTML code
//             wiflyUart.print("<html>");
//             wiflyUart.print("<head>");
//             wiflyUart.print("<title>My WiFI Shield Webpage</title>");
//             wiflyUart.print("</head>");
//             wiflyUart.print("<body>");
//             wiflyUart.print("<h1>Hello World!</h1>");
//             wiflyUart.print("<h3>This website is served from my WiFi module</h3>");
//             wiflyUart.print("<a href=\"http://yahoo.com\">Yahoo!</a> <a href=\"http://google.com\">Google</a>");
//             wiflyUart.print("<br/><button>My Button</button>");
//             wiflyUart.print("</body>");
//             wiflyUart.print("</html>");
//         }
//     }
// }


#include <SoftwareSerial.h>
#include "WiFly.h"

#define SSID  "I-am-atomic-wifi"
#define KEY   "kagenou159"
#define AUTH  WIFLY_AUTH_WPA2_PSK

SoftwareSerial wiflyUart(2, 3); 
WiFly wifly(&wiflyUart);

void setup() {
  Serial.begin(9600);
  wiflyUart.begin(9600);

  Serial.println("--------- WIFLY Webserver --------");
  delay(1000);

  wifly.reset();
  delay(1000);

  wifly.sendCommand("set ip local 80\r");
  delay(100);
  wifly.sendCommand("set comm remote 0\r");
  delay(100);
  wifly.sendCommand("set comm open *OPEN*\r");
  delay(100);

  Serial.print("🔗 Joining network: ");
  Serial.println(SSID);
  if (wifly.join(SSID, KEY, AUTH)) {
    Serial.println("Joined successfully!");
  } else {
    Serial.println("Failed to join network!");
    while (1);
  }

  delay(3000);
  Serial.println("IP Info:");
  wifly.sendCommand("get ip\r");
  char c;
  while (wifly.receive((uint8_t *)&c, 1, 300) > 0) {
    Serial.print((char)c);
  }

  Serial.println("\nWeb server ready!");
}

void loop() {
  if (wifly.available()) {
    if (wiflyUart.find("*OPEN*")) {
      Serial.println("\nNew browser request detected!");
      delay(800); // počkaj, kým browser odošle celý request

      // načítaj celý request
      String req = "";
      while (wifly.available()) {
        char c = wifly.read();
        req += c;
      }

      Serial.print("Request: ");
      Serial.println(req);

      // ak klikneš na tlačidlo, v URL bude "?button=1"
      if (req.indexOf("GET /?button=1") >= 0) {
        Serial.println("Button clicked!");
      }

      // pošli odpoveď prehliadaču
      wiflyUart.println("HTTP/1.1 200 OK");
      wiflyUart.println("Content-Type: text/html; charset=UTF-8");
      wiflyUart.println("Connection: close");
      wiflyUart.println();

      wiflyUart.println("<!DOCTYPE html><html><head><title>WiFly Test</title></head><body>");
      wiflyUart.println("<h2>WiFly - Button Test</h2>");
      wiflyUart.println("<form action='/' method='get'>");
      wiflyUart.println("<button name='button' value='1'>Click me!</button>");
      wiflyUart.println("</form>");
      wiflyUart.println("</body></html>");
    }
  }
}








// #include <Servo.h>
// #include <SoftwareSerial.h>
// #include "WiFly.h"

// #define SSID "I-am-atomic-wifi"
// #define KEY  "kagenou159"
// #define AUTH WIFLY_AUTH_WPA2_PSK

// SoftwareSerial uart(2, 3);
// WiFly wifly(&uart);

// Servo baseServo, armServo, elbowServo, wristServo, gripperServo;
// int baseAngle=90, armAngle=90, elbowAngle=90, wristAngle=90, gripperAngle=90;

// void applyCommand(String cmd) {
//   if (cmd.indexOf("base_left") >= 0) baseServo.write(baseAngle = constrain(baseAngle - 5, 0, 180));
//   if (cmd.indexOf("base_right") >= 0) baseServo.write(baseAngle = constrain(baseAngle + 5, 0, 180));
//   if (cmd.indexOf("arm_up") >= 0) armServo.write(armAngle = constrain(armAngle + 5, 0, 120));
//   if (cmd.indexOf("arm_down") >= 0) armServo.write(armAngle = constrain(armAngle - 5, 0, 120));
//   if (cmd.indexOf("elbow_up") >= 0) elbowServo.write(elbowAngle = constrain(elbowAngle + 5, 0, 180));
//   if (cmd.indexOf("elbow_down") >= 0) elbowServo.write(elbowAngle = constrain(elbowAngle - 5, 0, 180));
//   if (cmd.indexOf("wrist_up") >= 0) wristServo.write(wristAngle = constrain(wristAngle + 5, 0, 180));
//   if (cmd.indexOf("wrist_down") >= 0) wristServo.write(wristAngle = constrain(wristAngle - 5, 0, 180));
//   if (cmd.indexOf("grip_open") >= 0) gripperServo.write(gripperAngle = constrain(gripperAngle + 5, 40, 120));
//   if (cmd.indexOf("grip_close") >= 0) gripperServo.write(gripperAngle = constrain(gripperAngle - 5, 40, 120));
// }

// void setup() {
//   Serial.begin(9600);
//   uart.begin(9600);

//   baseServo.attach(5);
//   armServo.attach(6);
//   elbowServo.attach(7);
//   wristServo.attach(8);
//   gripperServo.attach(9);

//   Serial.println("WiFly reset...");
//   wifly.reset();
//   delay(1000);

//   Serial.println("Connecting...");
//   while(!wifly.join(SSID, KEY, AUTH)) {
//     Serial.println("Retry...");
//     delay(1000);
//   }

//   Serial.println("Connected!");
//   wifly.sendCommand("set ip proto 18\r");
//   wifly.sendCommand("set ip localport 80\r");
//   wifly.sendCommand("save\r");
//   wifly.sendCommand("reboot\r");
//   delay(4000);
// }

// void loop() {
//   if (!wifly.available()) return;

//   String req = "";
//   while (wifly.available()) {
//     char c = wifly.read();
//     if (c == '\r') continue;
//     if (c == '\n') break;
//     req += c;
//   }

//   Serial.println(req);

//   if (req.indexOf("GET /cmd?move=") >= 0) {
//     applyCommand(req);
//     wifly.print("HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nOK");
//   } else {
//     wifly.print("HTTP/1.1 404 Not Found\r\n\r\n");
//   }
// }




// #include <Servo.h>

// Servo base, arm, elbow, wrist, gripper;
// int baseAngle = 90, armAngle = 90, elbowAngle = 90, wristAngle = 90, gripperAngle = 90;

// void setup() {
//   Serial.begin(9600);
//   base.attach(5);
//   arm.attach(6);
//   elbow.attach(7);
//   wrist.attach(8);
//   gripper.attach(9);
//   Serial.println("✅ Arduino ready");
// }

// void loop() {
//   if (Serial.available()) {
//     String cmd = Serial.readStringUntil('\n');
//     cmd.trim();
//     if (cmd == "base_left") base.write(baseAngle = constrain(baseAngle - 5, 0, 180));
//     else if (cmd == "base_right") base.write(baseAngle = constrain(baseAngle + 5, 0, 180));
//     else if (cmd == "arm_up") arm.write(armAngle = constrain(armAngle + 5, 0, 120));
//     else if (cmd == "arm_down") arm.write(armAngle = constrain(armAngle - 5, 0, 120));
//     else if (cmd == "elbow_up") elbow.write(elbowAngle = constrain(elbowAngle + 5, 0, 180));
//     else if (cmd == "elbow_down") elbow.write(elbowAngle = constrain(elbowAngle - 5, 0, 180));
//     else if (cmd == "wrist_up") wrist.write(wristAngle = constrain(wristAngle + 5, 0, 180));
//     else if (cmd == "wrist_down") wrist.write(wristAngle = constrain(wristAngle - 5, 0, 180));
//     else if (cmd == "grip_open") gripper.write(gripperAngle = constrain(gripperAngle + 5, 40, 120));
//     else if (cmd == "grip_close") gripper.write(gripperAngle = constrain(gripperAngle - 5, 40, 120));
//     Serial.println("OK: " + cmd);
//   }
// }




// #include <Wire.h>

// void setup() {
//   Serial.begin(9600);
//   Wire.begin();
  
//   Serial.println("📸 OV7670 Camera Test - I2C check");
  
//   Wire.beginTransmission(0x21); // 0x42 >> 1 = 0x21 pre 7-bit adresu
//   byte error = Wire.endTransmission();
  
//   if (error == 0) {
//     Serial.println("✅ Camera detected on I2C address 0x21");
//   } else {
//     Serial.println("❌ Camera not found. Check wiring (SDA/SCL, 3.3V).");
//   }
// }

// void loop() {}
