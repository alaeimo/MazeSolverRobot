#include "Servo.h"
Servo servo;
const int servoPin = 3;
const int trigPin = 5;
const int echoPin = 6;

// defines variables
int front_distance = 0; 
int left_distance = 0; 
int right_distance = 0;
long duration;
int threshold = 25;
int *p;
int delay_time = 200;
//Motor A
const int inputPin1  = 8;    // Pin 15 of L293D IC
const int inputPin2  = 9;    // Pin 10 of L293D IC
//Motor B
const int inputPin3  = 12;   // Pin  7 of L293D IC
const int inputPin4  = 13;   // Pin  2 of L293D IC
int start = 0;
void setup() {
  servo.attach(servoPin);
  pinMode(trigPin, OUTPUT); // Sets the trigPin as an Output
  pinMode(echoPin, INPUT); // Sets the echoPin as an Input
  Serial.begin(9600); // Starts the serial communication
  pinMode(inputPin1, OUTPUT);
  pinMode(inputPin2, OUTPUT);
  pinMode(inputPin3, OUTPUT);
  pinMode(inputPin4, OUTPUT); 
//  move_Right(400);
//  Stop();
  
}

void loop() {
  
  for(int i=180;i>=0;i--){
      servo.write(i);
      delay(5);
    }
    
    for(int i=0;i<180;i++){
        servo.write(i);
        delay(5);
        if(i==0){
          delay(10);
          right_distance = get_Distance(0);
        }  
        if(i==80){
            delay(10);
            front_distance = get_Distance(80);
        }
        if(i==170){
            delay(10);
            left_distance= get_Distance(170); 
        }        
     }
   /*  servo.write(90);
     delay(10);
     int new_front_distance = 0;
     while(front_distance-new_front_distance >threshold){
        move_Forward(delay_time);
        new_front_distance = get_Distance(90);
     }
*/
     decide(front_distance,right_distance,left_distance);


}


char decide(int front_distance,int right_distance,int left_distance){
     //Left-Hand Rule
     if(front_distance>threshold && right_distance>threshold && left_distance > threshold)//Cross
     {    move_forward_(front_distance,20);
          move_Left(250); 
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else if(front_distance<threshold && right_distance>threshold && left_distance > threshold)//T
     {   if(front_distance>15)
            move_forward_(front_distance,15);
          move_Left(250); 
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else if(front_distance<threshold && right_distance>threshold && left_distance< threshold)//Right Only
     {    if(front_distance>15)
            move_forward_(front_distance,15);
          move_Right(delay_time);      
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else if(front_distance<threshold && right_distance<threshold && left_distance>threshold)//Left Only
     { if(front_distance>15)
            move_forward_(front_distance,15);
          move_Left(250); 
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else if(front_distance>threshold && right_distance<threshold && left_distance>threshold)//Straight or Left
     {  if(front_distance>15)
            move_forward_(front_distance,15);
          move_Left(250); 
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else if(front_distance>threshold && right_distance>threshold && left_distance<threshold)//Straight or Right
     {      
          move_forward_(front_distance,20);
     }
     else if(front_distance<threshold && right_distance<threshold && left_distance<threshold) //Dead End
     {
          move_Right(510);
          servo.write(90);
          delay(10);
          front_distance = get_Distance(80);
          if(front_distance>20)
            move_forward_(front_distance,20);
     }
     else
     {
          move_forward_(front_distance,20);
     }
}
int get_Distance(int angle){
      int distance;
      //servo.write(angle);
      // Clears the trigPin
      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);
      
      // Sets the trigPin on HIGH state for 10 micro seconds
      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);
      digitalWrite(trigPin, LOW);
      
      // Reads the echoPin, returns the sound wave travel time in microseconds
      duration = pulseIn(echoPin, HIGH);
      
      // Calculating the distance
      distance = duration*0.034/2;
      if(distance >300)
        distance = 100;
      // Prints the distance on the Serial Monitor
      Serial.print("Distance ");
      Serial.print(angle);
      Serial.print(" : ");
      Serial.println(distance);
   
   return distance;
}
void move_forward_(int start_distance,int difference){
    servo.write(90);
    delay(5);
    while(start_distance > difference)
    {
      move_Forward(delay_time);
      start_distance = get_Distance(90);
    }
}
void Stop(){
    digitalWrite(inputPin1, LOW);
    digitalWrite(inputPin2, LOW);
    digitalWrite(inputPin3, LOW);
    digitalWrite(inputPin4, LOW);  
}

void move_Backward(int delay_time){
    Serial.println("move_Backward");
    digitalWrite(inputPin1, HIGH);
    digitalWrite(inputPin2, LOW);
    digitalWrite(inputPin3, HIGH);
    digitalWrite(inputPin4, LOW); 
    delay(delay_time);
    Stop(); 
}

void move_Forward(int delay_time){
    Serial.println("move_Forward");
    digitalWrite(inputPin1, LOW);
    digitalWrite(inputPin2, HIGH);
    digitalWrite(inputPin3, LOW);
    digitalWrite(inputPin4, HIGH); 
    delay(delay_time);
    Stop(); 
}
void move_Right(int delay_time){
    Serial.println("move_Right");
    digitalWrite(inputPin1, HIGH);
    digitalWrite(inputPin2, LOW);
    digitalWrite(inputPin3, LOW);
    digitalWrite(inputPin4, HIGH); 
    delay(delay_time);
    Stop(); 
}
void move_Left(int delay_time){
    Serial.println("move_Left"); 
    digitalWrite(inputPin1, LOW);
    digitalWrite(inputPin2, HIGH);
    digitalWrite(inputPin3, HIGH);
    digitalWrite(inputPin4, LOW); 
    delay(delay_time);
    Stop(); 
}
