#include <WiFi.h>
#include <HTTPClient.h>
#include <Adafruit_Fingerprint.h>
#include <ESP32Servo.h>

#define RX_PIN 22
#define TX_PIN 23
#define SERVO_PIN 13
#define GAS_SENSOR_PIN 34
#define BUZZER_PIN 4
#define LED_PIN 5
#define LED_YELLOW 18

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);
Servo myServo;

String receivedData = "";

// const char* ssid = "Iot";
// const char* password = "12121212";

// Task Handle for FreeRTOS
//TaskHandle_t Task1;

// // Function to send HTTP request
// void sendHttpRequest(String name, String id) {
//   if (WiFi.status() == WL_CONNECTED) {
//     HTTPClient http;
//     String url = "https://script.google.com/macros/s/AKfycbzFUimCk1lVH9AS6CJFJL4BWVEjcfzO5QGbZ3Rn451DieqV7LlhEnewgd8OK44o8d7YZQ/exec?name=" + name + "&id=" + id;
//     http.begin(url);
//     http.GET();
//     http.end();
//   }
// }

// void TaskCheckCommand(void* pvParameters) {
//   while (1) {
//     checkForOpenCommand();
//     vTaskDelay(pdMS_TO_TICKS(10000));  // Increase delay (5 seconds)
//   }
// }


void setup() {
  Serial.begin(115200);
  mySerial.begin(57600, SERIAL_8N1, RX_PIN, TX_PIN);
  myServo.attach(SERVO_PIN);
  myServo.write(10);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(LED_YELLOW, LOW);

  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED) {
  //   delay(1000);
  // }
  if (!finger.verifyPassword()) {
    while (1) { delay(1); }
  }

  // xTaskCreatePinnedToCore(
  //   TaskCheckCommand,    // Task function
  //   "CheckCommandTask",  // Task name
  //   8192,                // Increased Stack size
  //   NULL,                // Parameters
  //   1,                   // Priority
  //   &Task1,              // Task handle
  //   1                    // Core 0
  // );
}

void loop() {

  if (Serial.available()) {
    receivedData = Serial.readString();
    receivedData.trim();
    if (receivedData == "Unknown") {
      buzz(5);
      receivedData = "";
      digitalWrite(LED_YELLOW, LOW);
    } else {
      digitalWrite(LED_YELLOW, HIGH);
      buzz(1);
    }
  }

  getFingerprintID();
  delay(50);  // Non-blocking for fingerprint reading
              // Add other logic here, if needed

  if (finger.fingerID == 1 && receivedData == "Sornop") {
    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    receivedData = "";
    moveServo(10, 100);
   // sendHttpRequest("Arafat", "202502");
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);

    finger.fingerID = 0;
  }

  if (finger.fingerID == 2 && receivedData == "Arafat") {
    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    receivedData = "";
    moveServo(10, 100);
 //   sendHttpRequest("Arafat", "202502");
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);

    finger.fingerID = 0;
  }

  if (finger.fingerID == 3 && receivedData == "Tanvir") {
    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    receivedData = "";
    moveServo(10, 1000);
  //  sendHttpRequest("Tanvir", "202503");
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);

    finger.fingerID = 0;
  }

  if (finger.fingerID == 4 && receivedData == "Tamanna") {
    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    receivedData = "";
    moveServo(10, 100);
   // sendHttpRequest("Tamanna", "202504");
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);

    finger.fingerID = 0;
  }

  if (finger.fingerID == 5 && receivedData == "Shadi") {
    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    receivedData = "";
    moveServo(10, 100);
   // sendHttpRequest("Shadi", "202505");
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);

    finger.fingerID = 0;
  }

  int gasValue = analogRead(GAS_SENSOR_PIN);
  if (gasValue > 2000) {
   // sendHttpRequest("Gas_Detected", "Alert");
    buzz(5);

    digitalWrite(LED_PIN, HIGH);
    buzz(2);
    moveServo(10, 100);
    delay(5000);
    moveServo(100, 10);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(LED_YELLOW, LOW);
  }
}

// void checkForOpenCommand() {
//   // Serial.println("checkForOpenCommand");
//   if (WiFi.status() == WL_CONNECTED) {
//     HTTPClient http;
//     http.begin("https://script.google.com/macros/s/AKfycby7pu-m2xDjEqxPxBwahp0CdOW2u_cV35_OZUMAGA3bZdSKXPl3MtXu1cnXE6-cWDpl/exec?read=E2");
//     http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
//     int httpCode = http.GET();

//     if (httpCode > 0) {
//       String payload = http.getString();
//       payload.trim();
//       // Serial.println("Received: " + payload);

//       if (payload == "Open") {
//         digitalWrite(LED_PIN, HIGH);
//         buzz(2);
//         moveServo(10, 100);
//         delay(5000);
//         moveServo(100, 10);
//         digitalWrite(LED_PIN, LOW);
//         digitalWrite(LED_YELLOW, LOW);
//       }
//     }
//     http.end();
//   }
// }

void moveServo(int startAngle, int endAngle) {
  if (startAngle < endAngle) {
    for (int angle = startAngle; angle <= endAngle; angle++) {
      myServo.write(angle);
      delay(15);
    }
  } else {
    for (int angle = startAngle; angle >= endAngle; angle--) {
      myServo.write(angle);
      delay(15);
    }
  }
}

void buzz(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

uint8_t getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return p;
  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return p;
  p = finger.fingerSearch();
  if (p != FINGERPRINT_OK) return p;
  return finger.fingerID;
}
