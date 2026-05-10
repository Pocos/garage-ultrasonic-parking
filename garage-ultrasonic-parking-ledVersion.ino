  /* schema:
  PIR vede movimento
↓
attende tot secondi, per evitare falsi positivi: activationDelay
↓
attiva ultrasuoni + LED
↓
guida il parcheggio
↓
dopo inattività → standby
  */
  
  
const int trigPin = 9;  
const int echoPin = 10; 

const int greenLed=2;
const int yellowLed=3;
const int redLed=4;

const int pirPin = 7;

bool activeSystem = false;

unsigned long lastMovement = 0;
unsigned long activationStart = 0; 
const unsigned long timeout = 60000; // 1 minute
const unsigned long activationDelay = 5000; // 5 seconds

float duration, distance;
void setup() {
 	pinMode(trigPin, OUTPUT);  
	pinMode(echoPin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  clearColors();  
	Serial.begin(9600);
  Serial.println("System ready");  
}

void loop() {
  int movement = digitalRead (pirPin);

  // movement detected
  if (movement == HIGH){
    lastMovement = millis();
    if(!activeSystem){
      activeSystem = true;
      activationStart = millis();
      Serial.println("Movement detected");
      Serial.println("Waiting for activation...");
    }
  }

  // timeout standby.  If detects a movement that does not last 2 seconds put in standby
  if (activeSystem &&
      millis() - lastMovement > timeout) {

    activeSystem = false;

    clearColors();

    Serial.println("Standby");
  }

  // standby
  if (!activeSystem) {

    delay(200);
    return;
  }

  // starting waiting. in next cycles if the movements end it resets the bool, otherwise the system will activate
  if (millis() - activationStart < activationDelay) {

    clearColors();

    return;
  }


  // =====================
  // ULTRASONIC ACTIVATED
  // =====================

  // ultrasonic beam
  digitalWrite(trigPin, LOW);  
	delayMicroseconds(2);

	digitalWrite(trigPin, HIGH);  
	delayMicroseconds(10);  
	digitalWrite(trigPin, LOW);  


  // echo read in microseconds, timeout 30ms
  duration = pulseIn(echoPin, HIGH, 30000);

  // timeout handling
  if(duration==0){
    clearColors();
    return;
  }

  // conversion to cm
  distance = (duration*.0343)/2;  
  Serial.print("Distance: ");  
	Serial.print(distance);  
  Serial.println("cm");

  // reset led
  clearColors();

  // distance logic
  if(distance>100){
    digitalWrite(greenLed, HIGH);
  } else if(distance>30){
    digitalWrite(yellowLed, HIGH);
  } else {
    digitalWrite(redLed, HIGH);
  }
	delay(100);  

}


// funzione reset
void clearColors() {
  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(redLed, LOW);
}