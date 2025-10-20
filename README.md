🌐 Smart Medication Dispenser — ESP8266 Code
📋 Overview

This code runs on the ESP8266 microcontroller and handles the IoT and scheduling functionality of the Smart Medication Dispenser.

⚙️ Responsibilities

Host a web-based interface for users to input medication time and dosage.

Maintain accurate real-time tracking via NTP server synchronization.

Send "buzz" commands to the Arduino Uno when scheduled times are reached.

Manage Wi-Fi connectivity and serve a lightweight HTML page.

💻 Software Details

Language: C/C++

IDE: Arduino IDE

Libraries Used:

ESP8266WiFi.h

ESP8266WebServer.h

NTPClient.h

WiFiUdp.h

🌍 Network Setup

Connect ESP8266 to your Wi-Fi network by entering credentials in the code.

Access the web interface via the ESP8266’s IP address in a browser.

Set the medication schedule (time and dosage).

The ESP8266 compares the current NTP time to the scheduled time every second.

🔄 Communication Protocol

When time matches the schedule, sends a “buzz” command over the serial connection to the Arduino Uno.

Arduino handles local actions (alerts, dispensing, sensor checks).

🧪 Testing

Simulated using Wokwi for early-stage validation.

Deployed and tested with live hardware to verify connectivity and synchronization.
