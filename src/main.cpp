#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// function declarations here:
void blinkLED();
double getTemperature();

int LEDPin = 2;

// initalizing DS18B20 temperature sensor
const int temp_bus = 4; 
OneWire oneWire(temp_bus); // Setup a oneWire instance to communicate with any OneWire devices
DallasTemperature sensors(&oneWire); // Pass our oneWire reference to Dallas Temperature sensor 

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  sensors.begin();

  // set pin modes
  pinMode(LEDPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  blinkLED();
  
  getTemperature();

  delay(2000);
}

double getTemperature() {
  sensors.requestTemperatures();
  double current_temp = sensors.getTempFByIndex(0);
  Serial.print("Temp (F): ");
  Serial.println(current_temp);
  return current_temp;
}

void blinkLED() {
  digitalWrite(LEDPin, HIGH);
  delay(500);
  digitalWrite(LEDPin, LOW);
  delay(500);
}