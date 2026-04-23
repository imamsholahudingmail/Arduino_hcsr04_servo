#include <Servo.h>

// Pin ultrasonik
const int trigPin = 2;                
const int echoPin = 3;
// Pin servo
const int servoPin = 9;                

Servo myServo;
long duration;
int distance;

void setup() {                
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(0); // Posisi awal tertutup
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // Mengukur jarak
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // Hitung cm

  Serial.print("Jarak: ");
  Serial.println(distance);

  // Logika kontrol servo
  if (distance > 0 && distance < 30) {
    myServo.write(90); // Buka servo
    digitalWrite(LED_BUILTIN, HIGH);  
    delay(3000);       // Tahan 3 detik
  } else {
    myServo.write(0);  // Tutup servo
    digitalWrite(LED_BUILTIN, LOW);  
  }
  delay(100);
}
