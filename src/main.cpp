// تعريف دبابيس المكونات (Pin Definitions)
#include <Arduino.h>
const int PIR_PIN = 27;
const int BUZZER_PIN = 26;
const int LED_PIN = 25;
const int BUTTON_PIN = 14;

// متغيرات التحكم في حالة النظام
bool isArmed = false;         // حالة النظام (مفعل أم معطل)
bool lastButtonState = HIGH;  // الحالة السابقة للزر

void setup() {
  // إعداد النوافذ التسلسلية للمراقبة
  Serial.begin(115200);
  
  // إعداد وضعية الدبابيس
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  // استخدام INPUT_PULLUP لتفعيل المقاومة الداخلية للزر
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // طباعة الحالة الابتدائية للنظام
  Serial.println("--- System Initialized ---");
  Serial.println("System Status: DISARMED");
}

void loop() {
  // 1. قراءة حالة الزر للتحكم في تفعيل/تعطيل النظام (Arm/Disarm)
  bool currentButtonState = digitalRead(BUTTON_PIN);
  
  // التحقق من الضغط على الزر (انتقال الحالة من HIGH إلى LOW)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    delay(50); // إزالة الارتداد الميكانيكي للزر (Debounce)
    isArmed = !isArmed; // عكس حالة النظام
    
    // طباعة حالة النظام الجديدة في الـ Serial Monitor
    if (isArmed) {
      Serial.println("System Status: ARMED");
    } else {
      Serial.println("System Status: DISARMED");
      // التأكد من إطفاء التنبيهات عند تعطيل النظام
      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
    }
  }
  lastButtonState = currentButtonState;

  // 2. التحقق من الحركة في حال كان النظام مفعلاً (Armed)
  if (isArmed) {
    bool motionDetected = digitalRead(PIR_PIN);
    
    if (motionDetected == HIGH) {
      Serial.println("WARNING: Motion Detected! Triggering Alarm...");
      
      // تشغيل الـ LED والبوق لمدة 5 ثوانٍ
      digitalWrite(LED_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);
      delay(5000); 
      
      // إيقاف التنبيه
      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("Alarm stopped. Waiting for motion to end...");
      
      // الانتظار حتى تنتهي الحركة تماماً
      while (digitalRead(PIR_PIN) == HIGH) {
        delay(100); 
      }
      
      // إضافة ثانيتين تأخير بعد انتهاء الحركة كما هو مطلوب
      Serial.println("Motion ended. 2-second cooldown active.");
      delay(2000);
      Serial.println("System Ready and Monitoring...");
    }
  }
  
  delay(20); // تأخير بسيط لاستقرار المحاكاة
}