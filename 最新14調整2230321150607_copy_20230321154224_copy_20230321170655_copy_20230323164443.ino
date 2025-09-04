#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_GFX.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include<Adafruit_GFX.h>     
#include<Adafruit_SSD1306.h> 
#define BNO055_SAMPLERATE_DELAY_MS (100)
Adafruit_SSD1306 display(-1);    

// Check I2C device address and correct line below (by default address is 0x29 or 0x28)
//                                   id, address
Adafruit_BNO055 bno = Adafruit_BNO055(-1, 0x28);
  /*ボール*/
 double F= A0; /*前*/
 double B= A3; /*左*/
 double C= A4; /*右*/
 double D= A5; /*後ろ*/
 double W= A2;/*右斜め前*/
 double U= A7;/*右斜め後ろ*/
 double O= A1;/*左斜め前*/
 double P= A6;/*左斜め後ろ*/
 double g= 0;
 double h= 0;
 double i= 0;
 double j= 0;
 double x= 0;
 double y= 0; 
 double e= 0;
 
 double k= 0;
 double l= 0;
 
 double m= 0;
 double n= 0;
 
 double q= 0;
 double r= 0; 
 
 double s= 0;
 double v= 0;

  /*方向*/
double ie;
double de;
double e_pre;
double T;
double Atime;
double I;

  double a=0;
  double azen = 0;
  double akou = 0;
  double bzen = 0;
  double bkou = 0;
  double czen = 0;
  double ckou = 0;
  double dzen = 0;
  double dkou = 0;

  /*ライン*/
  int R;
  int L;
  int S;
  int Ba;
  int At;
  int Bt;
  int Ct;
  int countd=0;
  int countz=0;
  /*スイッチ*/
  int Sw;


  
void setup(void)
{
  Serial.begin(9600);
  Serial.println("Orientation Sensor Raw Data Test"); Serial.println("");

  
  if(!bno.begin())
  {
   
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while(1);
  }

  
  int8_t temp = bno.getTemp();
  Serial.print("Current Temperature: ");
  Serial.print(temp);
  Serial.println(" e");
  Serial.println("");

  bno.setExtCrystalUse(true);

  Serial.println("Calibration status values: 0=uncalibrated, 3=fully calibrated");

 /*モーター*/
  pinMode(2,OUTPUT); 
  pinMode(3,OUTPUT);
  
  pinMode(4,OUTPUT); 
  pinMode(5,OUTPUT);
  
  pinMode(6,OUTPUT); 
  pinMode(7,OUTPUT);
   
  pinMode(8,OUTPUT); /*左前*/
  pinMode(9,OUTPUT);

  
 /*ボール*/
  pinMode(F,INPUT); 
  pinMode(B,INPUT); 
  pinMode(C,INPUT); 
  pinMode(D,INPUT); 
  pinMode(W,INPUT); 
  pinMode(U,INPUT); 
  pinMode(O,INPUT); 
  pinMode(P,INPUT); 

  /*ライン*/
  pinMode(37,INPUT_PULLUP); 
  pinMode(36,INPUT_PULLUP); 
  pinMode(35,INPUT_PULLUP); 
  pinMode(34,INPUT_PULLUP);
  pinMode(33,INPUT_PULLUP);
  pinMode(32,INPUT_PULLUP);
  pinMode(31,INPUT_PULLUP);  
  /*スイッチ*/
  pinMode(11,INPUT_PULLUP);

   // Possible vector values can be:
  // - VECTOR_ACCELEROMETER - m/s^2
  // - VECTOR_MAGNETOMETER  - uT
  // - VECTOR_GYROSCOPE     - rad/s
  // - VECTOR_EULER         - degrees
  // - VECTOR_LINEARACCEL   - m/s^2
  // - VECTOR_GRAVITY       - m/s^2
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
 double z= euler.x();

display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

}

