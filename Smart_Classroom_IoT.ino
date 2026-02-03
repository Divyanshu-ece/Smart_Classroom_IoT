/*********** BLYNK CONFIG ***********/
#define BLYNK_TEMPLATE_ID "TMPL3LzqNm3nw"
#define BLYNK_TEMPLATE_NAME "Smart Classroom"
#define BLYNK_AUTH_TOKEN "bI5YBLFEEuo3Pus9ODPObg6vZBRHJWQU"

/*********** LIBRARIES ***********/
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

/*********** WIFI ***********/
char ssid[] = "WIFI_SSID";
char pass[] = "WIFI PASWORD";

/*********** PIN DEFINITIONS ***********/
#define IR_ENTRY D5   // GPIO14
#define IR_EXIT  D6   // GPIO12
#define RELAY    D1   // GPIO5 (Light + Fan)

/*********** VARIABLES ***********/
int currentCount = 0;
int entryCount = 0;
int exitCount  = 0;

bool entryTriggered = false;
bool exitTriggered  = false;

// Manual control flags
bool manualMode = false;   // V5
bool manualPower = false;  // V6

BlynkTimer timer;

/*********** BLYNK INPUTS ***********/
BLYNK_WRITE(V5) {   // Manual Mode
  manualMode = param.asInt();
}

BLYNK_WRITE(V6) {   // Manual Power
  manualPower = param.asInt();
}

/*********** SEND DATA TO BLYNK ***********/
void sendToBlynk() {
  Blynk.virtualWrite(V0, entryCount);
  Blynk.virtualWrite(V1, exitCount);
  Blynk.virtualWrite(V2, currentCount);
  Blynk.virtualWrite(V3, digitalRead(RELAY) == LOW);
  Blynk.virtualWrite(V4, digitalRead(RELAY) == LOW);
}

/*********** RELAY CONTROL ***********/
void controlRelay() {
  if (manualMode) {
    // MANUAL MODE
    digitalWrite(RELAY, manualPower ? LOW : HIGH);
  } else {
    // AUTO MODE
    digitalWrite(RELAY, currentCount > 0 ? LOW : HIGH);
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);
  pinMode(RELAY, OUTPUT);

  digitalWrite(RELAY, HIGH); // Relay OFF initially

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, sendToBlynk);
}

void loop() {
  Blynk.run();
  timer.run();

  int entryState = digitalRead(IR_ENTRY);
  int exitState  = digitalRead(IR_EXIT);

  // -------- ENTRY --------
  if (entryState == LOW && !entryTriggered) {
    entryCount++;
    currentCount++;
    entryTriggered = true;
    delay(300);
  }
  if (entryState == HIGH) entryTriggered = false;

  // -------- EXIT --------
  if (exitState == LOW && !exitTriggered) {
    if (currentCount > 0) {
      exitCount++;
      currentCount--;
    }
    exitTriggered = true;
    delay(300);
  }
  if (exitState == HIGH) exitTriggered = false;

  // -------- APPLY CONTROL --------
  controlRelay();
}