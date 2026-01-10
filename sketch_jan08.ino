// Define the 74LS46 control pins (A, B, C, D)
#define DATA_PIN   2  // Pin connected to QH (Serial Out)
#define LATCH_PIN  3  // Pin connected to ST_CP (Latch)
#define CLOCK_PIN  4  // Pin connected to SH_CP (Clock)

int A_pin = 8;
int B_pin = 7;
int C_pin = 6;
int D_pin = 5;

// Define the digit anode control pins (for multiplexing)
int digit1_pin = 9;  // Common anode for digit 1
int digit2_pin = 10; // Common anode for digit 2

unsigned long lastShiftTime = 0;  // Last time shift occurred
unsigned long shiftInterval = 200;  // Interval for shifting (in milliseconds)

unsigned long flashInterval = 2;  // Interval for refreshing digits LED (in milliseconds)
unsigned int digit = 0; // control 7-segment LED
unsigned int state = 0;

void setup() {
  // Set control pins as outputs
  pinMode(A_pin, OUTPUT);
  pinMode(B_pin, OUTPUT);
  pinMode(C_pin, OUTPUT);
  pinMode(D_pin, OUTPUT);
  
  // Set digit anode pins as outputs
  pinMode(digit1_pin, OUTPUT);
  pinMode(digit2_pin, OUTPUT);

  pinMode(DATA_PIN, INPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  
  Serial.begin(9600); // Start serial communication
}

void loop() {
  unsigned long currentMillis = millis();

  byte value = 0;
  int bitValue = 0;


  if (currentMillis - lastShiftTime >= shiftInterval) {
    // It's time to shift data
    switch(state){
      case 0:
        digitalWrite(LATCH_PIN, LOW);  // 
        state = 1;
        break;
      case 1:
        digitalWrite(LATCH_PIN, HIGH);  // 
        state = 2;
        break;
      case 2:
        bitValue = digitalRead(DATA_PIN);  // 
	value = bitValue;
	digitalWrite(CLOCK_PIN, HIGH);
        state = 3;
        break;
      case 3:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 1);
        state = 4;
        break;
      case 4:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 5;
        break;
      case 5:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 2);
        state = 6;
        break;
      case 6:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 7;
        break;
      case 7:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 3);
        state = 8;
        break;
      case 8:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 9;
        break;
      case 9:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 4);
        state = 10;
        break;
      case 10:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 11;
        break;
      case 11:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 5);
        state = 12;
        break;
      case 12:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 13;
        break;
      case 13:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 6);
        state = 14;
        break;
      case 14:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 15;
        break;
      case 15:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 7);
        state = 16;
        break;
      case 16:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 17;
        break;
      case 17:
	digitalWrite(CLOCK_PIN, LOW);
        bitValue = digitalRead(DATA_PIN);  // 
	value |= (bitValue << 8);
        state = 18;
        break;
      case 18:
	digitalWrite(CLOCK_PIN, HIGH);
        state = 0;
        break;
      default:
	state = 0;
    }
    lastShiftTime = currentMillis;
  }
    

  // Example: Display the number 23
  currentMillis = millis();

  if (currentMillis - lastShiftTime >= flashInterval) {
    // It's time to show 1st digit on 7-segment LED
    Serial.println(bitValue);
    switch(digit){
      case 0:
        displayDigit(2, 2);  // Display '2' on the first 7-segment display    
        digit = 1;
        break;
      case 1:
        displayDigit(3, 1);  // Display '1' on the second 7-segment display    
        digit = 0;
        break;
    }
    // Update last shift time
   //  lastShiftTime = currentMillis;
  }  
}

// Function to display a digit (0-9) on the selected display
void displayDigit(int digit, int display) {
  // Convert the digit (0-9) into a 4-bit BCD representation
  int bcd = getBCD(digit);

  // Set the corresponding A, B, C, D pins for the digit
  digitalWrite(D_pin, (bcd & 0x08) >> 3);  // Bit 3
  digitalWrite(C_pin, (bcd & 0x04) >> 2);  // Bit 2
  digitalWrite(B_pin, (bcd & 0x02) >> 1);  // Bit 1
  digitalWrite(A_pin, (bcd & 0x01));       // Bit 0

  // Control which display to activate
  if (display == 1) {
    digitalWrite(digit1_pin, HIGH);  // Activate digit 1
    digitalWrite(digit2_pin, LOW);   // Deactivate digit 2
  } else if (display == 2) {
    digitalWrite(digit1_pin, LOW);   // Deactivate digit 1
    digitalWrite(digit2_pin, HIGH);  // Activate digit 2
  }
}

// Function to convert a digit (0-9) to BCD
int getBCD(int digit) {
  switch (digit) {
    case 0: return 0b00000000;  // 0
    case 1: return 0b00000001;  // 1
    case 2: return 0b00000010;  // 2
    case 3: return 0b00000011;  // 3
    case 4: return 0b00000100;  // 4
    case 5: return 0b00000101;  // 5
    case 6: return 0b00000110;  // 6
    case 7: return 0b00000111;  // 7
    case 8: return 0b00001000;  // 8
    case 9: return 0b00001001;  // 9
    default: return 0b00000000;  // Blank
  }
}
