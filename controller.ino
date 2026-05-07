int joyX = A0;
int joyY = A1;

int fireBtn = 7;   // joystick button
int modeBtn = 8;   // separate button

void setup() {
  Serial.begin(115200);
  pinMode(fireBtn, INPUT_PULLUP);
  pinMode(modeBtn, INPUT_PULLUP);
}

void loop() {
  int x = analogRead(joyX);
  int y = analogRead(joyY);

  int fire = digitalRead(fireBtn);
  int mode = digitalRead(modeBtn);

  Serial.print(x); Serial.print(",");
  Serial.print(y); Serial.print(",");
  Serial.print(fire); Serial.print(",");
  Serial.println(mode);

  delay(50);
}