/*
  VeloSense Gen 0 firmware
  ESP32-WROOM-32, Arduino core for ESP32
  Authors: Karthik M A, Adarsh M
        Dept. of EEE, MSRIT, Bengaluru

  HC-SR04 at the rear-lateral position, three zones:
    SAFE     > 250 cm   green LED on, buzzer off, motor off
    WARNING  101-250 cm red LED blinks (500 ms), buzzer off
    DANGER   <= 100 cm  red LED steady, buzzer on, motor on
  The zone name is sent over Bluetooth serial only when it
  changes, to the MIT App Inventor Android app.

  Pin map
    GPIO5   HC-SR04 TRIG
    GPIO18  HC-SR04 ECHO (1k/2k divider, 5 V -> 3.3 V)
    GPIO25  green LED (220 ohm)
    GPIO26  red LED (220 ohm)
    GPIO27  active buzzer
    GPIO33  vibration motor (NPN + flyback diode)
    5 V     LM7805 output (12 V motorcycle supply)
*/

#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

// ---------- pins ----------
const int PIN_TRIG    = 5;
const int PIN_ECHO    = 18;
const int PIN_LED_GRN = 25;
const int PIN_LED_RED = 26;
const int PIN_BUZZER  = 27;
const int PIN_MOTOR   = 33;

// ---------- zones (cm) and timing ----------
const float WARNING_CM = 250.0;           // 101-250 cm
const float DANGER_CM  = 100.0;           // <= 100 cm
const unsigned long LOOP_MS  = 100;       // ~10 Hz
const unsigned long BLINK_MS = 500;       // WARNING blink
const unsigned long ECHO_TIMEOUT = 25000; // us, ~4.3 m

enum Zone { SAFE, WARNING, DANGER };
const char* ZONE_NAME[] = { "SAFE", "WARNING", "DANGER" };
Zone lastZone = SAFE;
bool firstSend = true;

// Distance in cm, or -1 if no echo before the timeout.
float readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);                  // 10 us trigger
  digitalWrite(PIN_TRIG, LOW);
  unsigned long duration =
      pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT);
  if (duration == 0) return -1;
  return duration * 0.034 / 2.0;          // cm
}

Zone classify(float d) {
  if (d < 0 || d > WARNING_CM) return SAFE; // no echo
  if (d > DANGER_CM) return WARNING;
  return DANGER;
}

void updateOutputs(Zone z) {
  bool blinkOn = (millis() / BLINK_MS) % 2 == 0;
  bool redOn = (z == DANGER) || (z == WARNING && blinkOn);
  digitalWrite(PIN_LED_GRN, z == SAFE ? HIGH : LOW);
  digitalWrite(PIN_LED_RED, redOn ? HIGH : LOW);
  digitalWrite(PIN_BUZZER,  z == DANGER ? HIGH : LOW);
  digitalWrite(PIN_MOTOR,   z == DANGER ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);
  SerialBT.begin("VeloSense");            // BT device name
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LED_GRN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_MOTOR, OUTPUT);
  updateOutputs(SAFE);
}

void loop() {
  float d = readDistanceCm();
  Zone z = classify(d);
  updateOutputs(z);

  // send to the app only when the zone changes
  if (firstSend || z != lastZone) {
    SerialBT.println(ZONE_NAME[z]);
    lastZone = z;
    firstSend = false;
  }

  // CSV log for bench tests: time_ms,distance_cm,zone
  Serial.print(millis()); Serial.print(',');
  Serial.print(d, 1);     Serial.print(',');
  Serial.println(ZONE_NAME[z]);

  delay(LOOP_MS);
}
