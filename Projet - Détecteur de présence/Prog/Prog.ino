//ajout de library
#include <Wire.h>
#include "rgb_lcd.h"
#include "PCF85063TP.h"
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

// DEFINITION DES PINS LED
#define PIN        A0 // On Trinket or Gemma, suggest changing this to 1

// DEFINITION NOMBRE DE LED
#define NUMPIXELS 1 

// DEFINITION DES PINS DES BOUTONS
#define BOUTON1 2
#define BOUTON2 3

// DEFINITION DES PINS CAPTEUR INFRA ROUGE
#define PIR 8


// Déclaration variable pour le ruban de led
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// Déclaration variable pour l'écran LCD
rgb_lcd lcd;

// Déclaration de variables pour manipuler les informations à écrire sur l'écran LCD sous forme de tableau
const int MAX = 20;
int theures[MAX];
int tminutes[MAX];
int taille = 0;
int posaff = 0;

int pause = 0;

long long lastdetect = 0;

int bs1 = 0;
int bs2 = 0;
int pirs = 0;

// Déclaration de variable pour manipuler le RTC , (maintien de l'heure meme débranché)
PCD85063TP clock;//define a object of PCD85063TP class

///////////INITIALISATION
// fonction `setup` appelée une fois au démarrage de la carte Arduino
void setup()
{
  // initialisation moniteur serie
  Serial.begin(9600);

  // initialisation RTC
  clock.begin();
  
  // initialisation ecran LCD
  // set up the LCD's number of columns and rows:
  lcd.begin(16, 2);
  /*
  clock.stopClock();
  clock.fillByYMD(2026,2,5);//Jan 19,2013
  clock.fillByHMS(11,01,30);//15:28 30"
  clock.fillDayOfWeek(THU);//Saturday
  clock.setTime();//write time to the RTC chip
  clock.startClock();
  */

  //clock.setcalibration(1, 32767.2);  // Setting offset by clock frequency
  uint8_t ret = clock.calibratBySeconds(0, -0.000041);
  Serial.print("offset value: ");
  Serial.print("0x");
  Serial.println(ret, HEX);
 
// initialisation boutons
  pinMode(BOUTON1, INPUT);
  pinMode(BOUTON2, INPUT);
  pinMode(PIR, INPUT);

// initialisation ruban de led
  pixels.begin();

  clock.getTime();
  Serial.println(clock.hour);
  Serial.println(clock.minute);
}
/////////// FIN D'INITIALISATION

//fonction pour ajouter des informations (heure et minutes) dans le tableau
void ajouter(int heure, int minutes){
  if(taille<MAX)
  {
  theures[taille]=heure;
  tminutes[taille]=minutes;
  taille++;
  }
}

// fonction pour une informations sur l'écran LCD
void afficherTemps(int num)
{
  if(num<taille)
  {
    lcd.print(num+1);
    lcd.print(".Mouv. a:");
     if(clock.hour<10)
    {
      lcd.print("0");
    }
    lcd.print(theures[num],DEC);
    lcd.print(":"); 
    if(clock.minute<10)
    {
      lcd.print("0");
    }
    lcd.print(tminutes[num],DEC);
  }
}


// Fonction `loop` appelée en boucle apres la fonction `setup`
void loop()
{
  clock.getTime();
  bs1 = digitalRead(BOUTON1);
  bs2 = digitalRead(BOUTON2);
  pirs = digitalRead(PIR);

  if(bs1 && bs2){
    pause = !pause;

    lcd.clear();
    Serial.print("Pause ");
    Serial.println(pause ? "ON":"OFF");
    if(pause)
    {
      lcd.setCursor(0, 0);
      afficherTemps(0);
      lcd.setCursor(0, 1);
      afficherTemps(1);
      posaff = 0;
    }
    delay(1000);
  }
  else if(bs1 && pause)
  {
    Serial.println("Plus ");
    if(posaff-2<taille)
    {
      posaff++;
      lcd.clear();
      lcd.setCursor(0, 0);
      afficherTemps(posaff);
      lcd.setCursor(0, 1);
      afficherTemps(posaff+1);
    }
  }else if(bs2 && pause)
  {
    Serial.println("Moins ");
    if(posaff>0)
    {
      posaff--;
      lcd.clear();
      lcd.setCursor(0, 0);
      afficherTemps(posaff);
      lcd.setCursor(0, 1);
      afficherTemps(posaff+1);
    }
  }
  else if(clock.hour>7 && clock.hour<22 && !pause && pirs)
  {
    Serial.println("Detect ");
    if(millis() - lastdetect> 5000)
    {
      Serial.println("Detect Save");
      ajouter(clock.hour, clock.minute);
      lcd.setCursor(0, 0);
      lcd.print("  Mouv detecte !");
      pixels.setPixelColor(0, pixels.Color(250, 250, 250));
      pixels.show();

      delay(7000);
      lcd.clear();
      pixels.setPixelColor(0, pixels.Color(250, 250, 250));
      pixels.show();
      
      pixels.setPixelColor(0, pixels.Color(0, 0, 0));
      pixels.show();
      lastdetect=millis();
    }
  }
  else if(clock.hour==0 && clock.minute == 0 && clock.second ==0)
  {
    taille=0;
  }
  if(!pause)
  {
    lcd.clear();
    lcd.print("    ");
    if(clock.hour<10)
    {
      lcd.print("0");
    }
    lcd.print(clock.hour,DEC);
    lcd.print(":");
    if(clock.minute<10)
    {
      lcd.print("0");
    }
    lcd.print(clock.minute,DEC);
    lcd.print(":");
    if(clock.second<10)
    {
      lcd.print("0");
    }
    lcd.print(clock.second,DEC);

  }
  delay(500); // pause de 500ms

}
