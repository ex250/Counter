// Define the 74LS46 control pins (A, B, C, D)
#define DATA_PIN   2  // Pin connected to QH (Serial Out)
#define LATCH_PIN  3  // Pin connected to SH/LD'/PL' (Latch)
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
unsigned int button = 0;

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
        digitalWrite(LATCH_PIN, LOW);  // PL' enable parallel loading
        state = 1;
        break;
      case 1:
        digitalWrite(LATCH_PIN, HIGH);  // fix data into registers 
        state = 2;
        break;
      case 2:
	digitalWrite(CLOCK_PIN, HIGH); // clocking by a low-to-high transition
        bitValue = digitalRead(DATA_PIN);  //  button 1
	value = bitValue;
	if (bitValue) button = 1;
        state = 3;
        break;
      case 3:
	digitalWrite(CLOCK_PIN, LOW); //  button 2
	state = 4;
	break;
      case 4:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // 3
	value |= (bitValue << 1);
        state = 5;
	if (bitValue) button = 2;
        break;
      case 5:
	digitalWrite(CLOCK_PIN, LOW);
        state = 6;
        break;
      case 6:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // 4
	value |= (bitValue << 2);
        state = 7;
	if (bitValue) button = 3;
        break;
      case 7:
	digitalWrite(CLOCK_PIN, LOW);
        state = 8;
        break;
      case 8:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // 5
	value |= (bitValue << 3);
        state = 9;
	if (bitValue) button = 4;
        break;
      case 9:
	digitalWrite(CLOCK_PIN, LOW);
        state = 10;
        break;
      case 10:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // 6
	value |= (bitValue << 4);
        state = 11;
	if (bitValue) button = 5;
        break;
      case 11:
	digitalWrite(CLOCK_PIN, LOW);
        state = 12;
        break;
      case 12:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  //  7
	value |= (bitValue << 5);
        state = 13;
	if (bitValue) button = 6;
        break;
      case 13:
	digitalWrite(CLOCK_PIN, LOW);
        state = 14;
        break;
      case 14:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  //  8
	value |= (bitValue << 6);
        state = 15;
	if (bitValue) button = 7;
        break;
      case 15:
	digitalWrite(CLOCK_PIN, LOW);
        state = 16;
        break;
      case 16:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 1 button 9
	value |= (bitValue << 7);
        state = 17;
	if (bitValue) button = 8;
        break;
      case 17:
	digitalWrite(CLOCK_PIN, LOW);
        state = 18;
        break;
      case 18:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 2 button 10
	value |= (bitValue << 8);
        state = 19;
	if (bitValue) button = 9;
        break;
      case 19:
	digitalWrite(CLOCK_PIN, LOW);
        state = 20;
        break;
      case 20:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 3 button 11
	value |= (bitValue << 8);
        state = 21;
	if (bitValue) button = 10;
        break;
      case 21:
	digitalWrite(CLOCK_PIN, LOW);
        state = 22;
        break;
      case 22:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 4 button 12
	value |= (bitValue << 8);
        state = 23;
	if (bitValue) button = 11;
        break;
      case 23:
	digitalWrite(CLOCK_PIN, LOW);
        state = 24;
        break;
      case 24:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 5 button 13
	value |= (bitValue << 8);
        state = 25;
	if (bitValue) button = 12;
        break;
      case 25:
	digitalWrite(CLOCK_PIN, LOW);
        state = 26;
        break;
      case 26:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 6 button 14
	value |= (bitValue << 8);
        state = 27;
	if (bitValue) button = 13;
        break;
      case 27:
	digitalWrite(CLOCK_PIN, LOW);
        state = 28;
        break;
      case 28:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 7 button 15
	value |= (bitValue << 8);
        state = 29;
	if (bitValue) button = 14;
        break;
      case 29:
	digitalWrite(CLOCK_PIN, LOW);
        state = 30;
        break;
      case 30:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // second byte 8 button 16
	value |= (bitValue << 8);
        state = 31;
	if (bitValue) button = 15;
        break;
      case 31:
	digitalWrite(CLOCK_PIN, LOW);
        state = 32;
        break;
      case 32:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 1 button 17 
	value |= (bitValue << 8);
        state = 33;
	if (bitValue) button = 16;
        break;
      case 33:
	digitalWrite(CLOCK_PIN, LOW);
        state = 34;
        break;
      case 34:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 2 button 18 
	value |= (bitValue << 8);
        state = 35;
	if (bitValue) button = 17;
        break;
      case 35:
	digitalWrite(CLOCK_PIN, LOW);
        state = 36;
        break;
      case 36:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 3 button 19
	value |= (bitValue << 8);
        state = 37;
	if (bitValue) button = 18;
        break;
      case 37:
	digitalWrite(CLOCK_PIN, LOW);
        state = 38;
        break;
      case 38:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 4 button 20
	value |= (bitValue << 8);
        state = 39;
	if (bitValue) button = 19;
        break;
      case 39:
	digitalWrite(CLOCK_PIN, LOW);
        state = 40;
        break;
      case 40:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 5 button 21
	value |= (bitValue << 8);
        state = 41;
	if (bitValue) button = 20;
        break;
      case 41:
	digitalWrite(CLOCK_PIN, LOW);
        state = 42;
        break;
      case 42:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 6 button 22 
	value |= (bitValue << 8);
        state = 43;
	if (bitValue) button = 21;
        break;
      case 43:
	digitalWrite(CLOCK_PIN, LOW);
        state = 44;
        break;
      case 44:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 7 button 23
	value |= (bitValue << 8);
        state = 45;
	if (bitValue) button = 22;
        break;
      case 45:
	digitalWrite(CLOCK_PIN, LOW);
        state = 46;
        break;
      case 46:
	digitalWrite(CLOCK_PIN, HIGH);
        bitValue = digitalRead(DATA_PIN);  // third byte 8 button 24
	value |= (bitValue << 8);
        state = 47;
	if (bitValue) button = 23;
        break;
      case 47:
	digitalWrite(CLOCK_PIN, LOW);
        state = 0;
	button = 0;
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
        displayDigit(button/10, 2);  // Display '2' on the first 7-segment display    
        digit = 1;
        break;
      case 1:
        displayDigit(button%10, 1);  // Display '1' on the second 7-segment display    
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
