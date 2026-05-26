#include <DHT.h>  //DHT11 Lib
#include <Servo.h> //Servo Lib
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h> //LCD Screen Lib
//DHT 11 definitions
constexpr unsigned int DHT_PIN = 11;
constexpr unsigned int DHT_TYPE = DHT11;

//Servo definitions
constexpr unsigned int SERVO_PIN = 10;

//Photoresistor
constexpr unsigned int Photoresistor_PIN = A5;
//Initialization
MCUFRIEND_kbv tft; //LCD
DHT dht(DHT_PIN,DHT_TYPE); //DHT 11
Servo servo; //Servo

/*-----Global Variables------*/
//DHT11
float tempData[24];    // temprature
float humData[24];     // Humidiry
//Light
int lightData[24];     // Light Sensitivity
//Servo
int angleData[24];     // Angle
// Angles for servo
int servoAngle = 0;
int servoDirection = 1; // 1 means clockwise，-1 means counter clockwise

int currentHour = 0;   // CurrentHour
int currentVar = 0;    // Current Displaying Variable
int currentIndex = 0; 
bool hasScanned = false; // Records whether a complete scan has been finished.
//time
unsigned long mytime=0;
unsigned long time_interval=200;


//functions
void getDhtData(int);
void getLightData(int);
void runServo(int);

void setup() {
  Serial.begin(9600);
  servo.attach(SERVO_PIN);
  dht.begin(); //initialize DHT11
  //initialize the LCD
  uint16_t id = tft.readID();
  tft.begin(id);
  tft.fillScreen(0x0000);        // black background
  tft.setTextColor(0xFFFF);      // white text
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.print("LCD OK!");
  Serial.print("LCD ID: 0x");
  Serial.println(id, HEX);

}


void loop() {
  if(millis()>mytime+time_interval){
    mytime=millis();
    if(hasScanned==false){
    // 1. Calculate the servo angle corresponding to the current point (mapping 0–23 to 0–180 degrees).
    servoAngle = map(currentIndex,0,23,0,180);
    servo.write(servoAngle);
    angleData[currentIndex]=servoAngle;

    //sample data
    getDhtData(currentIndex);
    getLightData(currentIndex);

    currentIndex++;
  }
  // Check if 24 points have been collected.
  if(currentIndex>=24){
    hasScanned = true;
    int bestIndex = returnBrightestDataIndex();

    //make the servo rotate to the best angle
    servo.write(angleData[bestIndex]);
    Serial.println("====== Scan complete. Brightest angle locked. ======");
    delay(10000);

    //clear data for another day
    currentIndex = 0;
    hasScanned = false;
    servoAngle = 0;
    servo.write(servoAngle);
  }

    //runServo(currentIndex);
    //currentIndex = (currentIndex+1)%24;

    }
}

void getDhtData(int index){
    humData[index] = dht.readHumidity();
    tempData[index] = dht.readTemperature();

    Serial.print("Temprature: ");
    Serial.print(tempData[index]);
    Serial.print("°C  Humidity: ");
    Serial.print(humData[index]);
    Serial.println("%");
}

void getLightData(int index){
  lightData[index] = analogRead(Photoresistor_PIN);
  Serial.print("Light Sensitivity (");
  Serial.print(servoAngle);
  Serial.print(" degrees): ");
  Serial.println(lightData[index]);
}

int returnBrightestDataIndex(){
  int maxVal = lightData[0];
  int index = 0;
  
  // Iterate through 24 data points to find the maximum value and its corresponding index.
  for(int i = 1; i < 24; i++) {
    if(lightData[i] > maxVal) {
      maxVal = lightData[i];
      index = i;
    }
  }
  Serial.print("The highest light sensitivity (");
  Serial.print(maxVal);
  Serial.print(" degrees: ");
  Serial.println(angleData[index]);
  return index;
}
// void runServo(int index){
//   servo.write(servoAngle);
//   angleData[index] = servoAngle;
//   servoAngle+=(2 * servoDirection);

//   //boundary
//   if(servoAngle>=180){
//     servoAngle = 180; 
//     servoDirection = -1;// Preparing to reverse rotation
//   }
//   else if(servoAngle<=0){
//     servoAngle = 0;
//     servoDirection = 1; // Preparing for forward rotation.
//   }

//   //debuging
//     Serial.print("Current Angle: ");
//     Serial.print(servoAngle);
//     Serial.println(" degree");
// }