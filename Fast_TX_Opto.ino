// --- المرسل (سرعة 30ms - المتوازنة) ---
const int laserPin = 11;

// السرعة 30 مللي ثانية (أسرع من مورس بكتير، بس أبطأ من السرعة الجنونية)
const int bitTime = 30; 

void setup() {
  pinMode(laserPin, OUTPUT);
}

void loop() {
  // نجرب جملة طويلة شوية
  char msg[] = "Horus University"; 
  
  for (int i = 0; msg[i] != '\0'; i++) {
    sendByte(msg[i]);
  }
  
  delay(2000); 
}

void sendByte(char c) {
  // Start Bit
  digitalWrite(laserPin, HIGH); 
  delay(bitTime);

  // 8 Data Bits
  for (int i = 0; i < 8; i++) {
    if ( (c >> i) & 1 ) digitalWrite(laserPin, HIGH);
    else digitalWrite(laserPin, LOW);
    delay(bitTime);
  }

  // Stop Bit
  digitalWrite(laserPin, LOW);
  delay(bitTime); 
}