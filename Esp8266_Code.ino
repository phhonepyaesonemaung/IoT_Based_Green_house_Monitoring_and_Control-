#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// TODO: Enter your WiFi credentials below
const char* ssid = "YOUR_WIFI_SSID";       // <-- Replace with your WiFi SSID
const char* password = "YOUR_WIFI_PASSWORD"; // <-- Replace with your WiFi password

ESP8266WebServer server(80);

bool pump1State = false; // Variable to store Pump 1 state
bool ledState = false;   // Variable to store the LED state
bool fanState = false;   // Variable to store the fan state
bool servoState = false; // Variable to store the servo state
bool forceStop = false;  // Variable to force stop the automated pump
float temperature = 0.0; // Variable to store the temperature
int soilMoisture = 0;    // Variable to store the soil moisture
int waterLevel = 0;      // Variable to store the water level

void setup() {
  Serial.begin(115200); // Initialize serial communication with Arduino

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

  // Print the IP address to the Serial Monitor
  Serial.print("Web server IP address: ");
  Serial.println(WiFi.localIP());

  // Define server routes
  server.on("/", handleRoot);
  server.on("/pump1_toggle", handlePump1Toggle); // Route to toggle Pump 1
  server.on("/led_toggle", handleLedToggle);     // Route to toggle the LED
  server.on("/fan_toggle", handleFanToggle);     // Route to toggle the fan
  server.on("/servo_toggle", handleServoToggle); // Route to toggle the servo
  server.on("/force_stop", handleForceStop);     // Route to force stop the pump

  // Start the server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient(); // Handle client requests

  // Request data from Arduino
  if (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');
    data.trim(); // Remove any extra whitespace

    if (data.startsWith("TEMP:")) {
      temperature = data.substring(5).toFloat(); // Extract temperature value
      Serial.println("Received temperature: " + String(temperature)); // Debug
    } else if (data.startsWith("SOIL:")) {
      soilMoisture = data.substring(5).toInt(); // Extract soil moisture value
      Serial.println("Received soil moisture: " + String(soilMoisture)); // Debug
    } else if (data.startsWith("WATER:")) {
      waterLevel = data.substring(6).toInt(); // Extract water level value
      Serial.println("Received water level: " + String(waterLevel)); // Debug

      // Automate Pump 1 based on water level (if not force-stopped)
      if (!forceStop) {
        if (waterLevel <= 0) { // If no water is detected
          if (pump1State) { // If Pump 1 is on, turn it off
            pump1State = false;
            Serial.println("PUMP1_OFF"); // Send command to Arduino to turn off Pump 1
            Serial.println("Pump 1 stopped (No water detected)");
          }
        } else if (waterLevel < 300) { // Threshold for low water level
          if (!pump1State) { // If Pump 1 is off, turn it on
            pump1State = true;
            Serial.println("PUMP1_ON"); // Send command to Arduino to turn on Pump 1
            Serial.println("Pump 1 turned ON (Low water level)");
          }
        } else { // If water level is sufficient
          if (pump1State) { // If Pump 1 is on, turn it off
            pump1State = false;
            Serial.println("PUMP1_OFF"); // Send command to Arduino to turn off Pump 1
            Serial.println("Pump 1 turned OFF (Water level OK)");
          }
        }
      }
    }
  }
}

