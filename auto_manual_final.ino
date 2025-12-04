#include <Servo.h>

#define Flame_sensor_left 13
#define Flame_sensor_right 12
#define Flame_sensor_center 11

#define Motor_Rf 5
#define Motor_Rb 6
#define Motor_Lf 10
#define Motor_Lb 9

#define Servo_pin 3

#define Relay_pin 7

Servo waterServo;

bool fireInProgress = false;

String direction;

bool manualMode = true;


#define Mode_switch_pin 8

//#define Fire_detected_threshold 800

void setup(){
    Serial.begin(9600);
    
    pinMode(Motor_Rf, OUTPUT);
    pinMode(Motor_Rb, OUTPUT);
    pinMode(Motor_Lf, OUTPUT);
    pinMode(Motor_Lb, OUTPUT);

    pinMode(Flame_sensor_left, INPUT);
    pinMode(Flame_sensor_right, INPUT);
    pinMode(Flame_sensor_center, INPUT);

    //////////
    waterServo.attach(Servo_pin);
    waterServo.write(70);

    /////////
    pinMode(Relay_pin,OUTPUT);
    digitalWrite(Relay_pin,HIGH);

    //////
    pinMode(Mode_switch_pin, INPUT_PULLUP);

    Serial.println("Fire Fighting Robot Initialized");
}


void loop(){

  manualMode = !digitalRead(Mode_switch_pin); 

  if(manualMode == false){
    int flameLeft = digitalRead(Flame_sensor_left);
    int flameRight = digitalRead(Flame_sensor_right);
    int flameCenter = digitalRead(Flame_sensor_center);


    if(flameCenter == LOW){
        Serial.println("Fire Detected at Center");
        
        if(fireInProgress == false){
          moveForward();
        }

        direction = "Center";

        stopAndExtinguish();
        delay(1000);
    }
    else if(flameLeft == LOW){
        Serial.println("Fire detected at left");
        turnLeft();

        direction = "Left"; 

        stopAndExtinguish();
        delay(1000);
    }
    else if(flameRight == LOW){
        Serial.println("Fire detected at right");
        turnRight();

        direction = "Right";

        stopAndExtinguish();
        delay(1000);
    }
    else{
        Serial.println("No fire detected");
        stopMotors();
        deactivateWaterPump();
        direction ="";
        fireInProgress = false;       
    }

    if(flameCenter == LOW || flameLeft == LOW || flameRight == LOW ){
      fireInProgress = true;
    }

    delay(400);
  }
  else if(manualMode == true){
    if (Serial.available() > 0) {
      char data = Serial.read();
      if (data == 'F'){
        digitalWrite(Motor_Rf, HIGH);
        digitalWrite(Motor_Rb, LOW);
        digitalWrite(Motor_Lf, HIGH);
        digitalWrite(Motor_Lb, LOW);
      }
      else if(data == 'B'){
        digitalWrite(Motor_Rf, LOW);
        digitalWrite(Motor_Rb, HIGH);
        digitalWrite(Motor_Lf, LOW);
        digitalWrite(Motor_Lb, HIGH);

      }
      else if(data == 'R'){
        digitalWrite(Motor_Rf, LOW);
        digitalWrite(Motor_Rb, HIGH);
        digitalWrite(Motor_Lf, HIGH);
        digitalWrite(Motor_Lb, LOW);
      }
      else if(data == 'L'){
        digitalWrite(Motor_Rf, HIGH);
        digitalWrite(Motor_Rb, LOW);
        digitalWrite(Motor_Lf, LOW);
        digitalWrite(Motor_Lb, HIGH);
      }
      else if(data == 'S'){
        digitalWrite(Motor_Rf, LOW);
        digitalWrite(Motor_Rb, LOW);
        digitalWrite(Motor_Lf, LOW);
        digitalWrite(Motor_Lb, LOW);
      }
      else if(data == 'X'){
        stopMotors();
        activateWaterPump();
      }
      else if(data == 'x'){
        deactivateWaterPump();
      }
    }
  }

    

}


void moveForward() {
  digitalWrite(Motor_Rf, HIGH);
  digitalWrite(Motor_Rb, LOW);
  digitalWrite(Motor_Lf, HIGH);
  digitalWrite(Motor_Lb, LOW);

  delay(300);  

  stopMotors();
}

void turnLeft() {
  digitalWrite(Motor_Rf, HIGH);
  digitalWrite(Motor_Rb, LOW);
  digitalWrite(Motor_Lf, LOW);
  digitalWrite(Motor_Lb, HIGH);
  delay(250);  
  stopMotors();
}

void turnRight() {
  digitalWrite(Motor_Rf, LOW);
  digitalWrite(Motor_Rb, HIGH);
  digitalWrite(Motor_Lf, HIGH);
  digitalWrite(Motor_Lb, LOW);
  delay(250);  
  stopMotors();
}

void stopMotors() {
  digitalWrite(Motor_Rf, LOW);
  digitalWrite(Motor_Rb, LOW);
  digitalWrite(Motor_Lf, LOW);
  digitalWrite(Motor_Lb, LOW);
}


void stopAndExtinguish(){
  stopMotors();
  activateWaterPump();
}



void activateWaterPump(){
  Serial.println("Activating Water Pump");
  digitalWrite(Relay_pin,LOW);
/*
  if(direction == "Center"){
    waterServo.write(90);
  }
  else if(direction == "Left"){
    waterServo.write(45);
  }
  else if(direction == "Right"){
    waterServo.write(135);
  }
*/


  for(int pos=30;pos<=120; pos+=5){
    waterServo.write(pos);
    delay(100);
  }

  for(int pos=110; pos>=40; pos-=5){ 
    waterServo.write(pos);
    delay(100);
  }

  delay(2000);
  deactivateWaterPump();

}


void deactivateWaterPump(){
  Serial.println("Deactivating Water Pump");
  digitalWrite(Relay_pin,HIGH);
  waterServo.write(70);
}







