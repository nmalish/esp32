// Simple ESP32 LED Control - No WiFi interference
// Define the built-in LED pin
#define LED_BUILTIN 2  // GPIO2 is the built-in LED on most ESP32 boards

// Variables for LED control
bool blinkMode = false;
unsigned long previousMillis = 0;
const long interval = 500; // Blink interval in milliseconds
bool ledState = false;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(1000); // Give serial time to initialize
  Serial.println("\nESP32 LED Control - Simple Version");
  
  // Initialize the LED pin as an output
  pinMode(LED_BUILTIN, OUTPUT);
  
  // Initial test
  Serial.println("Initial LED test...");
  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("LED should be ON now");
  delay(2000);
  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("LED should be OFF now");
  delay(1000);
  
  Serial.println("Setup complete. LED should be OFF.");
  Serial.println("Available commands: on, off, blink, stop, test, status");
}

void loop() {
  // Handle serial commands
  if (Serial.available()) {
    String command = Serial.readString();
    command.trim();
    command.toLowerCase();
    
    Serial.println("Received command: " + command);
    
    if (command == "on") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("Command executed: LED turned ON");
      Serial.println("LED pin state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
    }
    else if (command == "off") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("Command executed: LED turned OFF");
      Serial.println("LED pin state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
    }
    else if (command == "blink") {
      blinkMode = true;
      Serial.println("Command executed: LED blinking started");
    }
    else if (command == "stop") {
      blinkMode = false;
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("Command executed: LED blinking stopped");
      Serial.println("LED pin state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
    }
    else if (command == "test") {
      blinkMode = false;
      Serial.println("Running LED test...");
      
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("Step 1: LED set to LOW");
      delay(1000);
      
      digitalWrite(LED_BUILTIN, HIGH);
      Serial.println("Step 2: LED set to HIGH - should be ON");
      delay(2000);
      
      digitalWrite(LED_BUILTIN, LOW);
      Serial.println("Step 3: LED set to LOW - should be OFF");
      delay(1000);
      
      Serial.println("Test complete. Final LED pin state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
    }
    else if (command == "status") {
      Serial.println("=== LED Status ===");
      Serial.println("LED pin (GPIO2) state: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
      Serial.println("Blink mode: " + String(blinkMode ? "ON" : "OFF"));
      Serial.println("Current millis: " + String(millis()));
      
      // Test pin mode
      pinMode(LED_BUILTIN, INPUT);
      Serial.println("Pin as INPUT reads: " + String(digitalRead(LED_BUILTIN) ? "HIGH" : "LOW"));
      pinMode(LED_BUILTIN, OUTPUT);
      Serial.println("Pin set back to OUTPUT");
    }
    else if (command == "help") {
      Serial.println("Available commands:");
      Serial.println("  on    - Turn LED on");
      Serial.println("  off   - Turn LED off");
      Serial.println("  blink - Start blinking");
      Serial.println("  stop  - Stop blinking");
      Serial.println("  test  - Run LED test");
      Serial.println("  status - Show detailed status");
      Serial.println("  help  - Show this help");
    }
    else {
      Serial.println("Unknown command: " + command);
      Serial.println("Type 'help' for available commands");
    }
  }
  
  // Handle blinking mode
  if (blinkMode) {
    unsigned long currentMillis = millis();
    
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
      
      // Debug output for blinking
      if (ledState) {
        Serial.println("Blink: LED ON");
      } else {
        Serial.println("Blink: LED OFF");
      }
    }
  }
}
