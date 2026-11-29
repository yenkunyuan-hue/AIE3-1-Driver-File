#include <Servo.h>
Servo servo;
// ------------------------------------------------------------------ settings-motor
const int RELAY_EXTEND    = 3; 
const int RELAY_RETRACT   = 4; 
const char Motor_Text = 'M';
const unsigned long Moving_Period = 3000;
const String Motor_Response = "MF";
const int Relay_OPEN = LOW;
const int Relay_CLOSE = HIGH;
// its logic is opposite, LOW = 0x0 HIGH = 0x1
const int max_idx = 4;
bool Loop_Finish = false;
int idx = 0;
int counter = 0;
// ------------------------------------------------------------------ settings-lumen
const int LUMEN_PIN = 9;    
const int LUMEN_MIN_US = 1100;          // Lumen off
const int LUMEN_MAX_US = 1900;          // Lumen full
const char Light_Text = 'L';
const String Light_Response = "LF";

// ------------------------------------------------------------------ ettings-others

// ------------------------------------------------------------------ motor
void motorStop() {
  digitalWrite(RELAY_EXTEND,  Relay_CLOSE);
  digitalWrite(RELAY_RETRACT, Relay_CLOSE);
}

void motorStart() {
  if (counter == 0){
    digitalWrite(RELAY_EXTEND, Relay_OPEN);
    digitalWrite(RELAY_RETRACT, Relay_CLOSE);
  }
  else{
    digitalWrite(RELAY_RETRACT, Relay_OPEN);
    digitalWrite(RELAY_EXTEND,  Relay_CLOSE);
  }
}

void motorMovement() {
  motorStart();
  delay(Moving_Period);
  motorStop();
  idx += 1;
  Check_Receive(Motor_Response);
  if (idx > max_idx){
    if (counter == 0){
      idx = 0;
      counter = 1;
    }
    else{
      Loop_Finish = true;
    }
  }
}
// ------------------------------------------------------------------ commands
void Check_Receive(String msg){
  char read = Serial.read();
  while (read != 'R'){
      Serial.println(msg);
      delay(200);
      read = Serial.read();
  }
}

void Check_Status(){
  while (Serial.available()){
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line[0] == 'M'){
      motorMovement();
    }
    if (line[0] == 'L'){
      int intensity = line.substring(1,5).toInt();
      lumen(intensity);
    }
  }

}
void lumen(int signal){
  servo.writeMicroseconds(signal);
  Check_Receive(Light_Response);
}
// ------------------------------------------------------------------ setup / loop
void setup() {
  Serial.begin(9600);
  pinMode(RELAY_EXTEND, OUTPUT);
  pinMode(RELAY_RETRACT, OUTPUT);
  servo.attach(LUMEN_PIN);
  digitalWrite(RELAY_EXTEND, Relay_CLOSE);
  digitalWrite(RELAY_RETRACT, Relay_CLOSE);
  Check_Receive(Motor_Response);
  lumen(LUMEN_MIN_US);
}

void loop() {
  Check_Status();
}