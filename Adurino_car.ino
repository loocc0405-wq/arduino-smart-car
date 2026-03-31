int Robot_stop_distance = 10; 
const int trigPin = 12; 
const int echoPin = 13; 

int ENA = 6; 
int IN1 = 7;
int IN2 = 8;

int ENB = 11; 
int IN3 = 9;
int IN4 = 10;

#define ENASpeed 150
#define ENBSpeed 150
#define TURN_SPEED 180
#define TURN_SLOW_SPEED 100

int Sensor1 = 0;
int Sensor2 = 0;
int Sensor3 = 0;
int Sensor4 = 0;
int Sensor5 = 0;

long duration; 
int distance;  

int lastState = 3;

unsigned long avoidTimer = 0;
bool avoiding = false;
int avoidStep = 0;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(A0, INPUT);
  pinMode(5, INPUT);
  pinMode(4, INPUT);
  pinMode(3, INPUT);
  pinMode(2, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  analogWrite(ENA, ENASpeed);
  analogWrite(ENB, ENBSpeed);
}

void loop() {

  if (avoiding) {
    if (avoidStep == 0) {
      Backward();
      if (millis() - avoidTimer > 300) {
        avoidStep = 1;
        avoidTimer = millis();
      }
    }
    else if (avoidStep == 1) {
      Turn_left_Pivot();
      if (millis() - avoidTimer > 1200) {
        avoidStep = 2;
      }
    }
    else if (avoidStep == 2) {
      avoiding = false;
    }
    return;
  }

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 15000);
  distance = duration * 0.034 / 2;

  if (distance < Robot_stop_distance && distance > 0) {
    avoiding = true;
    avoidStep = 0;
    avoidTimer = millis();
    return;
  }

  Sensor1 = digitalRead(A0);
  Sensor2 = digitalRead(5);
  Sensor3 = digitalRead(4);
  Sensor4 = digitalRead(3);
  Sensor5 = digitalRead(2);

  if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == LOW && Sensor4 == HIGH && Sensor5 == HIGH) {
    forward();
    lastState = 0;
  }
  else if (Sensor1 == HIGH && Sensor2 == LOW && Sensor3 == LOW && Sensor4 == LOW && Sensor5 == HIGH) {
    forward();
    lastState = 0;
  }
  else if (Sensor1 == LOW && Sensor2 == HIGH && Sensor3 == HIGH && Sensor4 == HIGH && Sensor5 == HIGH) {
    Turn_left_Pivot();
    lastState = 1;
  }
  else if (Sensor1 == LOW && Sensor2 == LOW && Sensor3 == HIGH && Sensor4 == HIGH && Sensor5 == HIGH) {
    Turn_left_Pivot();
    lastState = 1;
  }
  else if (Sensor1 == LOW && Sensor2 == LOW && Sensor3 == LOW && Sensor4 == HIGH && Sensor5 == HIGH) {
    Turn_left_Pivot();
    lastState = 1;
  }
  else if (Sensor1 == LOW && Sensor2 == LOW && Sensor3 == LOW && Sensor4 == LOW && Sensor5 == HIGH) {
    Turn_left_Pivot();
    lastState = 1;
  }
  else if (Sensor1 == HIGH && Sensor2 == LOW && Sensor3 == LOW && Sensor4 == HIGH && Sensor5 == HIGH) {
    Turn_left_Full();
    lastState = 2;
  }
  else if (Sensor1 == HIGH && Sensor2 == LOW && Sensor3 == HIGH && Sensor4 == HIGH && Sensor5 == HIGH) {
    Turn_left_Slow();
    lastState = 3;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == HIGH && Sensor4 == LOW && Sensor5 == LOW) {
    Turn_right_Pivot();
    lastState = 4;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == HIGH && Sensor4 == HIGH && Sensor5 == LOW) {
    Turn_right_Pivot();
    lastState = 4;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == LOW && Sensor4 == LOW && Sensor5 == LOW) {
    Turn_right_Pivot();
    lastState = 4;
  }
  else if (Sensor1 == HIGH && Sensor2 == LOW && Sensor3 == LOW && Sensor4 == LOW && Sensor5 == LOW) {
    Turn_right_Pivot();
    lastState = 4;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == LOW && Sensor4 == LOW && Sensor5 == HIGH) {
    Turn_right_Full();
    lastState = 5;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == HIGH && Sensor4 == LOW && Sensor5 == HIGH) {
    Turn_right_Slow();
    lastState = 6;
  }
  else if (Sensor1 == HIGH && Sensor2 == HIGH && Sensor3 == HIGH && Sensor4 == HIGH && Sensor5 == HIGH) {
    if (lastState == 0) forward();
    else if (lastState == 1) Turn_left_Pivot();
    else if (lastState == 2) Turn_left_Full();
    else if (lastState == 3) Turn_left_Slow();
    else if (lastState == 4) Turn_right_Pivot();
    else if (lastState == 5) Turn_right_Full();
    else if (lastState == 6) Turn_right_Slow();
  }
}

void forward() {
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, ENASpeed);
  analogWrite(ENB, ENBSpeed);
}

void Backward() {
  digitalWrite(IN1, LOW);  
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
  analogWrite(ENA, ENASpeed);
  analogWrite(ENB, ENBSpeed);
}

void Turn_right_Pivot() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void Turn_left_Pivot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void Turn_right_Full() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SLOW_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void Turn_left_Full() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SLOW_SPEED);
}

void Turn_right_Slow() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SLOW_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void Turn_left_Slow() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SLOW_SPEED);
}

void Robot_stop() {
  digitalWrite(IN1, LOW);  
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}