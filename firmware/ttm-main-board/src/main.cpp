// #include <Arduino.h>
// #include <AccelStepper.h>
// #include <HX711.h>
// #include <SPI.h>
// #include "../lib/Deformation.h"

// #define STOP 0
// #define MANUAL 1
// #define AUTOMATIC 2
// #define CALIBRATION 3

// // Control pannel pins
// const int SAFETY_BTN = 5;
// const int UP_BTN = 4;
// const int DOWN_BTN = 3;
// const int SPEED_UP_BTN = 2;
// const int SPEED_DOWN_BTN = A3;
// const int MODE_BTN = A2;
// const int TARE_BTN = A1;
// const int STOP_BTN = A0;
// const int DOUT_PIN = 9;
// const int CLK_PIN = 8;
// const int SS_PIN = 10;

// // Object definitions
// union MasterPacket {
//   struct {
//     bool running1;    // 1 byte
//     bool running2;    // 1 byte
//     bool dir;         // 1 byte
//     uint8_t speed;    // 1 byte
//   } vars;
//   byte bytes[4];
// };

// union SlavePacket {
//   long position;      // 4 bytes
//   byte bytes[4];
// };

// MasterPacket masterData;
// SlavePacket slaveData;
// HX711 loadCell;

// // Stepper motor variables
// long position = 0;

// // Load cell variables
// long calibrationFactor = -43500;
// float load;
// int next_target_load = 1; 

// // Button states
// bool safe;
// bool up;
// bool down;
// bool speedUp;
// bool speedDown;
// bool modeBtn;
// bool tare;
// bool stop;
// static bool previousUp;
// static bool previousDown;
// static bool previousSpeedUp;
// static bool previousSpeedDown;
// static bool previousMode;
// static bool previousTare;
// static bool previousStop;


// // Time variables
// unsigned long slaveTime = 100; // time in ms
// unsigned long monitorTime = 100; // time in ms
// unsigned long previousTime = 0;

// // Other variables
// int mode = MANUAL;

// // Function prototypes

// // detects change in state of button
// bool changeState(bool state, bool *previousState);
// // Use the buttons to manually control the machine
// void runManual();
// // Use the buttons to start and stop automatic testing
// void runAutomatic();
// // like manual mode but logs data for calibrating deformation
// void runCalibration();
// // Stop all motors and wait for mode change input
// void runStandBy();


// void setup() {
//   Serial.begin(115200);

//   // Initialize pins
//   pinMode(SAFETY_BTN, INPUT_PULLUP);
//   pinMode(UP_BTN, INPUT_PULLUP);
//   pinMode(DOWN_BTN, INPUT_PULLUP);
//   pinMode(SPEED_UP_BTN, INPUT_PULLUP);
//   pinMode(SPEED_DOWN_BTN, INPUT_PULLUP);
//   pinMode(MODE_BTN, INPUT_PULLUP);
//   pinMode(TARE_BTN, INPUT_PULLUP);
//   pinMode(STOP_BTN, INPUT_PULLUP);
//   pinMode(SS_PIN, OUTPUT);

//   // Initialize load cell
//   loadCell.begin(DOUT_PIN, CLK_PIN);
//   loadCell.set_scale(calibrationFactor);
//   loadCell.tare();

//   // Initialize SPI
//   SPI.begin();
//   digitalWrite(SS_PIN, HIGH);

//   // Serial message
//   Serial.println("Tesnile Test Machine Ready to go");
  
// }


