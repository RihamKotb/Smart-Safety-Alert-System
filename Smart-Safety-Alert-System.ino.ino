#define BLYNK_TEMPLATE_ID   "TMPL2h6A_M56o"
#define BLYNK_TEMPLATE_NAME "Museum safety system"
#define BLYNK_AUTH_TOKEN    "PBvKsiCB3xS2fq2PuPVKwZb9zA88jEKE"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "iPhoneنغم"; 
char pass[] = "nagham18";

const int ledPin = 4;       
const int buzzerPin = 16;   
const int flamePin = 17;    
const int motionPin = 5;     
const int obstaclePin = 19; 

void setup() {
  Serial.begin(115200);
  delay(1000); 
  
  
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(flamePin, INPUT);
  pinMode(motionPin, INPUT);
  pinMode(obstaclePin, INPUT);

  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
}

void loop() {
  Blynk.run();

  int fireVal = digitalRead(flamePin);
  int motionVal = digitalRead(motionPin);
  int obstacleVal = digitalRead(obstaclePin);

  
  if (fireVal == LOW) {
    Serial.println(" FIRE DETECTED ");
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
    if(Blynk.connected()) Blynk.virtualWrite(V2, 1);
    
    delay(1000); 
    
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    if(Blynk.connected()) Blynk.virtualWrite(V2, 0);
  }

  
  else if (motionVal == HIGH) {
    delay(150); 
    if (digitalRead(motionPin) == HIGH) { 
        Serial.println("Motion detected - LED ON");
        digitalWrite(ledPin, HIGH);   
         
        
        if(Blynk.connected()) Blynk.virtualWrite(V3, 1);
        
        delay(3000); 
        
        digitalWrite(ledPin, LOW);    
        if(Blynk.connected()) Blynk.virtualWrite(V3, 0);
    }
  }

 
  else if (obstacleVal == LOW) { 
    Serial.println("Obstacle detected ");
    while(digitalRead(obstaclePin) == LOW) {
      digitalWrite(buzzerPin, HIGH); 
          
      
      if(Blynk.connected()) Blynk.virtualWrite(V4, 1);
      delay(200); 
      digitalWrite(buzzerPin, LOW);
      delay(100); 
    }
    if(Blynk.connected()) Blynk.virtualWrite(V4, 0);
  }

  delay(10); 
}