
uint64_t timeStamp[] = {0,0,0,0,0,0};

const uint8_t PIN[4] = {4, 5, 6, 7};
// {4, 6, 5, 7}

// Последовательность строго для 28BYJ-48 + ULN2003
const uint8_t standartStep[4][4] = {
  {1, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 1},
  {1, 0, 0, 1}
};

#define SERVO_PIN 9
uint16_t serv_pos = 1000;

#define vr_x A0
#define vr_y A1
#define sw 8

int16_t vr_x_data = 0;
int16_t vr_y_data = 0;
int8_t sw_data = 0;

int8_t crd = 0;


void j_data() {
  vr_x_data = map(analogRead(vr_x), 0, 1023, -100, 100);
  vr_y_data = map(analogRead(vr_y), 0, 1023, -100, 100);
  sw_data = digitalRead(sw);

  if(vr_x_data > 50 && vr_y_data < 50) crd = 1;  // вперёд по оси х
  if(vr_x_data < -50 && vr_y_data < 50) crd = -1;  // назад по оси х

  if(vr_x_data < 50 && vr_y_data > 50) crd = 2;  // вперёд по оси у
  if(vr_x_data < 50 && vr_y_data < -50) crd = -2;  // назад по оси у

  if(vr_x_data > 50 && vr_y_data > 50) crd = 3;  // вперёд по диагонали х y
  if(vr_x_data < -50 && vr_y_data < -50) crd = -3;  // назад по дагонали x y

  if(vr_x_data > 50 && vr_y_data < -50) crd = 4;  // вперёд по диагонали -y -x
  if(vr_x_data < -50 && vr_y_data > 50) crd = -4;  // назад по диагонали -y -x

  if(vr_x_data < 50 && vr_y_data < 50 && vr_x_data > -50 && vr_y_data > -50) crd = 0;  // нейтральное положение
   
}


void setup() {
  for (uint8_t i = 0; i < 4; i++) pinMode(PIN[i], OUTPUT);

  Serial.begin(9600);
  pinMode(sw, INPUT_PULLUP); 

  timeStamp[0] = millis();
}



bool serv_machine(int pulse) {
    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulse); // частота передачи сигнала
    digitalWrite(SERVO_PIN, LOW);
    
    //Serial.println(analogRead(POT_PIN)+String(" ")+pulse); // мониторинг
    
    delay(20);  // 50 Hz / общая частота
}


void StepMotorMove(bool side, int stepDelay) {
  
  for (uint8_t cycle = 0; cycle < 20; cycle++) {
    for (uint8_t i = 0; i < 8; i++) {
      int step = (side == true) ? i : (7 - i);
      for (uint8_t pin = 0; pin < 4; pin++) {
        digitalWrite(PIN[pin], standartStep[step][pin]);
      }
      delayMicroseconds(stepDelay); // 10 мс — надёжная скорость для старта
    }
  }
}

// Полное отключение обмоток — убирает треск и нагрев в простое
bool motorStatus = true;
void stopMotor() {
  motorStatus = !motorStatus;
  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(PIN[i], LOW);
  }
}



void loop() {

  j_data();
  Serial.println(String(motorStatus)+"  vr_x: "+String(vr_x_data)+" vr_y: "+String(vr_y_data)+" sw: "+String(sw_data)+"    crd: "+String(crd));


  serv_machine(serv_pos);
  if (crd == 2) serv_pos += 5;
  if (crd == -2) serv_pos -= 5;
 
  if (crd == 3 && motorStatus == true) StepMotorMove(true, 2500);
  if (crd == -3 && motorStatus == true) StepMotorMove(false, 2500);

  if(sw_data == 0 && millis() - timeStamp[0] >= 500) {
    stopMotor();
    timeStamp[0] = millis();
  }
 
}




/*
// средние два пина меняем местами!
#define DRV_PIN_1 4
#define DRV_PIN_2 5
#define DRV_PIN_3 6
#define DRV_PIN_4 7

void _write4(bool p0, bool p1, bool p2, bool p3) {
    digitalWrite(DRV_PIN_1, p0);
    digitalWrite(DRV_PIN_2, p1);
    digitalWrite(DRV_PIN_3, p2);
    digitalWrite(DRV_PIN_4, p3);
}

// сделать шаг в направлении (0 или 1)
void step(bool dir) {
    static uint8_t curstep;
    dir ? ++curstep : --curstep;

    switch (curstep & 0b11) {
        case 0: _write4(1, 0, 1, 0); break;
        case 1: _write4(0, 1, 1, 0); break;
        case 2: _write4(0, 1, 0, 1); break;
        case 3: _write4(1, 0, 0, 1); break;
    }
}

void setup() {
    pinMode(DRV_PIN_1, OUTPUT);
    pinMode(DRV_PIN_2, OUTPUT);
    pinMode(DRV_PIN_3, OUTPUT);
    pinMode(DRV_PIN_4, OUTPUT);
}

void loop() {
    // 500 шагов в одну сторону
    int steps = 500;
    while (steps--) {
        step(0);
        delay(5);
    }

    // 1000 шагов в обратную
    steps = 1000;
    while (steps--) {
        step(1);
        delay(5);
    }
}
*/
