// Sivasahoo | educational ESP32 wearable sensing
#include <Wire.h>
#include <MAX30105.h>
#include "heartRate.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <math.h>
MAX30105 optical;
Adafruit_MPU6050 imu;
bool opticalOK=false,imuOK=false;
float bpm=0,motion=0;
unsigned long lastBeat=0,lastMotion=0,lastReport=0,quietSince=0,lastOptical=0;
bool contact=false,quiet=false,motionValid=false;
void setup(){
 Serial.begin(115200);Wire.begin(21,22);Wire.setTimeOut(50);
 opticalOK=optical.begin(Wire,I2C_SPEED_FAST);
 if(opticalOK)optical.setup(0x1F,1,2,100,411,4096);
 imuOK=imu.begin(0x68,&Wire);
 if(imuOK){imu.setAccelerometerRange(MPU6050_RANGE_4_G);imu.setFilterBandwidth(MPU6050_BAND_21_HZ);}
}
void loop(){
 unsigned long now=millis();
 if(opticalOK){
 optical.check();
 while(optical.available()){
 long ir=optical.getFIFOIR();optical.nextSample();lastOptical=millis();
 bool beat=checkForBeat(ir);
 contact=ir>50000;
 if(!contact){bpm=0;lastBeat=0;}
 else if(beat){
 unsigned long t=millis();
 if(lastBeat){unsigned long interval=t-lastBeat;
 if(interval>=300&&interval<=2000){float estimate=60000.0f/interval;bpm=bpm==0?estimate:0.75f*bpm+0.25f*estimate;}
 }
 lastBeat=t;
 }
 }
 }
 if(now-lastOptical>2000||now-lastBeat>3000)bpm=0;
 if(imuOK&&now-lastMotion>=50){
 lastMotion=now;
 sensors_event_t a,g,temp;
 motionValid=imu.getEvent(&a,&g,&temp);
 if(motionValid){
 float mag=sqrtf(a.acceleration.x*a.acceleration.x+a.acceleration.y*a.acceleration.y+a.acceleration.z*a.acceleration.z);
 float gyro=sqrtf(g.gyro.x*g.gyro.x+g.gyro.y*g.gyro.y+g.gyro.z*g.gyro.z);
 motion=0.9f*motion+0.1f*fabsf(mag-9.80665f);
 bool still=motion<0.3f&&gyro<0.15f;
 if(still&&!quiet){quiet=true;quietSince=now;}
 if(!still)quiet=false;
 }else quiet=false;
 }
 if(now-lastReport>=1000){
 lastReport=now;
 Serial.print("uptime_ms=");Serial.print(now);
 Serial.print(",pulse_bpm=");
 if(opticalOK&&contact&&bpm>0&&now-lastOptical<=2000)Serial.print(bpm,1);else Serial.print("NA");
 Serial.print(",motion=");
 if(!imuOK||!motionValid)Serial.print("UNAVAILABLE");
 else Serial.print(quiet?(now-quietSince>=60000?"PROLONGED_STILLNESS":"STILL"):"MOVING");
 Serial.println();
 }
 delay(2);
}
