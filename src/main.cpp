#include <Arduino.h>
#include <Servo.h>

#define echoPin 7 // Зелений дріт
#define trigPin 8 // Фіолетовий дріт

Servo servo;

long duration;
int distance;

unsigned long last_serial_time = 0;

// Змінна-прапорець: пам'ятає, у якому положенні зараз сервомотор
bool isOpen = false;

// Функція для плавного повороту серво без стрибків струму
void moveServoSmooth(int fromAngle, int toAngle)
{
  servo.attach(6); // Вмикаємо керування серво

  if (fromAngle < toAngle)
  {
    for (int pos = fromAngle; pos <= toAngle; pos++)
    {
      servo.write(pos);
      delay(8); // регулює швидкість (чим більше число, тим плавніше)
    }
  }
  else
  {
    for (int pos = fromAngle; pos >= toAngle; pos--)
    {
      servo.write(pos);
      delay(8);
    }
  }

  delay(100);
  servo.detach(); // Вимикаємо утримання, щоб мотор не гудів і не рухався!
}

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  Serial.println("HC-SR04 + Servo Control Started");

  // Старт у положенні 0°
  servo.attach(6);
  servo.write(0);
  delay(300);
  servo.detach();
}

void loop()
{
  // 1. Вимірюємо відстань
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    if (millis() - last_serial_time >= 1000)
    {
      last_serial_time = millis();
      Serial.println("No Echo Signal!");
    }
  }
  else
  {
    distance = duration * 0.034 / 2;

    // Вивід відстані раз на 500 мс
    if (millis() - last_serial_time >= 500)
    {
      last_serial_time = millis();
      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");
    }

    // 2. Логіка керування сервомотором
    if (distance < 15 && !isOpen)
    {
      // Відстань МЕНШЕ 15 см І серво ще НЕ відкрите -> Повертаємо в 180°
      Serial.println("-> Hand detected! Moving to 180 deg...");
      moveServoSmooth(0, 180);
      isOpen = true; // Запам'ятовуємо, що мотор відкритий
    }
    else if (distance >= 15 && isOpen)
    {
      // Відстань 15 см АБО БІЛЬШЕ І серво БУЛО відкрите -> Повертаємо назад у 0°
      Serial.println("-> Object away! Moving back to 0 deg...");
      moveServoSmooth(180, 0);
      isOpen = false; // Запам'ятовуємо, що мотор повернувся в 0°
    }
    // Якщо distance >= 15 і isOpen == false, програма НЕ робить НІЧОГО — мотор стоїть нерухомо!
  }

  delay(100);
}