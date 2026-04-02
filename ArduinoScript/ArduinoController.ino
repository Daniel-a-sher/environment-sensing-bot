#include <Arduino.h>

// Define motor pins
#define PWMA 12
#define DIRA1 34
#define DIRA2 35
#define PWMB 8
#define DIRB1 37
#define DIRB2 36
#define PWMC 9
#define DIRC1 43
#define DIRC2 42
#define PWMD 5
#define DIRD1 A4
#define DIRD2 A5

// Motor macros
#define MOTORA_BACKOFF(pwm)    do{digitalWrite(DIRA1,LOW); digitalWrite(DIRA2,HIGH);analogWrite(PWMA,pwm);}while(0)
#define MOTORA_STOP(x)         do{digitalWrite(DIRA1,LOW); digitalWrite(DIRA2,LOW); analogWrite(PWMA,0);}while(0)
#define MOTORA_FORWARD(pwm)    do{digitalWrite(DIRA1,HIGH);digitalWrite(DIRA2,LOW); analogWrite(PWMA,pwm);}while(0)

#define MOTORB_BACKOFF(pwm)    do{digitalWrite(DIRB1,LOW); digitalWrite(DIRB2,HIGH);analogWrite(PWMB,pwm);}while(0)
#define MOTORB_STOP(x)         do{digitalWrite(DIRB1,LOW); digitalWrite(DIRB2,LOW); analogWrite(PWMB,0);}while(0)
#define MOTORB_FORWARD(pwm)    do{digitalWrite(DIRB1,HIGH);digitalWrite(DIRB2,LOW); analogWrite(PWMB,pwm);}while(0)

#define MOTORC_BACKOFF(pwm)    do{digitalWrite(DIRC1,LOW); digitalWrite(DIRC2,HIGH);analogWrite(PWMC,pwm);}while(0)
#define MOTORC_STOP(x)         do{digitalWrite(DIRC1,LOW); digitalWrite(DIRC2,LOW); analogWrite(PWMC,0);}while(0)
#define MOTORC_FORWARD(pwm)    do{digitalWrite(DIRC1,HIGH);digitalWrite(DIRC2,LOW); analogWrite(PWMC,pwm);}while(0)

#define MOTORD_BACKOFF(pwm)    do{digitalWrite(DIRD1,LOW); digitalWrite(DIRD2,HIGH);analogWrite(PWMD,pwm);}while(0)
#define MOTORD_STOP(x)         do{digitalWrite(DIRD1,LOW); digitalWrite(DIRD2,LOW); analogWrite(PWMD,0);}while(0)
#define MOTORD_FORWARD(pwm)    do{digitalWrite(DIRD1,HIGH);digitalWrite(DIRD2,LOW); analogWrite(PWMD,pwm);}while(0)

int Motor_PWM = 300;  // Default motor speed

// Movement functions
void ADVANCE() {
  MOTORA_FORWARD(Motor_PWM);
  MOTORB_BACKOFF(Motor_PWM);
  MOTORC_FORWARD(Motor_PWM);
  MOTORD_BACKOFF(Motor_PWM);
}

void BACK() {
  MOTORA_BACKOFF(Motor_PWM);
  MOTORB_FORWARD(Motor_PWM);
  MOTORC_BACKOFF(Motor_PWM);
  MOTORD_FORWARD(Motor_PWM);
}

void rotate_1() {  // Rotate left (counter-clockwise)
  MOTORA_BACKOFF(Motor_PWM);
  MOTORB_BACKOFF(Motor_PWM);
  MOTORC_BACKOFF(Motor_PWM);
  MOTORD_BACKOFF(Motor_PWM);
}

void rotate_2() {  // Rotate right (clockwise)
  MOTORA_FORWARD(Motor_PWM);
  MOTORB_FORWARD(Motor_PWM);
  MOTORC_FORWARD(Motor_PWM);
  MOTORD_FORWARD(Motor_PWM);
}

void LEFT_2() {  // Strafe left
  MOTORA_BACKOFF(Motor_PWM);
  MOTORB_BACKOFF(Motor_PWM);
  MOTORC_FORWARD(Motor_PWM);
  MOTORD_FORWARD(Motor_PWM);
}

void RIGHT_2() {  // Strafe right
  MOTORA_FORWARD(Motor_PWM);
  MOTORB_FORWARD(Motor_PWM);
  MOTORC_BACKOFF(Motor_PWM);
  MOTORD_BACKOFF(Motor_PWM);
}

void STOP() {
  MOTORA_STOP(0);
  MOTORB_STOP(0);
  MOTORC_STOP(0);
  MOTORD_STOP(0);
}

void setup() {
  Serial.begin(115200);
  
  // Initialize motor pins
  pinMode(PWMA, OUTPUT);
  pinMode(DIRA1, OUTPUT);
  pinMode(DIRA2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(DIRB1, OUTPUT);
  pinMode(DIRB2, OUTPUT);
  pinMode(PWMC, OUTPUT);
  pinMode(DIRC1, OUTPUT);
  pinMode(DIRC2, OUTPUT);
  pinMode(PWMD, OUTPUT);
  pinMode(DIRD1, OUTPUT);
  pinMode(DIRD2, OUTPUT);
  
  STOP();
  Serial.println("Robot Control Ready");
  Serial.println("Commands:");
  Serial.println("F - Forward");
  Serial.println("B - Backward");
  Serial.println("L - Rotate Left");
  Serial.println("R - Rotate Right");
  Serial.println("S - Strafe Left");
  Serial.println("T - Strafe Right");
  Serial.println("X - Stop");
  Serial.println("1-9 - Set speed (1=slowest, 9=fastest)");
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    
    switch(command) {
      case 'F':
      case 'f':
        ADVANCE();
        Serial.println("Moving FORWARD");
        break;
        
      case 'B':
      case 'b':
        BACK();
        Serial.println("Moving BACKWARD");
        break;
        
      case 'L':
      case 'l':
        rotate_1();
        Serial.println("Rotating LEFT");
        break;
        
      case 'R':
      case 'r':
        rotate_2();
        Serial.println("Rotating RIGHT");
        break;
        
      case 'S':
      case 's':
        LEFT_2();
        Serial.println("Strafing LEFT");
        break;
        
      case 'T':
      case 't':
        RIGHT_2();
        Serial.println("Strafing RIGHT");
        break;
        
      case 'X':
      case 'x':
        STOP();
        Serial.println("STOP");
        break;
        
      case '1':
        Motor_PWM = 100;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '2':
        Motor_PWM = 200;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '3':
        Motor_PWM = 300;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '4':
        Motor_PWM = 400;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '5':
        Motor_PWM = 500;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '6':
        Motor_PWM = 600;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '7':
        Motor_PWM = 700;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '8':
        Motor_PWM = 800;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      case '9':
        Motor_PWM = 900;
        Serial.print("Speed set to: ");
        Serial.println(Motor_PWM);
        break;
        
      default:
        // Ignore unknown commands
        break;
    }
  }
}
