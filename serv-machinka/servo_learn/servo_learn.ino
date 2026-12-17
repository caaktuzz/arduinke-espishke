

#define SERVO_PIN 3
#define POT_PIN 0
char space = " ";

void setup() {
    pinMode(SERVO_PIN, OUTPUT);
    Serial.begin(9600);
}

void loop() {
    int pulse = map(analogRead(POT_PIN), 0, 1023, 500, 2500); // преобразование диазона 0-1023 в 500-2500 

    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulse); // частота передачи сигнала
    digitalWrite(SERVO_PIN, LOW);
    
    Serial.println(analogRead(POT_PIN)+String+pulse); // мониторинг
    
    delay(20);  // 50 Hz / общая частота
}







/*
#include <Servo.h>
Servo myservo;

#define serv 3
#define button 2
uint8_t pressNum = 0;

void setup() {
  Serial.begin(9600);
  myservo.attach(serv);           // "подключить" с указанием пина
  myservo.attach(serv, int min, int max); // "подключить" с указанием пина и мин. макс. сигнала
  pinMode(button, INPUT_PULLUP);
}

void loop() {
  myservo.write(30);             // повернуть на угол в градусах
  delay(1000);
  myservo.write(-30);
  delay(1000);

  //myservo.detach();            // отключитьs
  
  bool btnStatus = digitalRead(button); 
  //Serial.println(pressNum);

  if (btnStatus == false) {
    pressNum++;
    if(pressNum > 2) pressNum = 0;
  }
}

*/
