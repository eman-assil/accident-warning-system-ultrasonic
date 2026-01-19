#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD Setup: Set the LCD address to 0x27 for a 16 chars and 2 line display
// If 0x27 doesn't work, try 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin Definitions
const int trigPin = 9;
const int echoPin = 10;
const int buttonPin = 2;

// Variables for Ultrasonic Sensor
long duration;
int distance;

// Variables for Accident Alert Logic
bool accidentMode = false;           // Flag to check if we are in accident mode
unsigned long accidentStartTime = 0; // To store the time when button was pressed
const long accidentDuration = 30000; // 30 seconds in milliseconds

void setup() {
  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Initialize Pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP); // Using internal resistor (Button connects to GND)

  // Boot message
  lcd.setCursor(0, 0);
  lcd.print("System Ready...");
  delay(1000);
  lcd.clear();
}

void loop() {
  // 1. Check Button Status
  // If button is pressed (LOW because of INPUT_PULLUP)
  if (digitalRead(buttonPin) == LOW) {
    if (!accidentMode) {
      accidentMode = true;           // Activate accident mode
      accidentStartTime = millis();  // Record the time of the press
      lcd.clear();                   // Clear screen for new message
    }
  }

  // 2. Main Logic Selector
  if (accidentMode) {
    displayAccidentWarning();
  } else {
    checkDistanceAndDisplay();
  }
}

// Function to handle the 30-second accident alert
void displayAccidentWarning() {
  // Check if 30 seconds have passed
  if (millis() - accidentStartTime < accidentDuration) {
    lcd.setCursor(0, 0);
    lcd.print("Warning!!");
    lcd.setCursor(0, 1);
    lcd.print("Accident ahead");
  } else {
    // 30 seconds are over, reset mode
    accidentMode = false;
    lcd.clear();
  }
}

// Function to handle distance measurement
void checkDistanceAndDisplay() {
  // Clear the trigPin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  // Sets the trigPin on HIGH state for 10 micro seconds
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Reads the echoPin, returns the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);
  // Calculating the distance
  distance = duration * 0.034 / 2;

  // Display Logic
  if (distance < 30) {
    lcd.setCursor(0, 0);
    lcd.print("Warning!!      "); // Extra spaces to clear previous text
    lcd.setCursor(0, 1);
    lcd.print("too close      ");
  } else {
    // Normal State (Optional: Display current distance)
    lcd.setCursor(0, 0);
    lcd.print("Distance: ");
    lcd.print(distance);
    lcd.print("cm   ");
    lcd.setCursor(0, 1);
    lcd.print("Safe Drive...  ");
  }
  
  delay(100); // Small delay for stability
}