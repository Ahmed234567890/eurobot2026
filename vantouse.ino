// L298N Compressor and FA0520E Air Valve Control
// Compressor: Always running (using enA)
// FA0520E Air Valve: 5 seconds ON, 2 seconds OFF (using only IN3/IN4)

// Define L298N module connections for Compressor (Channel A)
const int enA = 9;       // Enable pin for Compressor
const int in1 = 8;       // Input 1 for Compressor
const int in2 = 7;       // Input 2 for Compressor

// Define L298N module connections for FA0520E Air Valve (Channel B)
const int in3 = 5;       // Input 3 for Air Valve
const int in4 = 4;       // Input 4 for Air Valve

// Timing variables for air valve
const unsigned long VALVE_ON_TIME = 5000;   // 5 seconds ON
const unsigned long VALVE_OFF_TIME = 2000;  // 2 seconds OFF

unsigned long previousMillis = 0;
bool valveState = false;

void setup() {
  // Initialize all pins as outputs
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  // Start compressor immediately (always running)
  startCompressor();
  
  // Ensure FA0520E valve starts in OFF state
  stopAirValve();
  
  // Initialize serial monitor for debugging
  Serial.begin(9600);
  Serial.println("Compressor and FA0520E Air Valve Control Started");
  Serial.println("Compressor: ALWAYS ON");
  Serial.println("FA0520E Air Valve: 5 seconds ON, 2 seconds OFF");
  Serial.println("Using shared enable pin - valve controlled by IN3/IN4 only");
}

void loop() {
  // Control air valve timing using non-blocking millis()
  unsigned long currentMillis = millis();
  
  if (valveState == false) {
    // Valve is OFF, check if it's time to turn ON
    if (currentMillis - previousMillis >= VALVE_OFF_TIME) {
      startAirValve();
      valveState = true;
      previousMillis = currentMillis;
      Serial.println("FA0520E Air Valve: OPEN");
    }
  } else {
    // Valve is ON, check if it's time to turn OFF
    if (currentMillis - previousMillis >= VALVE_ON_TIME) {
      stopAirValve();
      valveState = false;
      previousMillis = currentMillis;
      Serial.println("FA0520E Air Valve: CLOSED");
    }
  }
}

void startCompressor() {
  // Set compressor direction (forward)
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  
  // Enable compressor (full speed)
  analogWrite(enA, 255);
  Serial.println("Compressor started");
}

void startAirValve() {
  // For FA0520E solenoid valve - set direction to open
  // Since enB is shared with enA (always enabled), we just control direction pins
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void stopAirValve() {
  // Stop air valve by setting both inputs LOW
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}