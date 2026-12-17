const int trigPin = 3;
const int echoPin = 2;
const int ledPin = 15;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    Serial.println("No reading (out of range or wiring problem)");
    digitalWrite(ledPin, LOW);
  } else {
    float distance = duration * 0.0343 / 2;
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");

    if (distance < 30) {
      digitalWrite(ledPin, HIGH);   // LED on
    } else {
      digitalWrite(ledPin, LOW);    // LED off
    }
  }
  delay(200);
}