void handleRoot() {
  String html = ""; // Initialize the HTML string

  // Build the HTML content using +=
  html += "<!DOCTYPE html>";
  html += "<html lang=\"en\">";
  html += "<head>";
  html += "    <meta charset=\"UTF-8\">";
  html += "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">";
  html += "    <title>Smart Greenhouse Control Panel</title>";
  html += "    <style>";
  html += "        :root {";
  html += "            --primary: #4CAF50;";
  html += "            --primary-dark: #388E3C;";
  html += "            --primary-light: #A5D6A7;";
  html += "            --secondary: #2196F3;";
  html += "            --danger: #F44336;";
  html += "            --warning: #FFC107;";
  html += "            --dark: #333;";
  html += "            --light: #f9f9f9;";
  html += "            --purple: #9C27B0;";
  html += "        }";
  html += "        * {";
  html += "            margin: 0;";
  html += "            padding: 0;";
  html += "            box-sizing: border-box;";
  html += "            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;";
  html += "        }";
  html += "        body {";
  html += "            background-color: #f0f5f0;";
  html += "            color: var(--dark);";
  html += "        }";
  html += "        .container {";
  html += "            width: 100%;";
  html += "            max-width: 1200px;";
  html += "            margin: 0 auto;";
  html += "            padding: 20px;";
  html += "        }";
  html += "        header {";
  html += "            background: linear-gradient(135deg, var(--primary), var(--primary-dark));";
  html += "            color: white;";
  html += "            padding: 20px 0;";
  html += "            border-radius: 10px 10px 0 0;";
  html += "            margin-bottom: 20px;";
  html += "            box-shadow: 0 4px 6px rgba(0,0,0,0.1);";
  html += "        }";
  html += "        h1 {";
  html += "            text-align: center;";
  html += "            font-size: 2.2rem;";
  html += "        }";
  html += "        .subtitle {";
  html += "            text-align: center;";
  html += "            opacity: 0.8;";
  html += "            margin-top: 5px;";
  html += "        }";
  html += "        .dashboard {";
  html += "            display: grid;";
  html += "            grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));";
  html += "            gap: 20px;";
  html += "        }";
  html += "        .card {";
  html += "            background-color: white;";
  html += "            border-radius: 10px;";
  html += "            padding: 20px;";
  html += "            box-shadow: 0 4px 6px rgba(0,0,0,0.1);";
  html += "            transition: transform 0.3s ease;";
  html += "        }";
  html += "        .card:hover {";
  html += "            transform: translateY(-5px);";
  html += "        }";
  html += "        .card-header {";
  html += "            display: flex;";
  html += "            align-items: center;";
  html += "            margin-bottom: 15px;";
  html += "        }";
  html += "        .card-header i {";
  html += "            font-size: 24px;";
  html += "            margin-right: 10px;";
  html += "            color: var(--primary);";
  html += "        }";
  html += "        .card-title {";
  html += "            font-size: 1.2rem;";
  html += "            font-weight: 600;";
  html += "        }";
  html += "        .switch {";
  html += "            position: relative;";
  html += "            display: inline-block;";
  html += "            width: 60px;";
  html += "            height: 34px;";
  html += "        }";
  html += "        .switch input {";
  html += "            opacity: 0;";
  html += "            width: 0;";
  html += "            height: 0;";
  html += "        }";
  html += "        .slider {";
  html += "            position: absolute;";
  html += "            cursor: pointer;";
  html += "            top: 0;";
  html += "            left: 0;";
  html += "            right: 0;";
  html += "            bottom: 0;";
  html += "            background-color: #ccc;";
  html += "            transition: .4s;";
  html += "            border-radius: 34px;";
  html += "        }";
  html += "        .slider:before {";
  html += "            position: absolute;";
  html += "            content: \"\";";
  html += "            height: 26px;";
  html += "            width: 26px;";
  html += "            left: 4px;";
  html += "            bottom: 4px;";
  html += "            background-color: white;";
  html += "            transition: .4s;";
  html += "            border-radius: 50%;";
  html += "        }";
  html += "        input:checked + .slider {";
  html += "            background-color: var(--primary);";
  html += "        }";
  html += "        input:checked + .slider:before {";
  html += "            transform: translateX(26px);";
  html += "        }";
  html += "        .status-container {";
  html += "            display: flex;";
  html += "            align-items: center;";
  html += "            justify-content: center;";
  html += "            margin: 15px 0;";
  html += "        }";
  html += "        .status-indicator {";
  html += "            width: 15px;";
  html += "            height: 15px;";
  html += "            border-radius: 50%;";
  html += "            margin-right: 10px;";
  html += "        }";
  html += "        .status-on {";
  html += "            background-color: var(--primary);";
  html += "        }";
  html += "        .status-off {";
  html += "            background-color: var(--danger);";
  html += "        }";
  html += "        .status-text {";
  html += "            font-weight: 600;";
  html += "        }";
  html += "        .force-stop-button {";
  html += "            background-color: var(--danger);";
  html += "            color: white;";
  html += "            border: none;";
  html += "            padding: 10px 20px;";
  html += "            border-radius: 5px;";
  html += "            cursor: pointer;";
  html += "            font-size: 1rem;";
  html += "            transition: background-color 0.3s ease;";
  html += "        }";
  html += "        .force-stop-button:hover {";
  html += "            background-color: #d32f2f;";
  html += "        }";
  html += "    </style>";
  html += "    <link rel=\"stylesheet\" href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0-beta3/css/all.min.css\">";
  html += "</head>";
  html += "<body>";
  html += "    <div class=\"container\">";
  html += "        <header>";
  html += "            <h1>Smart Greenhouse Control Panel</h1>";
  html += "            <p class=\"subtitle\">ESP8266 NodeMCU IoT System</p>";
  html += "        </header>";
  html += "        <div class=\"dashboard\">";
  html += "            <!-- Temperature Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-thermometer-half\"></i>";
  html += "                    <h2 class=\"card-title\">Temperature</h2>";
  html += "                </div>";
  html += "                <p>Temperature: " + String(temperature) + " °CocaCola</p>";
  html += "            </div>";
  html += "            <!-- Water Level Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-tint\"></i>";
  html += "                    <h2 class=\"card-title\">Ocean Level</h2>";
  html += "                </div>";
  html += "                <p>Water Level: " + String(waterLevel) + "</p>";
  html += "            </div>";
  html += "            <!-- Soil Moisture Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-seedling\"></i>";
  html += "                    <h2 class=\"card-title\">Soil Moisture</h2>";
  html += "                </div>";
  html += "                <p>Soil Moisture: " + String(soilMoisture) + "</p>";
  html += "            </div>";
  html += "            <!-- Pump 1 Control Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-pump-soap\"></i>";
  html += "                    <h2 class=\"card-title\">Pump 1 (Auto)</h2>";
  html += "                </div>";
  html += "                <div class=\"status-container\">";
  html += "                    <div class=\"status-indicator " + String(pump1State ? "status-on" : "status-off") + "\"></div>";
  html += "                    <span class=\"status-text\">Pump 1: " + String(pump1State ? "ON" : "OFF") + "</span>";
  html += "                </div>";
  html += "                <div class=\"controls\">";
  html += "                    <button class=\"force-stop-button\" onclick=\"window.location.href='/force_stop'\">Force Stop Pump</button>";
  html += "                </div>";
  html += "            </div>";
  html += "            <!-- Fan Control Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-fan\"></i>";
  html += "                    <h2 class=\"card-title\">Fan Control</h2>";
  html += "                </div>";
  html += "                <div class=\"status-container\">";
  html += "                    <div class=\"status-indicator " + String(fanState ? "status-on" : "status-off") + "\"></div>";
  html += "                    <span class=\"status-text\">Fan: " + String(fanState ? "ON" : "OFF") + "</span>";
  html += "                </div>";
  html += "                <div class=\"controls\">";
  html += "                    <label class=\"switch\">";
  html += "                        <input type=\"checkbox\" " + String(fanState ? "checked" : "") + " onchange=\"window.location.href='/fan_toggle'\">";
  html += "                        <span class=\"slider\"></span>";
  html += "                    </label>";
  html += "                </div>";
  html += "            </div>";
  html += "            <!-- LED Control Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-lightbulb\"></i>";
  html += "                    <h2 class=\"card-title\">LED Control</h2>";
  html += "                </div>";
  html += "                <div class=\"status-container\">";
  html += "                    <div class=\"status-indicator " + String(ledState ? "status-on" : "status-off") + "\"></div>";
  html += "                    <span class=\"status-text\">LED: " + String(ledState ? "ON" : "OFF") + "</span>";
  html += "                </div>";
  html += "                <div class=\"controls\">";
  html += "                    <label class=\"switch\">";
  html += "                        <input type=\"checkbox\" " + String(ledState ? "checked" : "") + " onchange=\"window.location.href='/led_toggle'\">";
  html += "                        <span class=\"slider\"></span>";
  html += "                    </label>";
  html += "                </div>";
  html += "            </div>";
  html += "            <!-- Servo Control Card -->";
  html += "            <div class=\"card\">";
  html += "                <div class=\"card-header\">";
  html += "                    <i class=\"fas fa-cog\"></i>";
  html += "                    <h2 class=\"card-title\">Servo Control</h2>";
  html += "                </div>";
  html += "                <div class=\"status-container\">";
  html += "                    <div class=\"status-indicator " + String(servoState ? "status-on" : "status-off") + "\"></div>";
  html += "                    <span class=\"status-text\">Servo: " + String(servoState ? "OPEN" : "CLOSED") + "</span>";
  html += "                </div>";
  html += "                <div class=\"controls\">";
  html += "                    <label class=\"switch\">";
  html += "                        <input type=\"checkbox\" " + String(servoState ? "checked" : "") + " onchange=\"window.location.href='/servo_toggle'\">";
  html += "                        <span class=\"slider\"></span>";
  html += "                    </label>";
  html += "                </div>";
  html += "            </div>";
  html += "        </div>";
  html += "    </div>";
  html += "</body>";
  html += "</html>";

  // Send the complete HTML content
  server.send(200, "text/html", html);
}

