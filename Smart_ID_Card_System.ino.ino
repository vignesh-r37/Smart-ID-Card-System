#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// RFID Reader Pins
#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN); // Create MFRC522 instance

// LCD Display (Adjust I2C address if needed, common ones are 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo Motor Pins
#define ENTRY_DOOR_SERVO_PIN 7
#define EXIT_DOOR_SERVO_PIN  6 // New pin for the exit door servo
Servo entryDoorServo;
Servo exitDoorServo; // New servo object

// IR Sensor Pin (for exit door)
#define IR_SENSOR_PIN 5 // Digital pin for IR sensor output

// Optional LED Pin
#define LED_PIN 2

// --- Data Structure ---
struct AuthorizedUser {
  String uid;
  String name;
  String rollNumber;
 // String studentClass;
  String branch;
  String studentClass;
};

// Define authorized users here.
// Replace these sample values with actual card details locally.
// Do not publish personal information or real RFID UIDs.

AuthorizedUser authorizedUsers[] = {
  {"AA BB CC DD", "Student 1", "ROLL001", "ECE", "A"},
  {"11 22 33 44", "Student 2", "ROLL002", "ECE", "A"}
};

const int NUM_AUTHORIZED_USERS =
  sizeof(authorizedUsers) / sizeof(authorizedUsers[0]);

// Servo positions for locked/unlocked
const int LOCKED_POSITION = 0;   // Adjust as needed
const int UNLOCKED_POSITION = 90; // Both entry and exit doors will open to 90 degrees

void setup() {
  Serial.begin(9600);
  SPI.begin();         // Init SPI bus
  mfrc522.PCD_Init();  // Init MFRC522

  lcd.init();          // Initialize the LCD
  lcd.backlight();     // Turn on LCD backlight
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Smart ID System");
  lcd.setCursor(0, 1);
  lcd.print("Scan for Entry");

  entryDoorServo.attach(ENTRY_DOOR_SERVO_PIN);
  exitDoorServo.attach(EXIT_DOOR_SERVO_PIN);

  entryDoorServo.write(LOCKED_POSITION); // Ensure entry door is initially locked
  exitDoorServo.write(LOCKED_POSITION);  // Ensure exit door is initially locked

  pinMode(IR_SENSOR_PIN, INPUT); // Set IR sensor pin as input
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("System Initialized.");
  Serial.println("Waiting for scan or exit detection...");
}

void loop() {
  // --- Entry Door Logic (RFID) ---
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    handleEntryDoor();
  }

  // --- Exit Door Logic (IR Sensor) ---
  // The IR sensor often outputs LOW when an object is detected.
  // Check your specific sensor if it's HIGH when detected.
  int irSensorState = digitalRead(IR_SENSOR_PIN);
  if (irSensorState == LOW) {
    handleExitDoor();
  }

  // Small delay to prevent continuous reading or rapid toggling
  delay(50);
}

void handleEntryDoor() {
  String currentUid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    currentUid += (mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    currentUid += String(mfrc522.uid.uidByte[i], HEX);
    if (i < mfrc522.uid.size - 1)
     { // Fixed typo: mfrc525 -> mfrc522
      currentUid += " ";
    }
  }
  currentUid.toUpperCase();

  Serial.print("Scanned UID (Entry): ");
  Serial.println(currentUid);

  bool authorized = false;
  String displayName = "";
  String displayRollNumber = "";
  String displayClass = "";
  String displayBranch = "";

  for (int i = 0; i < NUM_AUTHORIZED_USERS; i++) {
    if (currentUid.equals(authorizedUsers[i].uid)) {
      authorized = true;
      displayName = authorizedUsers[i].name;
      displayRollNumber = authorizedUsers[i].rollNumber;
      displayClass = authorizedUsers[i].studentClass;
      displayBranch = authorizedUsers[i].branch;
      break;
    }
  }

  if (authorized) {
    Serial.print("Access Granted (Entry) for: ");
    Serial.print(displayName);
    Serial.print(" (Roll: "); Serial.print(displayRollNumber);
    Serial.print(", Class: "); Serial.print(displayClass);
    Serial.print(", Branch: "); Serial.print(displayBranch);
    Serial.println(")");

    // Display on LCD: Name and Roll Number
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(displayName);
    lcd.setCursor(0, 1);
    lcd.print("Roll: ");
    lcd.print(displayRollNumber);

    digitalWrite(LED_PIN, HIGH); // Turn on LED for authorized access
    entryDoorServo.write(UNLOCKED_POSITION); // Open the entry door (90 degrees)
    delay(2000); // Keep entry door open for a moment

    // Display on LCD: Class and Branch
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Class: ");
    lcd.print(displayClass);
    lcd.setCursor(0, 1);
    lcd.print("Branch: ");
    lcd.print(displayBranch);
    delay(1000); // Display for a moment

    entryDoorServo.write(LOCKED_POSITION); // Close the entry door
    digitalWrite(LED_PIN, LOW); // Turn off LED

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Entry Door Closed");
    lcd.setCursor(0, 1);
    lcd.print("Scan for Entry"); // Reset message

  } else {
    Serial.println("Access Denied (Entry)!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Entry Denied!");
    lcd.setCursor(0, 1);
    lcd.print("Invalid Card");
    digitalWrite(LED_PIN, LOW);
    entryDoorServo.write(LOCKED_POSITION); // Keep entry door locked
    delay(2000);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Smart ID System");
    lcd.setCursor(0, 1);
    lcd.print("Scan for Entry");
  }

  mfrc522.PICC_HaltA(); // Halt PICC
  mfrc522.PCD_StopCrypto1(); // Stop encryption on PCD
}


void handleExitDoor() {
  // Debounce for IR sensor to prevent multiple triggers from one presence
  static unsigned long lastIrTriggerTime = 0;
  const long debounceDelay = 500; // milliseconds

  if (millis() - lastIrTriggerTime < debounceDelay) {
    return; // Too soon since last trigger
  }

  lastIrTriggerTime = millis();
  Serial.println("Presence Detected (Exit)!");
  // NO LCD display messages when exit door is triggered

  exitDoorServo.write(UNLOCKED_POSITION); // Open the exit door (90 degrees)
  delay(3000); // Keep exit door open for 3 seconds (adjust as needed)

  exitDoorServo.write(LOCKED_POSITION); // Close the exit door
  // NO LCD display messages after exit door closes, return to entry prompt
  // The LCD will automatically revert to "Scan for Entry" because the loop
  // doesn't have other conditions overriding it.
}