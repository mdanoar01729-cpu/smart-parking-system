#include <Servo.h>

//                                                 Md Anoar Hossain
// SMART PARKING SYSTEM
// 2 Switches used as IR sensors
// Maximum Parking Capacity = 6


// ---------- Sensor Pins ----------
const int outsideSensor = 10;   // Outside IR / Switch S1
const int insideSensor  = 11;   // Inside IR / Switch S2

// ---------- Servo ----------
const int servoPin = 9;

Servo gateServo;

// Servo positions
const int GATE_CLOSED = 0;
const int GATE_OPEN   = 90;

// ---------- 7-Segment Pins ----------
// Common Cathode Display
//          a  b  c  d  e  f  g
int segmentPins[7] = {2, 3, 4, 5, 6, 7, 8};

// ---------- Parking ----------
const int totalSlots = 6;

int carCount = 0;
int vacancy = 6;

// ---------- Detection ----------
enum DetectionState {
  IDLE,
  WAIT_FOR_INSIDE,     // Outside detected first = possible ENTRY
  WAIT_FOR_OUTSIDE     // Inside detected first = possible EXIT
};

DetectionState state = IDLE;

// Maximum time allowed between two sensors
const unsigned long sensorTimeout = 2000;

unsigned long firstSensorTime = 0;

// Gate timer
unsigned long gateOpenTime = 0;
bool gateOpened = false;

const unsigned long gateDelay = 1500;

// ---------- Switch Previous States ----------
bool previousOutside = HIGH;
bool previousInside = HIGH;



// 7-SEGMENT NUMBER TABLE
// Common Cathode
// HIGH = segment ON

byte numbers[7][7] = {

  // a b c d e f g

  {1,1,1,1,1,1,0},   // 0

  {0,1,1,0,0,0,0},   // 1

  {1,1,0,1,1,0,1},   // 2

  {1,1,1,1,0,0,1},   // 3

  {0,1,1,0,0,1,1},   // 4

  {1,0,1,1,0,1,1},   // 5

  {1,0,1,1,1,1,1}    // 6
};


// ==========================================
// SETUP
// ==========================================

void setup() {

  // Switches / IR sensors
  pinMode(outsideSensor, INPUT_PULLUP);
  pinMode(insideSensor, INPUT_PULLUP);

  // 7-segment pins
  for (int i = 0; i < 7; i++) {
    pinMode(segmentPins[i], OUTPUT);
  }

  // Servo
  gateServo.attach(servoPin);

  closeGate();

  // Initially parking is empty
  carCount = 0;
  vacancy = totalSlots;

  displayNumber(vacancy);

  Serial.begin(9600);

  Serial.println("SMART PARKING SYSTEM");
  Serial.println("--------------------");
  Serial.println("Total Slots = 6");
  Serial.println("Available Slots = 6");
}


// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

  bool outsideState = digitalRead(outsideSensor);
  bool insideState  = digitalRead(insideSensor);

  // Detect only the moment the switch is pressed
  bool outsidePressed =
      (outsideState == LOW && previousOutside == HIGH);

  bool insidePressed =
      (insideState == LOW && previousInside == HIGH);


  // ========================================
  // IDLE STATE
  // ========================================

  if (state == IDLE) {

    // Outside sensor detected first
    if (outsidePressed) {

      Serial.println("Outside sensor detected");

      // Only allow entry if parking has space
      if (vacancy > 0) {

        openGate();

        state = WAIT_FOR_INSIDE;
        firstSensorTime = millis();

        Serial.println("Waiting for Inside Sensor...");
      }

      else {

        Serial.println("PARKING FULL!");
      }
    }


    // Inside sensor detected first
    else if (insidePressed) {

      Serial.println("Inside sensor detected");

      // Only process exit if cars exist
      if (carCount > 0) {

        openGate();

        state = WAIT_FOR_OUTSIDE;
        firstSensorTime = millis();

        Serial.println("Waiting for Outside Sensor...");
      }
    }
  }



  
  // ENTRY CONDITION
  // Outside -> Inside
 

  else if (state == WAIT_FOR_INSIDE) {

    if (insidePressed) {

      carCount++;

      if (carCount > totalSlots) {
        carCount = totalSlots;
      }

      vacancy = totalSlots - carCount;

      displayNumber(vacancy);

      Serial.println();
      Serial.println("CAR ENTRY");
      Serial.print("Cars Inside = ");
      Serial.println(carCount);

      Serial.print("Available Slots = ");
      Serial.println(vacancy);

      Serial.println("---------------------");

      gateOpenTime = millis();
      gateOpened = true;

      state = IDLE;
    }


    // Timeout
    if (millis() - firstSensorTime > sensorTimeout) {

      Serial.println("ENTRY timeout");

      state = IDLE;

      closeGate();
    }
  }



  // ========================================
  // EXIT CONDITION
  // Inside -> Outside
  // ========================================

  else if (state == WAIT_FOR_OUTSIDE) {

    if (outsidePressed) {

      carCount--;

      if (carCount < 0) {
        carCount = 0;
      }

      vacancy = totalSlots - carCount;

      displayNumber(vacancy);

      Serial.println();
      Serial.println("CAR EXIT");

      Serial.print("Cars Inside = ");
      Serial.println(carCount);

      Serial.print("Available Slots = ");
      Serial.println(vacancy);

      Serial.println("---------------------");

      gateOpenTime = millis();
      gateOpened = true;

      state = IDLE;
    }


    // Timeout
    if (millis() - firstSensorTime > sensorTimeout) {

      Serial.println("EXIT timeout");

      state = IDLE;

      closeGate();
    }
  }



 
  // AUTOMATIC GATE CLOSING


  if (gateOpened) {

    if (millis() - gateOpenTime >= gateDelay) {

      closeGate();

      gateOpened = false;
    }
  }


  // Save switch states for edge detection
  previousOutside = outsideState;
  previousInside = insideState;

  delay(20);     // Small debounce delay
}




// DISPLAY NUMBER


void displayNumber(int number) {

  if (number < 0)
    number = 0;

  if (number > 6)
    number = 6;

  for (int i = 0; i < 7; i++) {

    digitalWrite(
      segmentPins[i],
      numbers[number][i]
    );
  }
}


// ==========================================
// OPEN GATE
// ==========================================

void openGate() {

  gateServo.write(GATE_OPEN);

  Serial.println("Gate OPEN");
}


// ==========================================
// CLOSE GATE
// ==========================================

void closeGate() {

  gateServo.write(GATE_CLOSED);

  Serial.println("Gate CLOSED");
}
