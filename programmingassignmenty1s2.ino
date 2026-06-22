// Project Automatic Sensor Trash Bin
#include <ESP32Servo.h>

// 1. PIN DEFINITIONS
#define IR_PIN      32  // Input: IR Sensor
#define BUTTON_PIN  12  // Input: Manual Override Button
#define SWITCH_PIN  13  // Input: Auto-Mode Slide Switch
#define SERVO_PIN   27  // Output: Servo Motor
#define LED_PIN     26  // Output: Status LED
#define BUZZER_PIN  25  // Output: Completion Buzzer

// 2. STRUCTURE
struct MachineState {
    int isLocked;       // 1 = Busy, 0 = Idle
    int autoEnabled;    // 1 = Switch ON, 0 = Switch OFF
    int totalCycles;    // Counts how many times it worked
};

// Create an instance of our structure
struct MachineState trashBin = {0, 0, 0};

Servo servoMotor;

// 3. FUNCTION PROTOTYPES
void open_lid_action();
void play_buzzer(int beeps);

void setup() {
    Serial.begin(115200);

    // Initialize Pins
    pinMode(IR_PIN, INPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(SWITCH_PIN, INPUT);
    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Initialize Servo
    servoMotor.attach(SERVO_PIN);
    servoMotor.write(0);

    Serial.println("--- SYSTEM REBOOT: READY ---");
}

void loop() {

    // Read current hardware states into our structure
    trashBin.autoEnabled = digitalRead(SWITCH_PIN);

    int handDetected = (digitalRead(IR_PIN) == LOW);
    int buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

    // Decision Making
    if ((trashBin.autoEnabled && handDetected) || buttonPressed) {

        // Only activate if the motor isn't already moving
        if (trashBin.isLocked == 0) {

            if (buttonPressed) {
                Serial.println("[LOG] Activated by: MANUAL BUTTON");
            } else {
                Serial.println("[LOG] Activated by: AUTO IR SENSOR");
            }

            // Execute lid operation
            open_lid_action();
        }
    }
}

// 4. MAIN OPERATION FUNCTION
void open_lid_action() {

    trashBin.isLocked = 1;       // System busy
    digitalWrite(LED_PIN, HIGH); // Turn on status LED

    Serial.println("[LOG] Opening lid (90 degrees)...");
    servoMotor.write(90);
    delay(800);

    Serial.println("[LOG] Closing lid (0 degrees)...");
    servoMotor.write(0);
    delay(400);

    digitalWrite(LED_PIN, LOW); // Turn off status LED

    // Notify user operation completed
    play_buzzer(2);

    // Update usage counter
    trashBin.totalCycles++;

    Serial.print("[STATUS] Total usage count: ");
    Serial.println(trashBin.totalCycles);

    Serial.println("--- Ready for next user ---\n");

    trashBin.isLocked = 0; // Unlock system
}

// 5. BUZZER FUNCTION
void play_buzzer(int beeps) {

    Serial.println("[LOG] Beeping buzzer...");

    for (int i = 0; i < beeps; i++) {

        digitalWrite(BUZZER_PIN, HIGH);
        delay(150);

        digitalWrite(BUZZER_PIN, LOW);
        delay(100);
    }
}