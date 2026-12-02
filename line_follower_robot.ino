// ===== Line Follower Robot - full code =====

// Sensors
const int leftSensor = 2;
const int middleSensor = 4;
const int rightSensor = 3;

// Motor driver
const int ENA = 5;
const int IN1 = 8;
const int IN2 = 7;
const int ENB = 6;
const int IN3 = 9;
const int IN4 = 10;

const int Speed = 130;

// IMPORTANT: most IR modules give HIGH on black and LOW on white.
// If your robot behaves the opposite way, swap these two lines.
const int black = HIGH;
const int white = LOW;

int lastDir = 0;  // -1 = left, 1 = right, 0 = unknown

void setup() {
  pinMode(leftSensor, INPUT);
  pinMode(middleSensor, INPUT);
  pinMode(rightSensor, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int left = digitalRead(leftSensor);
  int middle = digitalRead(middleSensor);
  int right = digitalRead(rightSensor);

  // Uncomment to see the sensor values in the Serial Monitor
  // Serial.print(left); Serial.print(" ");
  // Serial.print(middle); Serial.print(" ");
  // Serial.println(right);

  if (middle == black && left != black && right != black) {
    forward();
  }
  else if (left == black) {
    turnleft();
    lastDir = -1;
  }
  else if (right == black) {
    turnright();
    lastDir = 1;
  }
  else {
    // Line lost: keep turning toward the last side where the line was seen
    if (lastDir == -1) turnleft();
    else if (lastDir == 1) turnright();
    else stop();
  }
}

//**************** movement functions ****************

void forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
}

// Motor A = left motor, Motor B = right motor.
// If the robot turns the wrong way, swap the A and B wires (or pins).
void turnleft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);      // left wheel stops
  analogWrite(ENB, Speed);  // right wheel moves
}

void turnright() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, Speed);  // left wheel moves
  analogWrite(ENB, 0);      // right wheel stops
}

void stop() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}