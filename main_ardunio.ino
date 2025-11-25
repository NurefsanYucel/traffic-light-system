#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <FastLED.h>

// ---------- LCD ----------
LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C LCD

// ---------- Traffic lights ----------
int red1 = 13, yellow1 = 12, green1 = 11;
int red2 = 7, yellow2 = 6, green2 = 5;

// ---------- Ultrasonic sensor ----------
int trigPin = 4, echoPin = 3;
int threshold = 15; // distance to detect car

long duration;
int distance;

// ---------- Timing ----------
unsigned long previousMillis1 = 0;
unsigned long previousMillis2 = 0;
unsigned long yellowFlashStart = 0;

int interval1 = 5000;
int interval2 = 5000;
int step1 = 0;
int step2 = 0;

bool carDetected = false;
bool yellowFlashing = false;

// ---------- Speed calculation ----------
int prevDistance = 0;
unsigned long prevTime = 0;
float smoothedSpeed = 0;
float alpha = 0.1; // slower speed change
int maxSpeed = 300;   // maximum speed for LED mapping

// ---------- ARGB Strip ----------
#define NUM_LEDS 10
#define DATA_PIN 8
CRGB leds[NUM_LEDS];

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  // Traffic light pins
  int pins1[] = {red1, yellow1, green1};
  int pins2[] = {red2, yellow2, green2};
  for(int i=0;i<3;i++){
    pinMode(pins1[i], OUTPUT);
    pinMode(pins2[i], OUTPUT);
  }

  // Ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // ARGB strip
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.show();

  lcd.setCursor(0,0);
  lcd.print("Traffic System");
}

// ---------- Loop ----------
void loop() {
  unsigned long currentMillis = millis();

  // --- Read ultrasonic sensor ---
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // cm

  // --- Speed calculation ---
  float currentSpeed = 0;
  if(prevTime != 0){
      int deltaDist = prevDistance - distance;
      if(abs(deltaDist) < 2) deltaDist = 0; // dead-zone to avoid noise
      float deltaTime = (currentMillis - prevTime) / 1000.0;
      currentSpeed = abs(deltaDist) / deltaTime;
      smoothedSpeed = alpha * currentSpeed + (1 - alpha) * smoothedSpeed;
  }
  prevDistance = distance;
  prevTime = currentMillis;

  // --- Display on LCD ---
  lcd.setCursor(0,1);
  lcd.print("Speed:");
  lcd.print(smoothedSpeed,1);
  lcd.print(" cm/s  ");

  // --- Car detection ---
  if(distance < threshold && !yellowFlashing) {
      carDetected = true;
      yellowFlashing = true;
      yellowFlashStart = currentMillis;
      Serial.println("Car detected!");
  } 
  if(distance >= threshold){
      carDetected = false;
      yellowFlashing = false;
  }

  // --- Traffic lights ---
  // First light
  if(carDetected){
      digitalWrite(red1,HIGH); digitalWrite(yellow1,LOW); digitalWrite(green1,LOW);
  } else if(currentMillis - previousMillis1 >= interval1){
      previousMillis1 = currentMillis;
      step1 = (step1+1)%3;
      if(step1==0){ digitalWrite(red1,HIGH); digitalWrite(yellow1,LOW); digitalWrite(green1,LOW);}
      else if(step1==1){ digitalWrite(red1,LOW); digitalWrite(yellow1,LOW); digitalWrite(green1,HIGH);}
      else if(step1==2){ digitalWrite(red1,LOW); digitalWrite(yellow1,HIGH); digitalWrite(green1,LOW);}
  }

  // Second light
  if(carDetected){
      if(currentMillis - yellowFlashStart < 2000){ // 2s yellow flash
          if(((currentMillis-yellowFlashStart)/500)%2==0)
              digitalWrite(yellow2,HIGH);
          else
              digitalWrite(yellow2,LOW);
          digitalWrite(red2,LOW); digitalWrite(green2,LOW);
      } else {
          digitalWrite(red2,LOW); digitalWrite(yellow2,LOW); digitalWrite(green2,HIGH);
      }
  } else if(currentMillis - previousMillis2 >= interval2){
      previousMillis2 = currentMillis;
      step2 = (step2+1)%3;
      if(step2==0){ digitalWrite(red2,HIGH); digitalWrite(yellow2,LOW); digitalWrite(green2,LOW);}
      else if(step2==1){ digitalWrite(red2,LOW); digitalWrite(yellow2,LOW); digitalWrite(green2,HIGH);}
      else if(step2==2){ digitalWrite(red2,LOW); digitalWrite(yellow2,HIGH); digitalWrite(green2,LOW);}
  }

  // --- ARGB strip: number of LEDs based on speed ---
  int ledsToLight = map(smoothedSpeed, 0, maxSpeed, 0, NUM_LEDS);
  ledsToLight = constrain(ledsToLight, 0, NUM_LEDS);

  for(int i=0;i<NUM_LEDS;i++){
      if(i < ledsToLight) leds[i] = CRGB::Green;
      else leds[i] = CRGB::Black;
  }
  FastLED.show();

  delay(50); // small delay for stability
}
