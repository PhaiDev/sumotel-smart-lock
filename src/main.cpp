#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define I2C_SDA 25
#define I2C_SCL 26
#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2
LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

//keypad
char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[4] = {19,21,22,23};
byte colPins[4] = {18,5,17,13}; // Moved col 4 from 16 to 13 to avoid I2C SCL (16) conflict

Keypad keypad = Keypad(makeKeymap(keys),rowPins,colPins,4,4);
//esp32
const int RELAY_PIN = 27;
const char* WIFI_SSID = "YOUR_SSID";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* API_URL = "http://YOUR_SERVER_IP:3000/api/book";
//const size_t pinSize = 6;

String correctPin = "";
String inputPin = "";
int wrongCount = 0;
bool isLocked = false;

void showWelcome() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SUMOTEL    #:OK");
  lcd.setCursor(0, 1);
  lcd.print("PIN:______ *:CL");
}

void showInput(String input) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.printf("Enter PIN:   %d/3", wrongCount);

  // แสดง * แทนตัวเลข
  lcd.setCursor(0, 1);
  String masked = "";
  for (int i = 0; i < input.length(); i++) masked += "* ";
  for (int i = input.length(); i < 6; i++) masked += "_ ";
  lcd.print(masked);
}

void showUnlocked() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("UNLOCKED!");
  lcd.setCursor(0, 1);
  lcd.print("Welcome! (3s)");
}

void showWrongPin() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WRONG PIN!");
  lcd.setCursor(0, 1);
  if (wrongCount >= 3) {
    lcd.print("Locked 30s!");
  } else {
    lcd.printf("Attempts: %d/3", wrongCount);
  }
}

void showLocked(int secondsLeft) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("** LOCKED **");
  lcd.setCursor(0, 1);
  lcd.printf("Wait: %ds", secondsLeft);
}

void showConnecting() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SUMOTEL");
  lcd.setCursor(0, 1);
  lcd.print("Connecting WiFi.");
}

void showReady(String ip) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WiFi Connected!");
  lcd.setCursor(0, 1);
  lcd.print(ip);
}

void showPinLoaded() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready!");
  lcd.setCursor(0, 1);
  lcd.print("Enter your PIN");
  delay(1500);
}

void fetchPin() {
  //WiFiClientSecure client;
  //client.setInsecure();
  HTTPClient http;
  Serial.println("Connecting to: " + String(API_URL));
  http.begin(API_URL);
  http.addHeader("ngrok-skip-browser-warning", "true");
 
  int code = http.GET();

  if(code == 200) {
    String body = http.getString();

    Serial.println("Raw Body : " + body);
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc,body);

    if (err) {
      Serial.println("JSON parse error: " + String(err.c_str()));
      return;
    }

    showPinLoaded();
    
    correctPin = doc[0]["pinCode"].as<String>();
    Serial.println("PIN loaded: " + correctPin);

  } else {
      Serial.println("Fetch failed: " + String(code));
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("PIN fetch fail!");
      lcd.setCursor(0, 1);
      lcd.printf("Error: %d", code);
  }

  http.end();
}

void unlock() {
  showUnlocked();
  digitalWrite(RELAY_PIN , HIGH);
  delay(3000);
  digitalWrite(RELAY_PIN , LOW);
  showWelcome();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN , OUTPUT);
  digitalWrite(RELAY_PIN , LOW);

  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();
  showConnecting();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println('.');
  }
  Serial.println("\nWiFi Connected");
  String ip = WiFi.localIP().toString();
  Serial.println("IP: " + ip);
  showReady(ip);
  delay(2000);

  fetchPin();
  showWelcome();
  
}

void loop() {
  if (isLocked) return;

  char key = keypad.getKey();
  if (!key) return;

  Serial.println("Key: " + String(key));

  if (key == '*') {
    // Clear
    inputPin = "";
    showWelcome();

  } else if (key == '#') {
    // Confirm
    if (inputPin == correctPin) {
      unlock();
    } else {
      wrongCount++;
      showWrongPin();
      delay(1500);

      if (wrongCount >= 3) {
        // Lock 30 วิ
        isLocked = true;
        for (int i = 30; i > 0; i--) {
          showLocked(i);
          delay(1000);
        }
        wrongCount = 0;
        isLocked = false;
      }
    }
     inputPin = "";
      showWelcome();

  } else if (inputPin.length() < 6) {
    inputPin += key;
    showInput(inputPin);
  }
}