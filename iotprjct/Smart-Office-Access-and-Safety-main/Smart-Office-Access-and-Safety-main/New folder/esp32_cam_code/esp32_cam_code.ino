#include <WiFi.h>
#include <esp32cam.h>

const char* WIFI_SSID = "Iot";
const char* WIFI_PASS = "12121212";

WiFiServer server(80);

using namespace esp32cam;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // ---- Camera Config ----
  Config cfg;
  cfg.setPins(pins::AiThinker);   // ESP32-CAM AiThinker board
  cfg.setResolution(Resolution::find(640, 480)); // VGA
  cfg.setBufferCount(1);          // use only 1 buffer (saves RAM, avoids reset)
  cfg.setJpeg(80);

  bool ok = Camera.begin(cfg);
  Serial.println(ok ? "Camera init success" : "Camera init failed");

  // ---- Connect to Router ----
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  // --- Read HTTP request line safely ---
  String req = client.readStringUntil('\n');
  Serial.println(req);

  // --- Capture snapshot ---
  auto frame = esp32cam::capture();
  if (frame) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: image/jpeg");
    client.printf("Content-Length: %d\r\n\r\n", frame->size());
    frame->writeTo(client);
  } else {
    client.println("HTTP/1.1 500 Internal Server Error");
    client.println("Content-Type: text/plain\r\n");
    client.println("Capture failed");
  }

  client.stop();
}
