#include <Arduino.h>

// Sensor-Pins
const int IR_SENSOR_FRONT = A1;
const int IR_SENSOR_rechts = A2;
const int IR_SENSOR_links = A0;
const float PARAM_M_FRONT = 21058.33333;
const float PARAM_D_FRONT = 72.87878;
const float PARAM_K_FRONT = 15;
const float PARAM_M_right = 7437.5 ;
const float PARAM_D_right = 15.277777 ;
const float PARAM_K_right = 5;
const float PARAM_M_left = 5590.054167;
const float PARAM_D_left = -0.68400831;
const float PARAM_K_left = 0.125;
// Motor-pins
const int linksvorne = 5; 
const int linkshinten = 4;
const int rechtsvorne = 7 ;
const int rechtshinten = 6 ; 
const int rechts_gas = 10;             // mus zu 10 geändert werden
const int links_gas = 9;
//knop
const int start_knopf = 12;
const int stopp_knopf = 11;
int knopf_bit = 0;
int zustand_start;
int zustand_stopp;
//
float Richtung;
void allesstop(){
  digitalWrite(rechtsvorne,LOW);
  digitalWrite(linksvorne,LOW);
  digitalWrite(rechtshinten,LOW);
  digitalWrite(rechts_gas,LOW);
  digitalWrite(linkshinten,LOW);
  digitalWrite(links_gas,LOW);
}

void rechtsfahren(){
  digitalWrite(rechtsvorne,LOW);
  digitalWrite(linksvorne,HIGH);
  digitalWrite(rechtshinten,LOW);
  digitalWrite(rechts_gas,LOW);
  digitalWrite(linkshinten,LOW);
  digitalWrite(links_gas,HIGH);
}
void linksfahren(){
  digitalWrite(rechtsvorne,HIGH);
  digitalWrite(linksvorne,LOW);
  digitalWrite(rechtshinten,LOW);
  digitalWrite(rechts_gas,HIGH);
  digitalWrite(linkshinten,LOW);
  digitalWrite(links_gas,LOW);
}
void geradeaus(){
  digitalWrite(linkshinten,LOW);
  digitalWrite(rechtshinten,LOW);
  digitalWrite(rechtsvorne,HIGH);
  digitalWrite(rechts_gas,HIGH); // es wäre besser wenn man analog write benutzt
  digitalWrite(linksvorne,HIGH);
  digitalWrite(links_gas,HIGH); // es wäre besser wenn man analog write benutzt
}

void setup()
{
  Serial.begin(9600);
  pinMode(rechtsvorne, OUTPUT);
  pinMode(linkshinten, OUTPUT);
  pinMode(linksvorne, OUTPUT);
  pinMode(rechtshinten, OUTPUT);
  pinMode(rechts_gas, OUTPUT);
  pinMode(links_gas, OUTPUT);
  pinMode(IR_SENSOR_FRONT, INPUT);
  pinMode(IR_SENSOR_rechts, INPUT);
  pinMode(IR_SENSOR_links, INPUT);
  pinMode(start_knopf, INPUT_PULLUP);
  pinMode(stopp_knopf, INPUT_PULLUP);  

}

void loop(){
 uint16_t ir_sensor_front_raw = analogRead(IR_SENSOR_FRONT);
 uint16_t ir_sensor_front_new = (uint16_t) (PARAM_M_FRONT / (ir_sensor_front_raw + PARAM_D_FRONT)) - PARAM_K_FRONT;  // berechnung in cm

 uint16_t ir_sensor_right_raw = analogRead(IR_SENSOR_rechts);
 uint16_t ir_sensor_right_new = (uint16_t) (PARAM_M_right / (ir_sensor_right_raw + PARAM_D_right)) - PARAM_K_right;

 uint16_t ir_sensor_left_raw = analogRead(IR_SENSOR_links);
 uint16_t ir_sensor_left_new = (uint16_t) (PARAM_M_left / (ir_sensor_left_raw + PARAM_D_left)) - PARAM_K_left;
  
 if(ir_sensor_front_new > 150)
    ir_sensor_front_new = 151;
 else if(ir_sensor_front_new < 20)
    ir_sensor_front_new = 19;

 if(ir_sensor_right_new > 80)
    ir_sensor_right_new = 81;
 else if(ir_sensor_right_new < 10)
    ir_sensor_right_new = 9;

 if(ir_sensor_left_new > 80)
    ir_sensor_left_new = 81; 
 else if(ir_sensor_left_new < 10)    // maximal range
    ir_sensor_left_new = 9;

/*
Serial.print("Vorne :"); Serial.print(ir_sensor_front_new); 
Serial.print("      rechts :");Serial.print(ir_sensor_right_new);  // ausgabe 
Serial.print("      links :");Serial.print(ir_sensor_left_new); 
*/
  zustand_start = digitalRead(start_knopf);
  zustand_stopp= digitalRead(stopp_knopf);

  if(zustand_start == LOW){
    knopf_bit = 1;
  }
  if(zustand_stopp == LOW){
    knopf_bit = 0;
  }
  if(knopf_bit == 0){
    allesstop();
  }
  if(knopf_bit == 1){
    
     if( ir_sensor_front_new < 63){      //vordere Wand
    allesstop();
   if(ir_sensor_right_new < ir_sensor_left_new){
    rechtsfahren(); // Logisch komplett falsch eig
    }
    if(ir_sensor_right_new > ir_sensor_left_new){
    linksfahren(); // Logisch komplett falsch eig
    }
    } else {geradeaus();
    if( ir_sensor_front_new >= 150){
      
      Richtung = ir_sensor_left_new - ir_sensor_right_new;
      Serial.println(Richtung);
      if(Richtung < 0) // wenn ich 2 mache und bei unterem -2 oder andersrum hab ich eine kleine deadzone wo nichts passeirt was realtiv gut ist
      {
        digitalWrite(rechtsvorne,HIGH);
        digitalWrite(linksvorne,HIGH);
        digitalWrite(rechtshinten,LOW);
        analogWrite(rechts_gas,233);  // vllt pwm
        digitalWrite(linkshinten,LOW);
        analogWrite(links_gas,255);
      }
      if(Richtung > 0)
      {
        digitalWrite(rechtsvorne,HIGH);
        digitalWrite(linksvorne,HIGH);
        digitalWrite(rechtshinten,LOW);
        analogWrite(rechts_gas,255);
        digitalWrite(linkshinten,LOW);
        analogWrite(links_gas,233);
      }
    }}
  }

}
//hysterese einabuen 