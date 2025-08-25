#include <Servo.h>
#include <Adafruit_LiquidCrystal.h>

Servo servo;
Adafruit_LiquidCrystal lcd(0);

int angle = 90;

void setup()
{
  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.setBacklight(1);

  pinMode(INPUT, A0);
  pinMode(INPUT, A1);
  
  servo.attach(6);
  servo.write(angle);
  
  lcd.print("Angle: ");
  printAngle();
}

void printAngle()
{
  lcd.setCursor(7, 0);
  lcd.print("   ");
  lcd.setCursor(7, 0);
  lcd.print(angle - 90);
}

void loop()
{
  int higher = analogRead(A0);
  int lower = analogRead(A1);

  Serial.print("Higher: ");
  Serial.println(higher);
  
  Serial.print("Lower: ");
  Serial.println(lower);
  
  Serial.print("Angle: ");
  Serial.println(angle);
  
  if (abs(higher - lower) < 10)
  {
    delay(1000);
    return;
  }

  if (higher > lower)
  {
    servo.write(++angle);
    printAngle();
    delay(80);
  }
  else if (higher < lower)
  {
    servo.write(--angle);
    printAngle();
    delay(80);
  }
}