// void loop() {
//   // ----- Read inputs -----
//   // safe = digitalRead(SAFETY_BTN) ? LOW : HIGH;
//   // if (!safe) {
//   //   return; // Skip the rest of the loop if safety button is not pressed
//   // }
//   up = digitalRead(UP_BTN) ? LOW : HIGH;
//   down = digitalRead(DOWN_BTN) ? LOW : HIGH;
//   speedUp = digitalRead(SPEED_UP_BTN) ? LOW : HIGH;
//   speedDown = digitalRead(SPEED_DOWN_BTN) ? LOW : HIGH;
//   modeBtn = digitalRead(MODE_BTN) ? LOW : HIGH;
//   tare = digitalRead(TARE_BTN) ? LOW : HIGH;
//   stop = digitalRead(STOP_BTN) ? LOW : HIGH;
//   if (stop) {
//     mode = STOP;
//   }
//   if (changeState(modeBtn, &previousMode)) {
//     if (mode == MANUAL)
//       mode = AUTOMATIC;
//     else if (mode == AUTOMATIC)
//       mode = CALIBRATION;
//     else if (mode == CALIBRATION)
//       mode = MANUAL;
//   }

//   // ----- Mode -----
//   if (mode == MANUAL) {
//     runManual();
//   } else if (mode == AUTOMATIC) {
//     runAutomatic();
//   } else if (mode == CALIBRATION) {
//     runCalibration();
//   } else if (mode == STOP) {
//     runStandBy();
//   }

//   // ----- SPI -----
//   if (millis() - previousTime >= slaveTime) {
//     previousTime = millis();
//     digitalWrite(SS_PIN, LOW); // Select Slave
//     // Clock out all 4 bytes, simultaneously recording the Slave's 4 bytes
//     for (int i = 0; i < 4; i++) {
//       slaveData.bytes[i] = SPI.transfer(masterData.bytes[i]);
//     }
//     digitalWrite(SS_PIN, HIGH); // Deselect Slave
//   }


//   // ----- Serial Print TEMPORARY -----
//   if (millis() - previousTime >= monitorTime) {
//     previousTime = millis();
//     // Calculate deformation
//     // displacement = position - deformation[round(load)];
//     Serial.println("--- Serial Data ---");
//     Serial.println(slaveData.position);
//   }
// }


// bool changeState(bool state, bool *previousState)
// {
//   if (state && !(*previousState)) {
//     *previousState = true;
//     return true;
//   } else if (!state && *previousState) {
//     *previousState = false;
//   }
//   return false;
// }

// void runManual()
// {
//   // Update slave to move motors up or down
//   if (up) {
//     masterData.vars.running1 = true;
//     masterData.vars.running2 = true;
//     masterData.vars.dir = true;
//   } else if (down) {
//     masterData.vars.running1 = true;
//     masterData.vars.running2 = true;
//     masterData.vars.dir = false;
//   } else {
//     masterData.vars.running1 = false;
//     masterData.vars.running2 = false;
//   }
//   // Update slave to change speed
//   if (changeState(speedUp, &previousSpeedUp)) {
//     if (masterData.vars.speed < 50) {
//       masterData.vars.speed += 5;
//     } else if (masterData.vars.speed == 50) {
//       masterData.vars.speed = 5;
//     }
//   } else if (changeState(speedDown, &previousSpeedDown)) {
//     if (masterData.vars.speed > 5) {
//       masterData.vars.speed -= 5;
//     }
//   }
//   // Tare motor if button is pressed
//   if (changeState(tare, &previousTare)) {
//     loadCell.tare();
//   }
// }

// void runAutomatic()
// {

// }

// void runCalibration()
// {
//   // Update slave to move motors up or down
//   if (changeState(up, &previousUp)) {
//     masterData.vars.running1 = true;
//     masterData.vars.running2 = true;
//     masterData.vars.dir = true;
//   } else if (changeState(down, &previousDown)) {
//     masterData.vars.running1 = true;
//     masterData.vars.running2 = true;
//     masterData.vars.dir = false;
//   } else { // This currently works like manual mode
//     masterData.vars.running1 = false;
//     masterData.vars.running2 = false;
//   }
//   // Update slave to change speed
//   if (changeState(speedUp, &previousSpeedUp)) {
//     if (masterData.vars.speed < 50) {
//       masterData.vars.speed += 5;
//     } else if (masterData.vars.speed == 50) {
//       masterData.vars.speed = 5;
//     }
//   } else if (changeState(speedDown, &previousSpeedDown)) {
//     if (masterData.vars.speed > 5) {
//       masterData.vars.speed -= 5;
//     }
//   }
//   // Tare motor if button is pressed
//   if (changeState(tare, &previousTare)) {
//     loadCell.tare();
//   }
//   // Send serial data for deformation array
//   if (loadCell.is_ready()) {
//     load = loadCell.get_units(2);

