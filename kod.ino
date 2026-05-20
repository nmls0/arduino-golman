#include <Servo.h>

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "DFRobotDFPlayerMini.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

//SoftwareSerial mySoftwareSerial(10, 11);
DFRobotDFPlayerMini myDFPlayer;

Servo mara;

const int trigPin = 44;
const int echoPin = 46;

const int xPin = A0;  

int counter = 0;

void setup()
{
  pinMode(xPin, INPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  lcd.init();         
  lcd.backlight();

  mara.attach(24);

  Serial.begin(9600);

  Serial1.begin(9600);
  myDFPlayer.begin(Serial1);

  myDFPlayer.volume(15);
}
//Arduino Mega:
int num = 0;

void loop()
{
  int xRead = analogRead(xPin);        

  int angle = map(xRead, 0, 1023, 180, 0);  

  mara.write(angle);
  //delay(50);

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  double duration = pulseIn(echoPin, HIGH);
  double distance = duration * 0.034/2;

  if(distance < 10)
  {
    myDFPlayer.play(1);

    counter++;

    lcd.clear();
    lcd.setCursor(4, 0);
    lcd.print("GOOOL!!!");

    delay(7000);
  }
  if(counter > 9)
    counter = 0;
 
  lcd.setCursor(1, 0);
  lcd.print("Broj golova:");
  lcd.setCursor(14, 0);
  lcd.print(counter);
}
 //Arduino UNO:
int led1 = 22;
int led2 = 24;

int foto = A0;

int granica = 600;

void setup() {
pinMode(led1, OUTPUT);
pinMode(led2, OUTPUT);

Serial.begin(9600);
}

void loop() {

int vrijednost = analogRead(foto);

Serial.println(vrijednost);

if (vrijednost > granica) {
digitalWrite(led1, HIGH);
digitalWrite(led2, HIGH);
}
else {
digitalWrite(led1, LOW);
digitalWrite(led2, LOW);
}

delay(100);
}
