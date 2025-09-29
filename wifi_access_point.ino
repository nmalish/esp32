#include <WiFi.h>
#include <WebServer.h>

// Define the built-in LED pin
#define LED_BUILTIN 2  // GPIO2 is the built-in LED
#define BUTTON_PIN 16  // GPIO16 for button simulation (open-drain)

// WiFi Access Point credentials
const char* ap_ssid = "ESP1";
const char* ap_password = "12345678";  // Minimum 8 characters

// Create web server on port 80
WebServer server(80);

// Variables for LED control
bool blinkMode = false;
unsigned long previousMillis = 0;
const long interval = 500; // Blink interval in milliseconds
bool ledState = false;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000);
  Serial.println("\nESP32 LED Control with WiFi AP - GPIO2 Fixed");
  
  // IMPORTANT: Initialize LED pin BEFORE WiFi setup
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);  // Start with LED OFF
  Serial.println("LED initialized on GPIO2");
  
  // Test LED works before WiFi
  Serial.println("Testing LED before WiFi setup...");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
  Serial.println("LED test complete");
  
  // Setup WiFi Access Point with specific configuration
  setupAccessPoint();
  
  // Re-initialize LED pin after WiFi (this is the key fix)
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED re-initialized after WiFi setup");
  
  // Test LED works after WiFi
  Serial.println("Testing LED after WiFi setup...");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(500);
  digitalWrite(LED_BUILTIN, LOW);
  delay(500);
  Serial.println("LED test after WiFi complete");

  // Initialize Button pin (GPIO16) with OUTPUT_OPEN_DRAIN
  pinMode(BUTTON_PIN, OUTPUT_OPEN_DRAIN);
  digitalWrite(BUTTON_PIN, HIGH);  // Start released (Hi-Z)
  Serial.println("Button pin (GPIO16) initialized as OUTPUT_OPEN_DRAIN");

  // Setup web server routes
  setupWebServer();
  
  // Start the server
  server.begin();
  Serial.println("Web server started");
  Serial.println("Connect to WiFi: " + String(ap_ssid));
  Serial.println("Password: " + String(ap_password));
  Serial.println("Then open: http://192.168.4.1");
  Serial.println("\nSerial Commands: on, off, blink, stop, press, release, status");
}

void setupAccessPoint() {
  // Specific WiFi configuration to avoid GPIO2 conflicts
  WiFi.mode(WIFI_MODE_NULL);  // Disable WiFi first
  delay(100);
  
  // Configure Access Point with specific settings
  WiFi.mode(WIFI_AP);
  delay(100);
  
  // Set specific AP configuration
  WiFi.softAPConfig(
    IPAddress(192, 168, 4, 1),   // IP
    IPAddress(192, 168, 4, 1),   // Gateway
    IPAddress(255, 255, 255, 0)  // Subnet
  );
  
  bool apStarted = WiFi.softAP(ap_ssid, ap_password, 1, 0, 4);  // Channel 1, hidden=0, max_connections=4
  
  if (apStarted) {
    IPAddress IP = WiFi.softAPIP();
    Serial.print("Access Point started successfully. IP: ");
    Serial.println(IP);
  } else {
    Serial.println("Failed to start Access Point");
  }
}

void setupWebServer() {
  // Root page with LED control interface
  server.on("/", handleRoot);
  
  // LED control endpoints
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.on("/led/blink", handleLedBlink);
  server.on("/led/stop", handleLedStop);

  // Button control endpoints (GPIO16)
  server.on("/button/press", handleButtonPress);
  server.on("/button/release", handleButtonRelease);

  // API endpoint for LED status
  server.on("/status", handleStatus);
  
  // Handle 404 errors
  server.onNotFound(handleNotFound);
}