//     // Trigger when the current load reaches or passes the next 1kg mark
//     if (load >= next_target_load) {
//       Serial.print(slaveData.position);
//       Serial.println(",");
      
//       // Increment the target so we wait for the next kg mark
//       next_target_load++; 
//     }
//   }
// }

// void runStandBy()
// {
//   // Stop all motors
//   masterData.vars.running1 = false;
//   masterData.vars.running2 = false;
//   // Write "Machine Stopped\n waiting for input..." to screen
//   // wait for mode to change
// }

#include <Arduino.h>
#include <AccelStepper.h>
#include <HX711.h>
#include <SPI.h>
#include "../lib/Deformation.h"

#define STOP 0
#define MANUAL 1
#define AUTOMATIC 2
#define CALIBRATION 3

// Control pannel pins
const int SAFETY_BTN = 5;
const int UP_BTN = 4;
const int DOWN_BTN = 3;
const int SPEED_UP_BTN = 2;
const int SPEED_DOWN_BTN = A3;
const int MODE_BTN = A2;
const int TARE_BTN = A1;
const int STOP_BTN = A0;
const int DOUT_PIN = 9;
const int CLK_PIN = 8;
const int SS_PIN = 10;

// Object definitions
union MasterPacket {
  struct {
    bool running1;    // 1 byte
    bool running2;    // 1 byte
    bool dir;         // 1 byte
    uint8_t speed;    // 1 byte
  } vars;
  byte bytes[4];
};

union SlavePacket {
  long position;      // 4 bytes
  byte bytes[4];
};

MasterPacket masterData;
SlavePacket slaveData;
HX711 loadCell;

// Stepper motor variables
long position = 0;

// Load cell variables
long calibrationFactor = 16000;
float load;
int next_target_load = 1;

// Button states
bool safe;
bool up;
bool down;
bool speedUp;
bool speedDown;
bool modeBtn;
bool tare;
bool stop;
static bool previousUp;
static bool previousDown;
static bool previousSpeedUp;
static bool previousSpeedDown;
static bool previousMode;
static bool previousTare;
static bool previousStop;


// Time variables
unsigned long slaveTime = 100; // time in ms
unsigned long monitorTime = 1000; // time in ms (Slowed to 1s for debug readability)
unsigned long previousSpiTime = 0; // BUG FIX: Separated SPI timer
unsigned long previousMonitorTime = 0; // BUG FIX: Separated Monitor timer

// Other variables
int mode = MANUAL;

// Function prototypes
bool changeState(bool state, bool *previousState);
void runManual();
void runAutomatic();
void runCalibration();
void runStandBy();


void setup() {
  Serial.begin(115200);
  Serial.println("DEBUG: System booting up...");

  // Initialize pins
  pinMode(SAFETY_BTN, INPUT_PULLUP);
  pinMode(UP_BTN, INPUT_PULLUP);
  pinMode(DOWN_BTN, INPUT_PULLUP);
  pinMode(SPEED_UP_BTN, INPUT_PULLUP);
  pinMode(SPEED_DOWN_BTN, INPUT_PULLUP);
  pinMode(MODE_BTN, INPUT_PULLUP);
  pinMode(TARE_BTN, INPUT_PULLUP);
  pinMode(STOP_BTN, INPUT_PULLUP);
  pinMode(SS_PIN, OUTPUT);
  Serial.println("DEBUG: Pins initialized.");

  // Initialize load cell
  loadCell.begin(DOUT_PIN, CLK_PIN);
  loadCell.set_scale(calibrationFactor);
  loadCell.tare();
  Serial.println("DEBUG: Load cell initialized and tared.");

  // Initialize SPI
  SPI.begin();
  digitalWrite(SS_PIN, HIGH);
  Serial.println("DEBUG: SPI initialized.");

  // Default Master Data
  masterData.vars.speed = 5; 
  masterData.vars.running1 = false;
  masterData.vars.running2 = false;

  // Serial message
  Serial.println("Tensile Test Machine Ready to go");
  Serial.println("DEBUG: Starting in MANUAL mode.");
}


