#include <SoftwareSerial.h>
SoftwareSerial BT(2, 3);
int ENA= 5;
int IN1 = 6;
int IN2 = 7;
int IN3 = 8;
int IN4 = 9;
int ENB = 10;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  BT.begin(9600);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  stopMotor();
  Serial.println("Bluetooth Ready...");

}
// Function to stop motor
void stopMotor(){
  Serial.println("Stopping Motors: ");
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
// Function to move backward
void moveBackward(){
  Serial.println("Moving Backward: ");
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(2000);
  stopMotor();
}
// Function to move forward
void moveForward(){
  Serial.println("Moving Forward: ");
  analogWrite(ENA, 150 );
  analogWrite(ENB, 150);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(2000);
  stopMotor();
}
// Function to move left
void turnLeft(){
  Serial.println("Turning Left: ");
  analogWrite(ENA, 80);
  analogWrite(ENB, 80);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  delay(1000);
  stopMotor();
}
// Function to move right
void turnRight(){
  Serial.println("Turning Right:");
  analogWrite(ENA, 80);
  analogWrite(ENB, 80);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  delay(1000);
  stopMotor();
}

void loop() {
  // put your main code here, to run repeatedly:
  if(BT.available()){
    String command = BT.readString();
    command.trim();
    command.toLowerCase();
    Serial.print("Received: ");
    Serial.println(command);
    if (command == "forward"){
      moveForward();
    }
    else if(command == "backward"){
      moveBackward();
    }
    else if(command== "left"){
      turnLeft();
    }else if (command == "right"){
      turnRight();
    }else if(command == "stop"){
      stopMotor();
    }else{
      Serial.println("Invalid Command");
    }
  }

}