void handleRoot() {
  String html = "<!DOCTYPE html>";
  html += "<html>";
  html += "<head>";
  html += "<title>ESP32 LED Control</title>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>";
  html += "body { font-family: Arial; text-align: center; margin: 50px; }";
  html += ".button { background-color: #4CAF50; border: none; color: white; padding: 15px 32px; text-decoration: none; font-size: 16px; margin: 10px; cursor: pointer; border-radius: 4px; }";
  html += ".button:hover { background-color: #45a049; }";
  html += ".red { background-color: #f44336; }";
  html += ".red:hover { background-color: #da190b; }";
  html += ".blue { background-color: #008CBA; }";
  html += ".blue:hover { background-color: #007B9A; }";
  html += ".status { margin: 20px; padding: 10px; background-color: #f0f0f0; border-radius: 4px; }";
  html += "</style>";
  html += "</head>";
  html += "<body>";
  html += "<h1>ESP32 LED Control Panel</h1>";
  html += "<div class='status'>";
  html += "<h3>LED Status: <span id='status'>Loading...</span></h3>";
  html += "</div>";
  html += "<div>";
  html += "<button class='button' onclick='controlLed(\"on\")'>Turn LED ON</button>";
  html += "<button class='button red' onclick='controlLed(\"off\")'>Turn LED OFF</button>";
  html += "</div>";
  html += "<div>";
  html += "<button class='button blue' onclick='controlLed(\"blink\")'>Start Blinking</button>";
  html += "<button class='button red' onclick='controlLed(\"stop\")'>Stop Blinking</button>";
  html += "</div>";
  html += "<div style='margin-top: 30px;'>";
  html += "<h2>GPIO16 Button Control</h2>";
  html += "<button class='button' onclick='controlButton(\"press\")'>Press Button</button>";
  html += "<button class='button red' onclick='controlButton(\"release\")'>Release Button</button>";
  html += "</div>";
  html += "<script>";
  html += "function controlLed(action) {";
  html += "fetch('/led/' + action)";
  html += ".then(response => response.text())";
  html += ".then(data => { console.log(data); updateStatus(); });";
  html += "}";
  html += "function controlButton(action) {";
  html += "fetch('/button/' + action)";
  html += ".then(response => response.text())";
  html += ".then(data => { console.log(data); });";
  html += "}";
  html += "function updateStatus() {";
  html += "fetch('/status')";
  html += ".then(response => response.json())";
  html += ".then(data => { document.getElementById('status').textContent = data.status; });";
  html += "}";
  html += "setInterval(updateStatus, 2000);";
  html += "updateStatus();";
  html += "</script>";
  html += "</body>";
  html += "</html>";
  
  server.send(200, "text/html", html);
}

void handleLedOn() {
  blinkMode = false;
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("LED turned ON via web");
  server.send(200, "text/plain", "LED turned ON");
}

void handleLedOff() {
  blinkMode = false;
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED turned OFF via web");
  server.send(200, "text/plain", "LED turned OFF");
}

void handleLedBlink() {
  blinkMode = true;
  Serial.println("LED blinking started via web");
  server.send(200, "text/plain", "LED blinking started");
}

void handleLedStop() {
  blinkMode = false;
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED blinking stopped via web");
  server.send(200, "text/plain", "LED blinking stopped");
}

void handleStatus() {
  String status;
  if (blinkMode) {
    status = "Blinking";
  } else if (digitalRead(LED_BUILTIN)) {
    status = "ON";
  } else {
    status = "OFF";
  }

  String json = "{\"status\":\"" + status + "\"}";
  server.send(200, "application/json", json);
}

void handleButtonPress() {
  digitalWrite(BUTTON_PIN, LOW);  // Sink to GND
  Serial.println("Button pressed (GPIO16 -> LOW)");
  server.send(200, "text/plain", "Button pressed");
}

void handleButtonRelease() {
  digitalWrite(BUTTON_PIN, HIGH);  // Hi-Z
  Serial.println("Button released (GPIO16 -> HIGH)");
  server.send(200, "text/plain", "Button released");
}

void handleNotFound() {
  server.send(404, "text/plain", "Page not found");
}

void loop() {
  // Handle web server requests
  server.handleClient();
  
  // Handle serial commands
  if (Serial.available()) {
    String command = Serial.readString();
    command.trim();
    command.toLowerCase();
    
    if (command == "on") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("LED turned ON");
    }
    else if (command == "off") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("LED turned OFF");
    }
    else if (command == "blink") {
      blinkMode = true;
      Serial.println("LED blinking started");
    }
    else if (command == "stop") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("LED blinking stopped");
    }
    else if (command == "press") {
      digitalWrite(BUTTON_PIN, LOW);
      Serial.println("Button pressed (GPIO16 -> LOW)");
    }
    else if (command == "release") {
      digitalWrite(BUTTON_PIN, HIGH);
      Serial.println("Button released (GPIO16 -> HIGH)");
    }
    else if (command == "status") {
      Serial.println("Connected clients: " + String(WiFi.softAPgetStationNum()));
      Serial.println("AP IP: " + WiFi.softAPIP().toString());
      Serial.println("LED pin (GPIO2) state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
      Serial.println("Button pin (GPIO16) state: " + String(digitalRead(BUTTON_PIN) ? "HIGH (Released)" : "LOW (Pressed)"));
      Serial.println("Blink mode: " + String(blinkMode ? "ON" : "OFF"));
    }
    else {
      Serial.println("Commands: on, off, blink, stop, press, release, status");
    }
  }
  
  // Handle blinking mode
  if (blinkMode) {
    unsigned long currentMillis = millis();
    
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
  }
}