void loop() {
  // ----- Read inputs -----
  up = digitalRead(UP_BTN) ? LOW : HIGH;
  down = digitalRead(DOWN_BTN) ? LOW : HIGH;
  speedUp = digitalRead(SPEED_UP_BTN) ? LOW : HIGH;
  speedDown = digitalRead(SPEED_DOWN_BTN) ? LOW : HIGH;
  modeBtn = digitalRead(MODE_BTN) ? LOW : HIGH;
  tare = digitalRead(TARE_BTN) ? LOW : HIGH;
  stop = digitalRead(STOP_BTN) ? LOW : HIGH;
  
  if (changeState(stop, &previousStop)) {
      mode = STOP;
      Serial.println("DEBUG: STOP button pressed. Entering STOP mode.");
  }

  if (changeState(modeBtn, &previousMode)) {
    if (mode == MANUAL) {
      mode = AUTOMATIC;
      Serial.println("DEBUG: Mode switched to AUTOMATIC");
    } else if (mode == AUTOMATIC) {
      mode = CALIBRATION;
      Serial.println("DEBUG: Mode switched to CALIBRATION");
    } else if (mode == CALIBRATION) {
      mode = MANUAL;
      Serial.println("DEBUG: Mode switched to MANUAL");
    } else if (mode == STOP) {
      mode = MANUAL;
      Serial.println("DEBUG: Exiting STOP mode. Entering MANUAL mode.");
    }
  }

  // ----- Mode -----
  if (mode == MANUAL) {
    runManual();
  } else if (mode == AUTOMATIC) {
    runAutomatic();
  } else if (mode == CALIBRATION) {
    runCalibration();
  } else if (mode == STOP) {
    runStandBy();
  }

  // ----- SPI -----
  // Define your settings: 500 kHz, Most Significant Bit First, SPI Mode 0
  SPISettings slowSPI(500000, MSBFIRST, SPI_MODE0); 

  if (millis() - previousSpiTime >= slaveTime) {
    previousSpiTime = millis();
    
    // 1. Lock in the slower hardware transmission speed
    SPI.beginTransaction(slowSPI); 
    digitalWrite(SS_PIN, LOW); // Select Slave
    
    // 2. Transmit without any delayMicroseconds()
    for (int i = 0; i < 4; i++) {
      slaveData.bytes[i] = SPI.transfer(masterData.bytes[i]);
    }
    
    digitalWrite(SS_PIN, HIGH); // Deselect Slave
    // 3. Release the SPI bus
    SPI.endTransaction(); 
  }

  // ----- Serial Print TEMPORARY -----
  if (millis() - previousMonitorTime >= monitorTime) {
    previousMonitorTime = millis();
    Serial.println("--- Serial Data ---");
    Serial.print("Current Mode: "); Serial.println(mode);
    Serial.print("Master TX -> Speed: "); Serial.print(masterData.vars.speed);
    Serial.print(" | Dir: "); Serial.print(masterData.vars.dir);
    Serial.print(" | Run1: "); Serial.print(masterData.vars.running1);
    Serial.print(" | Run2: "); Serial.println(masterData.vars.running2);
    Serial.print("Slave RX -> Position: "); Serial.println(slaveData.position);
    if (loadCell.is_ready()) {
       Serial.print("Load Cell: "); Serial.println(loadCell.get_units(2));
    } else {
       Serial.println("Load Cell: NOT READY");
    }
    Serial.println("-------------------");
  }
}


