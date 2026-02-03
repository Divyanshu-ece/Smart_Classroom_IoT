# Smart Classroom IoT

## Project Overview
 Smart Classroom IoT is an intelligent automation system that controls classroom lights and fans based on student presence. It tracks entry and exit using IR sensors and provides both automatic and manual control  modes via a mobile app.
 
 This system helps save power, reduces manual effort, and introduces IoT monitoring features for modern classrooms

---

## Key Features
  Automatic On/Off of lights and fans  
  Manual override control  
  Real-time student count tracking  
  Mobile monitoring using Blynk app  
  Easily portable to other environments
  
---


## Hardware Used
Components                Quantity 
ESP8266(NodeMCU)             1
IR Sensor                    2
2-Channel Relay              1
Power Supply                 1
Jumper Wires               as per required 

---


## Project Structure
 
 Smart_Classroom_IoT/
│
├── Code/
│ └── Smart_Classroom_IoT.ino
│
├── Circuit/
│ └──Smart_Classroom_IoT Circuit Diagram.jpeg
│
├── Demo/
│ └── Smart_Classroom_IoT Working Model.mp4
│
└── README.md


---

## How It Works

## Logic Flow
1. IR sensors detect student entry and exit.
2. When student count > 0 → lights & fans turn ON automatically.
3. If count = 0 → lights & fans turn OFF after timeout.
4. Manual override available through app.

---


## Blynk Integration
✔ Displays current student count  
✔ Shows in/out logs  
✔ Manual + Auto toggle control  

---

## My Contribution
- Designed the automatic presence detection logic  
- Modified original code to fit hardware setup  
- Configured pin mappings for sensors and relay  
- Integrated Blynk dashboard for mobile control  
- Tested and debugged false triggers

---

## Challenges Faced & Solutions
✔ False triggering from IR sensors → fixed with debounce logic  
✔ WiFi reconnect issues → added reconnection function  
✔ Manual override sync → improved app logic

---

## Future Work
✔ Add 3 tier count system to tackle the conditon when less student are present 
     when count is greater than 0 but less than 10 only row 1 light and fan turns on
     when count is greater than 10 but less than 30 both row 1 and row 2 light and fan turns on
     when count is greater than 30 all the light and fan are turned on 
✔ Using IR Break Beam sensor instead of IR sensor for more precise count 

---

## Demo Video
Check the `Smart_Classroom_IoT Working Model.mp4` for full working demonstration!

