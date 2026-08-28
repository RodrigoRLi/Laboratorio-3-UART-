
/**********************************************
*Universidad del Valle de Guatemala
*Nombre: Rodrigo Fernando Recinos Lopez
*Fecha: 28/08/2026
*Curso: Electronica digital 2
*Laboratorio 3: UART
***********************************************/
#include <Arduino.h>
#include <stdint.h>
#include <driver/ledc.h>
#include <LiquidCrystal.h>
//canales pwm
#define canalr 0
#define canalg 1
#define canalb 2

int potenciometro1 = 34;
int potenciometro2 = 35;

const int ledR = 22;
const int ledG = 21;
const int ledB = 19;

//variable lcd
#define d0  32
#define d1  33
#define d2  25
#define d3  26
#define d4  27
#define d5  14
#define d6  15
#define d7  13
#define en  23
#define rs  18

int valor1 = 0;
int valor2 = 0;

int colorled1 = 0;
int colorled2 = 0;
int contadorb = 0;

int cmax = 255;
int cmin = 0;

int antrojo = -1;
int antverde = -1;
int antazul = -1;


volatile bool bandera = false;
hw_timer_t *timer = NULL;

LiquidCrystal lcd(rs, en, d0, d1,d2,d3,d4,d5,d6,d7);


void configtimer(void);
void IRAM_ATTR onTimer() {
  bandera = true;  
}
//pwm para led rgb
void initPWM(void){
    ledcSetup(canalr,5000,8);
    ledcAttachPin(ledR,canalr);

    ledcSetup(canalg,5000,8);
    ledcAttachPin(ledG,canalg);

    ledcSetup(canalb,5000,8);
    ledcAttachPin(ledB,canalb);

    ledcWrite(canalr,0);
    ledcWrite(canalg,0);
    ledcWrite(canalb,0);
  
}
//mapear lectura de potenciometro para valor rgb
void lectura1(){
  valor1 = analogRead(potenciometro1);
  colorled1 = map(valor1,0,4095,0,255);
  valor2 = analogRead(potenciometro2);
  colorled2 = map(valor2,0,4095,0,255);
  
  

}
//mandamos data hacia la terminal
void mandarUART(){
  Serial.print(F("Led rojo: "));
  Serial.print(colorled1);
  Serial.print(F("\tLed verde: "));
  Serial.println(colorled2);


}
//incrementamos valores recibiendo datos de la terminal
void UARTpro(){
  while (Serial.available()>0){
    char char1 = (char)Serial.read();
    if (char1 == '+'){ //si el caracter + es enviado aumenta intensidad
      if(contadorb < cmax){
        contadorb++;
      }
    }
      else if (char1 =='-'){ //si 
        if(contadorb>cmin){
          contadorb--;
        }
      }
    
  }
}
//imprimimos valores en pantalla lcd

void lcd1 (){
  if (antrojo == colorled1 && antverde ==colorled2 && contadorb == antazul){
    return;
  }
  antrojo = colorled1;
  antverde = colorled2;
  antazul = contadorb;
    lcd.setCursor(0, 0);
    lcd.print("Rojo");
    lcd.setCursor(0, 1);
    lcd.print(colorled1);
    lcd.print("   ");


    lcd.setCursor(5, 0);
    lcd.print("Verde");
    lcd.setCursor(5, 1);
    lcd.print(colorled2);
    lcd.print("   ");

    lcd.setCursor(11, 0);
    lcd.print("Azul");
    lcd.setCursor(11, 1);
    lcd.print(contadorb);

    delay(100);


}
//reescribimos la intensidad del led por un pulso pwm
void pwmnuevo(){
  ledcWrite(canalg,colorled2);
  ledcWrite(canalr,colorled1);
  ledcWrite(canalb,contadorb);
}

void setup(){

  configtimer();
  Serial.begin(115200);
  pinMode(ledR,OUTPUT);
  pinMode(ledG,OUTPUT);
  pinMode(ledB,OUTPUT);
  //iniciamos la pantalla lcd
  lcd.begin(16,2);
  lcd.setCursor(0, 0);
  lcd.clear();
  initPWM();
  Serial.println(F("Envie '+' para incrementar el contador de azul"));
  Serial.println(F("Envie '-' para decrementar el contador de azul"));
}
void loop(){
  UARTpro();
   if (bandera) {
    bandera = false;
      lectura1();
      pwmnuevo();
      lcd1();
      mandarUART();
   }


}
//timer de muestreo en terminal
void configtimer(void) {
  timer = timerBegin(0, 80, true);        
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 100000, true);  
  timerAlarmEnable(timer);
}