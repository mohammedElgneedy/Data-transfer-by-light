#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// إعداد الشاشة: العنوان عادة 0x27، والمقاس 16x2
LiquidCrystal_I2C lcd(0x27, 16, 2);  

// --- إعدادات المستقبل ---
const int sensorPin = A0; // تأكد إنه بعيد عن A4 و A5
const int threshold = 5; 
const int bitTime = 30;   

unsigned long lastCharTime = 0; 
int cursorCol = 0; // لتتبع مكان الكتابة

void setup() {
  Serial.begin(115200); 
  
  // تشغيل الشاشة
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Laser Chat Ready");
  delay(2000);
  lcd.clear();

  // إعدادات الحساس
  analogReference(INTERNAL);
  pinMode(sensorPin, INPUT);
}

void loop() {
  int val = analogRead(sensorPin);

  // لحظة التقاط إشارة البدء
  if (val > threshold) {
    
    // 1. ميزة مسح الشاشة الذكي:
    // لو عدى أكثر من 2 ثانية من غير استقبال، امسح الشاشة لرسالة جديدة
    if (millis() - lastCharTime > 2000 && lastCharTime != 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      cursorCol = 0;
    }

    // 2. القفز لمنتصف البت الأول
    delay(bitTime + (bitTime / 2)); 
    
    char receivedChar = 0;
    
    // 3. قراءة الـ 8 بت
    for (int i = 0; i < 8; i++) {
      int currentVal = analogRead(sensorPin);
      if (currentVal > threshold) {
        receivedChar |= (1 << i);
      }
      delay(bitTime); 
    }
    
    // 4. الطباعة (على السيريال والشاشة)
    Serial.print(receivedChar);
    
    // الطباعة على الـ LCD
    // لو السطر اتملى (16 حرف)، انزل السطر التاني
    if (cursorCol == 16) {
      lcd.setCursor(0, 1);
    }
    // لو السطر التاني اتملى، ارجع للأول وامسح (أو كمل حسب رغبتك)
    if (cursorCol == 32) {
      lcd.clear();
      lcd.setCursor(0, 0);
      cursorCol = 0;
    }
    
    lcd.print(receivedChar);
    cursorCol++; // حرك المؤشر خطوة
    
    lastCharTime = millis(); 
  }
}