
# IoT Based Greenhouse Monitoring and Control

## Team Appreciation
This project was made possible by the dedication and hard work of every team member. Your collaboration, creativity, and commitment made this an amazing experience. Thank you all for your outstanding contributions!

This project provides an IoT-based solution for monitoring and controlling a greenhouse environment using ESP8266 and Arduino. It enables real-time data collection and remote management of temperature, humidity, and other environmental parameters to optimize plant growth.

## Features
- Real-time monitoring of temperature, humidity, and soil moisture
- Remote control of greenhouse devices (fans, pumps, lights, etc.)
- Data logging and visualization
- Wi-Fi connectivity using ESP8266
- Automated alerts and actions based on sensor data

## Hardware Requirements
- ESP8266 Wi-Fi Module
- Arduino Board
- DHT11/DHT22 Temperature and Humidity Sensor
- Soil Moisture Sensor
- Relay Module
- Power Supply
- Additional components (wires, breadboard, etc.)

## Software Requirements
- Arduino IDE
- Required Arduino libraries (ESP8266WiFi, DHT, etc.)


## Getting Started
1. **Clone the repository:**
   ```
   git clone https://github.com/phhonepyaesonemaung/IoT_Based_Green_house_Monitoring_and_Control-.git
   ```
2. **Open the code:**
   - Use `Arduino_code.ino` for Arduino board setup.
   - Use `Esp8266_Code.ino` for ESP8266 module setup.
3. **Set your WiFi credentials:**
   - In `Esp8266_Code.ino`, find the following lines near the top:
     ```cpp
     // TODO: Enter your WiFi credentials below
     const char* ssid = "YOUR_WIFI_SSID";       // <-- Replace with your WiFi SSID
     const char* password = "YOUR_WIFI_PASSWORD"; // <-- Replace with your WiFi password
     ```
   - Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your actual WiFi network name and password.
4. **Install required libraries:**
   - ESP8266WiFi
   - DHT sensor library
5. **Connect the hardware** as per the circuit diagram (not included, refer to code comments).
   - **Important:** When connecting the ESP8266 and Arduino, make sure to connect their grounds together (common ground). This is essential for reliable communication and proper operation.
6. **Upload the code** to your Arduino and ESP8266 modules using Arduino IDE.
7. **Monitor and control** your greenhouse via the configured Wi-Fi network.

## Project Structure
- `Arduino_code.ino` - Main code for Arduino board
- `Esp8266_Code.ino` - Main code for ESP8266 Wi-Fi module

## License
This project is licensed under the MIT License. See the `LICENSE` file for details.

## Author
- [phhonepyaesonemaung](https://github.com/phhonepyaesonemaung)
- phonepyaesone433@gmail.com

## Acknowledgements
- Arduino Community
- ESP8266 Community
- Open-source contributors


