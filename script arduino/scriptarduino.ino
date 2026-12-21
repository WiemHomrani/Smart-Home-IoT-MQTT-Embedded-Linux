#include <ESP32Servo.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Keypad.h>

#define BUZZER_PIN 26

// ===== ULTRASONIC SENSOR =====
#define TRIG_PIN 5
#define ECHO_PIN 34

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {13, 14, 16, 17};
byte colPins[COLS] = {18, 19, 21, 22};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String enteredCode = "";
const String correctCode = "1234";

int wrongAttempts = 0;
bool alarmAlertSent = false;

// ===== WIFI CONFIGURATION =====
const char* ssid = "Fixbox-78DA95";
const char* password = "MzVjMWI1";

// ===== MQTT BROKER =====
const char* mqtt_server = "192.168.0.8 ";
const int mqtt_port = 1883;
// servo pinout 
#define SERVO_PIN 4

Servo garageServo;
// ===== RGB LED PINS =====
#define RED_PIN   33
#define GREEN_PIN 32
#define BLUE_PIN  23

WiFiClient espClient;
PubSubClient client(espClient);

// ===== RGB CONTROL =====
void setColor(bool red, bool green, bool blue) {
  digitalWrite(RED_PIN, red ? HIGH : LOW);
  digitalWrite(GREEN_PIN, green ? HIGH : LOW);
  digitalWrite(BLUE_PIN, blue ? HIGH : LOW);
}

void callback(char* topic, byte* payload, unsigned int length) {

  String message = "";

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  message.trim();
  message.toUpperCase();

  String receivedTopic = String(topic);

  Serial.print("Topic: ");
  Serial.println(receivedTopic);

  Serial.print("Command: ");
  Serial.println(message);

  // ===== RGB CONTROL =====

  if (receivedTopic == "home/rgb/set") {

    if (message == "RED") {
      setColor(HIGH, LOW, LOW);
    }
    else if (message == "GREEN") {
      setColor(LOW, HIGH, LOW);
    }
    else if (message == "BLUE") {
      setColor(LOW, LOW, HIGH);
    }
    else if (message == "YELLOW") {
      setColor(HIGH, HIGH, LOW);
    }
    else if (message == "PURPLE") {
      setColor(HIGH, LOW, HIGH);
    }
    else if (message == "CYAN") {
      setColor(LOW, HIGH, HIGH);
    }
    else if (message == "WHITE") {
      setColor(HIGH, HIGH, HIGH);
    }
    else if (message == "OFF") {
      setColor(LOW, LOW, LOW);
    }

  }

// ===== GARAGE SERVO CONTROL =====

else if (receivedTopic == "home/garage/door/set") {

  if (message == "OPEN") {
    garageServo.write(180);
    Serial.println("Garage OPEN - 180 degrees");
  }

  else if (message == "CLOSE") {
    garageServo.write(0);
    Serial.println("Garage CLOSED - 0 degrees");
  }
}
// ===== BUZZER CONTROL =====

else if (receivedTopic == "home/alarm/set") {

  if (message == "ON") {
    tone(BUZZER_PIN, 2000);
    Serial.println("ALARM ON");
  }

  else if (message == "OFF") {
    noTone(BUZZER_PIN);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("ALARM OFF");
  }
}
// ===== GARAGE DISTANCE REQUEST =====

else if (receivedTopic == "home/garage/distance/request") {

  float distance = measureDistance();

  if (distance < 0) {

    client.publish("home/garage/distance/status", "NO_ECHO");
    Serial.println("No object detected");

  } else {

    String distanceMessage = String(distance, 1);

    client.publish(
      "home/garage/distance/status",
      distanceMessage.c_str()
    );

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
}
}
// ===== WIFI CONNECTION =====
void setupWiFi() {
  delay(10);

  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());
}

// ===== MQTT RECONNECTION =====
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT broker...");

    String clientId = "ESP32-RGB-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println(" connected!");

      if (client.subscribe("home/rgb/set")) {
  Serial.println("Subscribed to RGB");
}

if (client.subscribe("home/garage/door/set")) {
  Serial.println("Subscribed to GARAGE");
}

if (client.subscribe("home/alarm/set")) {
  Serial.println("Subscribed to ALARM");
}
client.subscribe("home/garage/distance/request");
Serial.println("Subscribed to GARAGE DISTANCE");
    } else {
      Serial.print(" failed, state = ");
      Serial.print(client.state());
      Serial.println(" . Retry in 2 seconds");
      delay(2000);
    }
  }
}

// ===== DISTANCE MEASUREMENT =====

float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}

// ===== KEYPAD SECURITY =====

void checkKeypad() {

  char key = keypad.getKey();

  if (key) {

    Serial.print("Key pressed: ");
    Serial.println(key);

    if (key == '*') {
      enteredCode = "";
      Serial.println("Code cleared");
    }

    else if (key == '#') {

      if (enteredCode.length() == 0) {
        return;
      }

      if (enteredCode == correctCode) {

        Serial.println("Correct PIN!");
        wrongAttempts = 0;
        alarmAlertSent = false;

      } else {

        wrongAttempts++;

        Serial.print("Incorrect PIN! Attempts: ");
        Serial.println(wrongAttempts);

        if (wrongAttempts >= 3 && !alarmAlertSent) {

          Serial.println("SECURITY ALERT: 3 INCORRECT ATTEMPTS!");

          client.publish(
            "home/security/event",
            "SECURITY_ALERT_3_ATTEMPTS"
          );

          alarmAlertSent = true;
        }
      }

      enteredCode = "";
    }

    else if (key >= '0' && key <= '9') {

      if (enteredCode.length() < 4) {
        enteredCode += key;
      }
    }
  }
}


void setup() {
  Serial.begin(115200);
  


  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);



  delay(500);

  setColor(LOW, LOW, LOW);

  setupWiFi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  garageServo.setPeriodHertz(50);

  int servoChannel = garageServo.attach(SERVO_PIN, 500, 2400);

  Serial.print("Servo channel: ");
  Serial.println(servoChannel);

  if (servoChannel >= 0) {
    Serial.println("Servo attached successfully!");
  } else {
    Serial.println("Servo attachment failed!");
  }
}
void loop() {
  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();
  checkKeypad();
}
