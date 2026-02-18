// Flight Simulator Controller - Arduino Code
// Hardware: Arduino Uno, Joystick (A0, A1), Button (D2)

// Define pin connections
const int JOYSTICK_X_PIN = A0;     // Analog pin for X-axis
const int JOYSTICK_Y_PIN = A1;     // Analog pin for Y-axis
const int BUTTON_PIN = 2;          // Digital pin for button

// Variables to store sensor readings
int joystickX = 0;
int joystickY = 0;
boolean buttonPressed = false;

// Timing variable (send data every 50ms)
unsigned long lastSendTime = 0;
const unsigned long SEND_INTERVAL = 1500; // milliseconds

void setup() {
  // Initialize serial communication at 9600 baud
  Serial.begin(9600);
  
  // Configure button pin as input with internal pull-up
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Print initialization message
  Serial.println("Flight Simulator Controller Ready");
  delay(500);
}

void loop() {
  // Read sensor values
  joystickX = analogRead(JOYSTICK_X_PIN);    // Range: 0-1023
  joystickY = analogRead(JOYSTICK_Y_PIN);    // Range: 0-1023
  buttonPressed = digitalRead(BUTTON_PIN);  // Inverted because pull-up (HIGH = not pressed, LOW = pressed)
  
  // Send data at regular intervals to prevent flooding the serial port
  if (millis() - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = millis();
    
    // Format: "X:value,Y:value,B:value\n"
    // This makes it easy for Unreal Engine to parse
    Serial.print("X:");
    Serial.print(joystickX);
    Serial.print(",Y:");
    Serial.print(joystickY);
    Serial.print(",B:");
    Serial.println(buttonPressed ? 1 : 0);
  }
}