void loop(void)
{
   int    R = digitalRead(36);
   int    L = digitalRead(34);
   int    S = digitalRead(37);
   int    Ba =digitalRead(35);
   int    At =digitalRead(33);//前
   int    Bt =digitalRead(32);//左
   int    Ct =digitalRead(31);//右
   double f = analogRead(F);
   double b = analogRead(B);
   double c = analogRead(C);
   double d = analogRead(D);
   double w = analogRead(W);
   double u = analogRead(U);
   double o = analogRead(O);
   double p = analogRead(P);
   int Sw=digitalRead(11);
  if(Sw==1){ 


  // Possible vector values can be:
  // - VECTOR_ACCELEROMETER - m/s^2
  // - VECTOR_MAGNETOMETER  - uT
  // - VECTOR_GYROSCOPE     - rad/s
  // - VECTOR_EULER         - degrees
  // - VECTOR_LINEARACCEL   - m/s^2
  // - VECTOR_GRAVITY       - m/s^2
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  
 uint8_t system, gyro, accel, mag = 0;
  bno.getCalibration(&system, &gyro, &accel, &mag);
  
 /*
 double f= A0; 前
 double b= A3; /*左
 double c= A4; /*右*
 double d= A5; /*後ろ/
 double w= A2;/*右斜め前*
 double u= A7;/*右斜め後ろ*
 o
 double p= A6;/*左斜め後ろ/
 double g= 0;
 double h= 0;
 double i= 0;
 double j= 0;
 double x= 0;
 double y= 0; 
 double e= 0;
 */
/*三角関数*/
 
 x = b-c;
 y = f-d; 
 e = atan2(x,y)*57;
  Serial.println(e);
/*姿勢*/
  double a=euler.x();
   
  if(a>180){
    a=a-360;
  }
  else if(a<-180){
    a=a+360;
  }
 
 if(S==0){
     analogWrite(2,0);
    analogWrite(3,200);
    analogWrite(4,200);
    analogWrite(5,0);
    analogWrite(6,0);
    analogWrite(7,200);
    analogWrite(9,200);
    analogWrite(8,0);
    delay(500); 
 }
 if(At==0){
     analogWrite(2,0);
    analogWrite(3,200);
    analogWrite(4,200);
    analogWrite(5,0);
    analogWrite(6,0);
    analogWrite(7,200);
    analogWrite(9,200);
    analogWrite(8,0);
    delay(300); 
 }
 else if(L==0){
      analogWrite(2,200);
    analogWrite(3,0);
    analogWrite(4,200);
    analogWrite(5,0);
    analogWrite(6,0);
    analogWrite(7,200);
    analogWrite(9,0);
    analogWrite(8,200);
    delay(200); 
 }
 else if(Ct==0){
      analogWrite(2,200);
    analogWrite(3,0);
    analogWrite(4,200);
    analogWrite(5,0);
    analogWrite(6,0);
    analogWrite(7,200);
    analogWrite(9,0);
    analogWrite(8,200);
    delay(200); 
 }
else if(R==0){
      analogWrite(2,0);
    analogWrite(3,200);
    analogWrite(4,0);
    analogWrite(5,200);
    analogWrite(6,200);
    analogWrite(7,0);
    analogWrite(9,200);
    analogWrite(8,0);
    delay(200); 
 }
 else if(Bt==0){
      analogWrite(2,0);
    analogWrite(3,200);
    analogWrite(4,0);
    analogWrite(5,200);
    analogWrite(6,200);
    analogWrite(7,0);
    analogWrite(9,200);
    analogWrite(8,0);
    delay(200); 
 }
 else if(Ba==0){
      analogWrite(2,200);
    analogWrite(3,0);
    analogWrite(4,0);
    analogWrite(5,200);
    analogWrite(6,200);
    analogWrite(7,0);
    analogWrite(9,0);
    analogWrite(8,200);
    delay(200);   
 }
 
   if(f>980 && b>980 && c>980 && d>980 ){
 k = 0;
 l = 0;
 m = 0;
 n = 0; 

}
  else if (d<f && d<b && d<c ){
     k = 220;
      l = -220;
      m = 220;
      n = -220;
  }
   else if(e<40&&e>-40){
      k = 220;
      l = -220;
      m = 220;
      n = -220;
    }
    else if(e>40&&e<110){
      k = -180;
      l = -180;
      m =  180;
      n =  180;                   
    }
  
    else if(e>110&&e<150){
       k = -200;
      l =  200;
      m = -200;
      n =  200;           
    }
    else if(e>150&&e<180){
       k = -200;
      l =  200;
      m = -200;
      n =  200;              
    }
    else if(e<-40&&e>-130){
        k = 180;
      l =  180;
      m = -180;
      n = -180;      
    }
 
    else if(e<-110&&e>-150){
        k = -200;
      l =  200;
      m = -200;
      n =  200;      
    }
    else if(e<-150&&e>-180){
       k = 180;
      l =  180;
      m = -180;
      n = -180;      
    }




 
 /*姿勢*/
 
 T=(micros()-Atime)/1000000;
 Atime=micros();
 ie = a;
 de=(ie- e_pre)/T;
 e_pre=ie;
 I= I+(e_pre+ie)*T/2;
 
 a  =  3*ie + 0.36*de + 1*I;
     /*P        D       I */
  if(a>255){    
    a= 255;
  }
  else if(a<-255){
    a= -255;
  }

   q=  a;
   r=  -a;
   s=  -a;
   v=  a;
  
  q= q+k;
  r= r+l;
  s= s+m;
  v= v+n;

  if(q>255){
    q= 255;
  }
  else if(q<-255){
    q= -255;
  }
  
  if(r>255){
    r= 255;
  }
  else if(r<-255){
    r= -255;
  }
  
  if(s>255){
    s= 255;
  }
  else if(s<-255){
    s= -255;
  }
  
  if(v>255){
    v= 255;
  }
  else if(v<-255){
    v= -255;
  }
 

  if(q>0){
    analogWrite(2,q);
    analogWrite(3,0);
  }
  else{
    analogWrite(2,0);
    analogWrite(3,-q);
  }
  
  if(r>0){
    analogWrite(4,r);
    analogWrite(5,0);
  }
  else{
    analogWrite(4,0);
    analogWrite(5,-r);
  }
  
  if(s>0){
    analogWrite(6,s);
    analogWrite(7,0);
  }
  else{
    analogWrite(6,0);
    analogWrite(7,-s);
  }
  
  if(v>0){
    analogWrite(9,v);
    analogWrite(8,0);
  }
  else{
    analogWrite(9,0);
    analogWrite(8,-v);
  }
  
 
  
  }
  

  
  else{
    
    analogWrite(2,0);
    analogWrite(3,0);
    analogWrite(4,0);
    analogWrite(5,0);
    analogWrite(6,0);
    analogWrite(7,0);
    analogWrite(9,0);
    analogWrite(8,0);
 
  display.clearDisplay();  
  display.setTextColor(WHITE);    
  display.setCursor(120, 10);
  display.println(R); 
  display.setCursor(60, 0);    
  display.println(S);  
  display.setCursor(0, 10);    
  display.println(L); 
  display.setCursor(60, 20);    
  display.println(Ba); 
  display.display();    
  delay(1);    
  }
  
  
}