bool changeState(bool state, bool *previousState)
{
  if (state && !(*previousState)) {
    *previousState = true;
    return true;
  } else if (!state && *previousState) {
    *previousState = false;
  }
  return false;
}

void runManual()
{
  // Track directional changes for debugging without flooding the monitor
  if (changeState(up, &previousUp)) {
    Serial.println("DEBUG: UP button pressed. Motors running UP.");
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = true;
  } else if (changeState(down, &previousDown)) {
    Serial.println("DEBUG: DOWN button pressed. Motors running DOWN.");
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = false;
  } else if (!up && !down && (previousUp || previousDown)) {
     // Reset previous states manually so we log when buttons are released
     previousUp = false;
     previousDown = false;
     Serial.println("DEBUG: Direction buttons released. Motors stopped.");
     masterData.vars.running1 = false;
     masterData.vars.running2 = false;
  }

  // Continually update holding state if held
  if (up && !down) {
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = true;
  } else if (down && !up) {
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = false;
  } else {
    masterData.vars.running1 = false;
    masterData.vars.running2 = false;
  }

  // Update slave to change speed
  if (changeState(speedUp, &previousSpeedUp)) {
    if (masterData.vars.speed < 50) {
      masterData.vars.speed += 5;
    } else if (masterData.vars.speed == 50) {
      masterData.vars.speed = 5;
    }
    Serial.print("DEBUG: Speed UP pressed. New Speed: ");
    Serial.println(masterData.vars.speed);
  } else if (changeState(speedDown, &previousSpeedDown)) {
    if (masterData.vars.speed > 5) {
      masterData.vars.speed -= 5;
    }
    Serial.print("DEBUG: Speed DOWN pressed. New Speed: ");
    Serial.println(masterData.vars.speed);
  }

  // Tare motor if button is pressed
  if (changeState(tare, &previousTare)) {
    Serial.println("DEBUG: TARE button pressed. Taring load cell...");
    loadCell.tare();
  }
}

void runAutomatic()
{
   // Add logic later
}

void runCalibration()
{
  // Same logic as manual for movement, logging added
  if (changeState(up, &previousUp)) {
    Serial.println("DEBUG (Calib): UP pressed.");
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = true;
  } else if (changeState(down, &previousDown)) {
    Serial.println("DEBUG (Calib): DOWN pressed.");
    masterData.vars.running1 = true;
    masterData.vars.running2 = true;
    masterData.vars.dir = false;
  } else if (!up && !down) { 
    masterData.vars.running1 = false;
    masterData.vars.running2 = false;
  }

  if (changeState(speedUp, &previousSpeedUp)) {
    if (masterData.vars.speed < 50) masterData.vars.speed += 5;
    else if (masterData.vars.speed == 50) masterData.vars.speed = 5;
    Serial.print("DEBUG (Calib): Speed UP. Speed: "); Serial.println(masterData.vars.speed);
  } else if (changeState(speedDown, &previousSpeedDown)) {
    if (masterData.vars.speed > 5) masterData.vars.speed -= 5;
    Serial.print("DEBUG (Calib): Speed DOWN. Speed: "); Serial.println(masterData.vars.speed);
  }

  if (changeState(tare, &previousTare)) {
    Serial.println("DEBUG (Calib): Taring load cell...");
    loadCell.tare();
  }

  if (loadCell.is_ready()) {
    load = loadCell.get_units(2);
    if (load >= next_target_load) {
      Serial.print("DEBUG (Calib): Target load ");
      Serial.print(next_target_load);
      Serial.println("kg reached! Logging position.");
      
      Serial.print(slaveData.position);
      Serial.println(",");
      next_target_load++; 
    }
  }
}

void runStandBy()
{
  // Stop all motors
  masterData.vars.running1 = false;
  masterData.vars.running2 = false;
  
  // Throttle the standby message so it only prints once per second
  static unsigned long lastStandByPrint = 0;
  if (millis() - lastStandByPrint > 1000) {
      Serial.println("Machine Stopped. Waiting for input...");
      lastStandByPrint = millis();
  }
}