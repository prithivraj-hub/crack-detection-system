// MOTOR DRIVER
// Motor A
int ena = 7;    
int in1 = 6;
int in2 = 5;
// Motor B
int enb = 2;   
int in3 = 4;
int in4 = 3;
// LED 
int l1 = 13;  
int l2 = 12;  

//  ULTRASONIC 
int trig1 = 8;
int echo1 = 11;
int trig2 = 9;
int echo2 = 10;

void setup()
{
  pinMode(ena, OUTPUT);
  pinMode(enb, OUTPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode(l1, OUTPUT);
  pinMode(l2, OUTPUT);

  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);
  
  pinMode(trig2,OUTPUT);
  pinMode(echo2,INPUT);
  Serial.begin(9600);
}
// FORWARD 
void forward(int speed)
{
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);

  analogWrite(ena, speed);
  analogWrite(enb, speed);
}
//STOP
void stopMotor()
{
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// ultrasonic 1 DISTANCE 
float getDistance1()
{
  long duration;
  float distance;

  digitalWrite(trig1, LOW);
  delayMicroseconds(2);

  digitalWrite(trig1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig1, LOW);

  duration = pulseIn(echo1, HIGH);
  distance = duration * 0.0343 / 2;

  return distance;
}
//ultrasonic 2 distance
float getDistance2()
{
  long duration1;
  float distance1;

  digitalWrite(trig2, LOW);
  delayMicroseconds(2);

  digitalWrite(trig2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig2, LOW);

  duration1 = pulseIn(echo2, HIGH);
  distance1 = duration1 * 0.0343 / 2;

  return distance1;
}

//LOOP
void loop()
{
  float distance1 = getDistance1();
  float distance2=getDistance2();
  Serial.println(distance1,distance2);

  if (distance1 > 3.5 || distance2 > 3.5)
  {
    digitalWrite(l1, HIGH); 
    digitalWrite(l2, LOW);
    stopMotor();
  }
  else
  {
    digitalWrite(l2, HIGH);
    digitalWrite(l1, LOW);
    //forward(120);
    forward(255);
    delay(200);
    forward(90);
  }

  delay(100);
}