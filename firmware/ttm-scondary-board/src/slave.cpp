// This code was made by Gemini
#include <SPI.h>

// --- SPI Data Unions ---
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
  long position;      
  byte bytes[4];
};

volatile MasterPacket masterData;
volatile SlavePacket slaveData;
MasterPacket localData;

volatile byte byteIndex = 0;
volatile bool newData = false;

// --- Motor Execution State (Decoupled from SPI) ---
volatile long currentPosition = 0; 
volatile bool activeRun1 = false;
volatile bool activeRun2 = false;
volatile bool activeDir = true;

// --- Pin Mapping ---
// Stepper 1 : Pin 8 (PB0)
// Stepper 2 : Pin 7 (PD7)
// Direction : Pin 6 (PD6)
// LED       : Pin 9 (PB1)
const int step1Pin = 8; 
const int step2Pin = 7; 
const int dirPin   = 6; 
const int ledPin   = 9; 
const int ssPin    = 10; // Standard SS pin on Uno/Nano (PB2)

void setup() {
  pinMode(step1Pin, OUTPUT);
  pinMode(step2Pin, OUTPUT);
  pinMode(dirPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(ssPin, INPUT_PULLUP);
  
  cli(); 

  // Hardware Timer Setup (Timer 1)
  TCCR1A = 0; 
  TCCR1B = 0; 
  TCNT1  = 0; 
  TCCR1B |= (1 << WGM12); // CTC Mode
  TCCR1B |= (1 << CS11);  // Prescaler = 8 (2MHz)
  
  // Pin Change Interrupt Setup for SS (Pin 10 / PB2)
  PCICR |= (1 << PCIE0);     
  PCMSK0 |= (1 << PCINT2);   

  sei(); 

  // SPI Configuration
  SPCR |= bit(SPE);
  pinMode(MISO, OUTPUT);
  SPI.attachInterrupt();

  slaveData.position = 0;
  SPDR = slaveData.bytes[0];

  // Serial message
  Serial.begin(115200);
  Serial.println("Slave Ready");
}

// PIN CHANGE INTERRUPT (SS Pin Active Low)
ISR(PCINT0_vect) {
  sei();
  
  if (!(PINB & (1 << PINB2))) { 
    // Atomic copy before SPI transmission begins
    slaveData.position = currentPosition; 
    byteIndex = 0;
    SPDR = slaveData.bytes[0]; 
  }
}

// TIMER INTERRUPT (Highest Priority Execution)
ISR(TIMER1_COMPA_vect) {
  // Direct Port Manipulation for maximum speed
  if (activeRun1) {
    PORTB ^= (1 << PORTB0); // Toggle Pin 8
    
    // Track position on the rising edge of Stepper 1
    if (PORTB & (1 << PORTB0)) {
      activeDir ? currentPosition++ : currentPosition--;
    }
  }
  
  if (activeRun2) {
    PORTD ^= (1 << PORTD7); // Toggle Pin 7
  }
}

// SPI INTERRUPT
ISR(SPI_STC_vect) {
  sei();

  masterData.bytes[byteIndex] = SPDR; 
  byteIndex++; 

  if (byteIndex < 4) {
    SPDR = slaveData.bytes[byteIndex]; 
  } else {
    byteIndex = 0;
    SPDR = slaveData.bytes[0]; 
    newData = true; 
  }
}

void loop() {
  if (newData) {
    // DEBUG: turn on light for received data
    PORTB |= (1 << PORTB1); // Turn on LED
    // 1. Safe Data Extraction (Double-Buffering)    
    cli(); // Disable interrupts
    // Manually copy the 4 bytes to bypass the struct assignment error
    for (int i = 0; i < 4; i++) {
      localData.bytes[i] = masterData.bytes[i];
    }
    newData = false;
    sei(); // Re-enable interrupts

    // 2. Direct Port Manipulation for LED (Pin 9 / PB1)
    if (localData.vars.running1 || localData.vars.running2) {
      PORTB |= (1 << PORTB1);
    } else {
      PORTB &= ~(1 << PORTB1);
    }

    // 3. Direct Port Manipulation for Direction (Pin 6 / PD6)
    if (localData.vars.dir) {
      PORTD |= (1 << PORTD6);
    } else {
      PORTD &= ~(1 << PORTD6);
    }

    // 4. Update Atomic Execution Variables for Timer ISR
    activeRun1 = localData.vars.running1;
    activeRun2 = localData.vars.running2;
    activeDir  = localData.vars.dir;

    // 5. Motor Speed Control
    if (localData.vars.speed == 0) {
      TIMSK1 &= ~(1 << OCIE1A); // Stop timer interrupts
    } else {
      unsigned long speed_mm_min = localData.vars.speed; 
      unsigned long toggleFrequency = speed_mm_min * 204;
      unsigned int targetTicks = (2000000 / toggleFrequency) - 1;

      cli(); 
      OCR1A = targetTicks; 
      sei();
      
      TIMSK1 |= (1 << OCIE1A); // Start timer interrupts
    }
  }
}