#include <Servo.h>

// Motors
int L1=2, L2=3, L3=4, L4=5;
int R1=6, R2=7, R3=8, R4=9;

// Servos
Servo servoY;
Servo fireServo;

int posY = 90;

void setup() {
  Serial.begin(115200);

  pinMode(L1,OUTPUT); pinMode(L2,OUTPUT);
  pinMode(L3,OUTPUT); pinMode(L4,OUTPUT);
  pinMode(R1,OUTPUT); pinMode(R2,OUTPUT);
  pinMode(R3,OUTPUT); pinMode(R4,OUTPUT);

  servoY.attach(10);
  fireServo.attach(11);

  servoY.write(posY);
  fireServo.write(90);
}

void loop() {

  if (Serial.available()) {

    String data = Serial.readStringUntil('\n');

    int x,y,ay,fire;
    sscanf(data.c_str(), "%d,%d,%d,%d", &x,&y,&ay,&fire);

    drive(y,x);

    // SERVO MODE (up/down)
    if (ay > 20) posY++;
    else if (ay < -20) posY--;

    posY = constrain(posY,0,180);
    servoY.write(posY);

    // FIRE
    if(fire){
      fireServo.write(0);
      delay(200);
      fireServo.write(90);
    }
  }
}

void drive(int x,int y){
  int left = y + x;
  int right = y - x;

  left = constrain(left,-100,100);
  right = constrain(right,-100,100);

  setMotor(left,L1,L2);
  setMotor(left,L3,L4);
  setMotor(right,R1,R2);
  setMotor(right,R3,R4);
}

void setMotor(int sp,int IN1,int IN2){
  if(sp>20){
    digitalWrite(IN1,HIGH);
    digitalWrite(IN2,LOW);
  }
  else if(sp<-20){
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,HIGH);
  }
  else{
    digitalWrite(IN1,LOW);
    digitalWrite(IN2,LOW);
  }
}