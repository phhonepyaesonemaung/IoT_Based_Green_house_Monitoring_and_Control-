#include <DHT.h>
#include <Servo.h>

const int pumpPin = 13;        // Pin connected to the pump
const int pump2Pin = 12;       // Pin connected to Pump 2
const int ledPin = 11;         // Pin connected to the LED
const int fanPin = 10;         // Pin connected to the fan
const int dhtPin = 2;          // Pin connected to the DHT sensor
const int soilPin = A0;        // Pin connected to the soil moisture sensor
const int waterLevelPin = A1;  // Pin connected to the water level sensor
const int servoPin = 9;        // Pin connected to the servo

#define DHT_TYPE DHT11      // Use DHT11 or DHT22 depending on your sensor
DHT dht(dhtPin, DHT_TYPE);  // Initialize DHT sensor
Servo myServo;              // Create a Servo object

void setup() {
  Serial.begin(115200);         // Initialize serial communication with ESP8266
  pinMode(pumpPin, OUTPUT);     // Set pump pin as output
  pinMode(pump2Pin, OUTPUT);    // Set Pump 2 pin as output
  pinMode(ledPin, OUTPUT);      // Set LED pin as output
  pinMode(fanPin, OUTPUT);      // Set fan pin as output
  digitalWrite(pumpPin, LOW);   // Ensure the pump is off initially
  digitalWrite(pump2Pin, LOW);  // Ensure Pump 2 is off initially
  digitalWrite(ledPin, LOW);    // Ensure the LED is off initially
  digitalWrite(fanPin, LOW);    // Ensure the fan is off initially

  myServo.attach(servoPin);  // Attach the servo to the defined pin
  myServo.write(90);         // Set the servo to the closed position (90°)

  dht.begin();  // Initialize the DHT sensor
}

void loop() {
  // Handle serial commands from ESP8266
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();  // Remove any extra whitespace
    Serial.println("Received command: " + command);

    if (command == "PUMP_ON") {
      digitalWrite(pumpPin, LOW);  // Turn the pump on
    } else if (command == "PUMP_OFF") {
      digitalWrite(pumpPin, HIGH);  // Turn the pump off
    } else if (command == "PUMP2_ON") {
      digitalWrite(pump2Pin, HIGH);  // Turn Pump 2 on
    } else if (command == "PUMP2_OFF") {
      digitalWrite(pump2Pin, LOW);  // Turn Pump 2 off
    } else if (command == "LED_ON") {
      digitalWrite(ledPin, HIGH);  // Turn the LED on
    } else if (command == "LED_OFF") {
      digitalWrite(ledPin, LOW);  // Turn the LED off
    } else if (command == "FAN_ON") {
      digitalWrite(fanPin, HIGH);  // Turn the fan on
    } else if (command == "FAN_OFF") {
      digitalWrite(fanPin, LOW);  // Turn the fan off
    } else if (command == "SERVO_OPEN") {
      myServo.write(180);  // Open the window (rotate servo to 180°)
    } else if (command == "SERVO_CLOSE") {
      myServo.write(90);  // Close the window (rotate servo to 90°)
    }
  }

  // Read temperature from DHT sensor
  float temperature = dht.readTemperature();        // Read temperature in Celsius
  if (!isnan(temperature)) {                        // Check if the reading is valid
    Serial.println("TEMP:" + String(temperature));  // Send temperature to ESP8266
  } else {
    Serial.println("TEMP:ERROR");  // Send error if reading fails
  }

  // Read soil moisture from the sensor
  int soilMoisture = analogRead(soilPin);          // Read value from soil sensor
  Serial.println("SOIL:" + String(soilMoisture));  // Send soil moisture to ESP8266

  // Read water level from the sensor
  int waterLevel = analogRead(waterLevelPin);     // Read value from water level sensor
  Serial.println("WATER:" + String(waterLevel));  // Send water level to ESP8266

  delay(1000);  // Wait 2 seconds before next reading
}