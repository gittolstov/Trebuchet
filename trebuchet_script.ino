#include <Servo.h>
#include <math.h>
#include <stdio.h>

Servo servo360; // Сервопривод постоянного вращения (пин 9)
Servo servo180; // Сервопривод ворот (пин 10)
Servo servoLaser; // Сервопривод ворот (пин 10)

const int pinServo360 = 9;
const int pinServo180 = 10;
const int pinServoLaser = 3;
const int pinButton = 2;

// Углы для ворот
const int GATE_OPEN = 40;
const int GATE_CLOSE = 165;

// Настройки для серво на 360 градусов
const int STOP_360 = 90;       // Значение остановки (обычно 90, иногда 88-92)
const long SPEED_360 = 0;     // Скорость вращения (95..180 в одну сторону, 0..85 в другую)
const long TIME_5_TURNS = 3000; // Время в мс, ВОТ ЭТО НУЖНО ОТКАЛИБРОВАТЬ !!!ч
const double height = 55.0;
const double adjustmentAngle = -10;

const double a2= -0.000195202;
const double b1= 0.232713417;
const double c0= -12.19459128;


int global_loop_flag = 1;


int shoot_length = 400;
const int shoot_max = 410;
const int shoot_min = 100;
short step_direction = 10;


unsigned long startTime = 0;


void shoot(int length) {
  Serial.print(length);
  Serial.print("\n target acquired\n");
  setLaser(length);
  // 1. Быстро закрываем ворота (поворот в положение 90)
  servo180.write(GATE_CLOSE);
  delay(600); // Ждем, пока ворота физически закроются

  // 2. Серво на 360 делает 5 поворотов
  servo360.write(SPEED_360);
  delay((unsigned long int) (1000 * (a2 * length * length + b1 * length + c0)));
  servo360.write(STOP_360);
  delay(500);

  // 3. Быстро открываем ворота обратно (поворот в положение 180)
  servo180.write(GATE_OPEN);
  delay(600); // Ждем, пока ворота физически откроются

  // Ждем отпускания кнопки, чтобы цикл не повторился случайно
  while (digitalRead(pinButton) == LOW) {
      delay(10);
  }
}


void setLaser(int length) {
  servoLaser.write(0);
  delay(200);
  servoLaser.write((int) (180 / M_PI * atan( ((double) length + 10.0) / height) + adjustmentAngle));
  Serial.print(length);
  Serial.print(" ");
  Serial.print((int) (180 / M_PI * atan( ((double) length + 10.0) / height) + adjustmentAngle));
  Serial.print("\n length set\n");
}


void setup() {
  // Настраиваем кнопку со встроенным подтягивающим резистором
  pinMode(pinButton, INPUT_PULLUP);

  // Подключаем сервоприводы
  servo360.attach(pinServo360);
  servo180.attach(pinServo180);
  servoLaser.attach(pinServoLaser);

  // При инициализации серво на 360 молчит, а ворота открываются
  servo360.write(STOP_360);
  servo180.write(GATE_OPEN);
  delay(100); // Пауза для завершения поворота ворот
  Serial.begin(9600);
  setLaser(shoot_length);
  //servoLaser.write(0);
}


void loop() {
  if (digitalRead(pinButton) != LOW) {
    shoot(shoot_length);
  }

  // 2. Логика движения сервопривода без delay()
  
  if (millis() - startTime >= 2000) { // Ждем, например, 1 секунду
    // Движение завершено, меняем состояние
    startTime = millis();
    if (shoot_length + (int) step_direction <= shoot_max && shoot_length + (int) step_direction >= shoot_min) {
      shoot_length += step_direction;
    } else {
      step_direction = -step_direction;
      servoLaser.write(-20);
    }
    setLaser(shoot_length);
  }
  delay(10);
}


/*void loop() {
  if (global_loop_flag) {
    delay(1000);
    global_loop_flag = 0;
  }
  //while(digitalRead(pinButton) == LOW);
  // Ждем нажатия кнопки (при INPUT_PULLUP нажатие дает LOW)
  if (digitalRead(pinButton) == LOW) {
    delay(50); // Защита от дребезга контактов
    if (digitalRead(pinButton) != LOW) {
      shoot(shoot_length);
    }
  } 
}*/