void handlePump1Toggle() {
  pump1State = !pump1State; // Toggle Pump 1 state
  if (pump1State) {
    Serial.println("PUMP1_ON"); // Send "PUMP1_ON" to Arduino
  } else {
    Serial.println("PUMP1_OFF"); // Send "PUMP1_OFF" to Arduino
  }
  server.sendHeader("Location", "/");
  server.send(303); // Redirect back to the root page
}

void handleLedToggle() {
  ledState = !ledState; // Toggle the LED state
  if (ledState) {
    Serial.println("LED_ON"); // Send "LED_ON" to Arduino
  } else {
    Serial.println("LED_OFF"); // Send "LED_OFF" to Arduino
  }
  server.sendHeader("Location", "/");
  server.send(303); // Redirect back to the root page
}

void handleFanToggle() {
  fanState = !fanState; // Toggle the fan state
  if (fanState) {
    Serial.println("FAN_ON"); // Send "FAN_ON" to Arduino
  } else {
    Serial.println("FAN_OFF"); // Send "FAN_OFF" to Arduino
  }
  server.sendHeader("Location", "/");
  server.send(303); // Redirect back to the root page
}

void handleServoToggle() {
  servoState = !servoState; // Toggle the servo state
  if (servoState) {
    Serial.println("SERVO_OPEN"); // Send "SERVO_OPEN" to Arduino
  } else {
    Serial.println("SERVO_CLOSE"); // Send "SERVO_CLOSE" to Arduino
  }
  server.sendHeader("Location", "/");
  server.send(303); // Redirect back to the root page
}

void handleForceStop() {
  forceStop = true; // Enable force stop
  pump1State = false; // Turn off Pump 1
  Serial.println("PUMP1_OFF"); // Send "PUMP1_OFF" to Arduino
  Serial.println("Pump 1 force stopped");
  server.sendHeader("Location", "/");
  server.send(303); // Redirect back to the root page
}