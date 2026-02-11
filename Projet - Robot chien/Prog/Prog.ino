//ajout de library
#include <IRremote.h>
#include <Adafruit_NeoPixel.h>
#include <Servo.h>

// DEFINITION DES PINS INFRA ROUGE
#define IR_PIN 8

// DEFINITION DES PINS LED
#define LED_PIN A0

// DEFINITION NOMBRE DE LED
#define LED_COUNT 3

// DEFINITION DES PINS SERVO MOTEUR
#define SERVO1_PIN 5
#define SERVO2_PIN 6
#define SERVO3_PIN 3
#define SERVO4_PIN 4

// DEFINITION DES BOUTONS DE LA TELECOMMANDE
#define FLECHE_HAUT 0x46
#define FLECHE_BAS 0x15
#define FLECHE_GAUCHE 0x44
#define FLECHE_DROITE 0x43
#define TOUCHE_1 0x16
#define TOUCHE_2 0x19
#define TOUCHE_3 0xD
#define TOUCHE_4 0xC
#define TOUCHE_5 0x18
#define TOUCHE_6 0x5E
#define TOUCHE_7 0x8
#define TOUCHE_8 0x1C
#define TOUCHE_9 0x5A
#define TOUCHE_0 0x52
#define TOUCHE_ETOILE 0x42
#define TOUCHE_DIESE 0x4A
#define TOUCHE_OK 0x40


// Déclaration variable pour le ruban de led
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

// Déclaration variable pour les servo moteurs
Servo myservo1;
Servo myservo2;
Servo myservo3;
Servo myservo4;


///////////INITIALISATION
// fonction `setup` appelée une fois au démarrage de la carte Arduino
void setup() {
  // initialisation moniteur serie
  Serial.begin(9600);

  // initialisation infra rouge
  Serial.println("Enabling IR");
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  Serial.println("Enabled IR");

  // initialisation servo moteurs
  myservo1.attach(SERVO1_PIN);
  myservo2.attach(SERVO2_PIN);
  myservo3.attach(SERVO3_PIN);
  myservo4.attach(SERVO4_PIN);
  
  // Initialisation ruban de leds
  strip.begin();            
  strip.show();             // eteint les leds
  strip.setBrightness(50);  // limite la luminosité à 50 / 255
}
/////////// FIN D'INITIALISATION


// fonction pour allumer une led du ruban à une couleur (defini sur 3 canaux rouge, vert, bleu)
void set_pixel_color(int i, int r, int b, int v) {
  strip.setPixelColor(i, strip.Color(r, v, b));
  strip.show();
}


// Fonction `loop` appelée en boucle apres la fonction `setup`
void loop() {
  // condition : si une info est reçue par le capteur infrarouge
  if (IrReceiver.decode()) {
    //        IrReceiver.printIRResultShort(&Serial);
    if (IrReceiver.decodedIRData.command == FLECHE_HAUT) {
      Serial.println("touche: FLECHE_HAUT");
      myservo1.write(0);
      myservo2.write(180);

    } else if (IrReceiver.decodedIRData.command == FLECHE_BAS) {
      Serial.println("touche: FLECHE_BAS");
      myservo1.write(180);
      myservo2.write(0);


    } else if (IrReceiver.decodedIRData.command == FLECHE_GAUCHE) {
      Serial.println("touche: FLECHE_GAUCHE");
      myservo1.write(0);
      myservo2.write(0);

    } else if (IrReceiver.decodedIRData.command == FLECHE_DROITE) {
      Serial.println("touche: FLECHE_DROITE");
      myservo1.write(180);
      myservo2.write(180);


    } else if (IrReceiver.decodedIRData.command == TOUCHE_1) {
      Serial.println("touche: TOUCHE_1");
      set_pixel_color(0, 250, 0, 0);
      set_pixel_color(2, 250, 0, 0);


    } else if (IrReceiver.decodedIRData.command == TOUCHE_2) {
      Serial.println("touche: TOUCHE_2");
      myservo3.write(70);
      delay(1000);
      myservo3.write(110);


    } else if (IrReceiver.decodedIRData.command == TOUCHE_3) {
      Serial.println("touche: TOUCHE_3");
      myservo4.write(120);
      delay(1000);
      myservo4.write(70);
      delay(1000);
      myservo4.write(90);


    } else if (IrReceiver.decodedIRData.command == TOUCHE_4) {
      Serial.println("touche: TOUCHE_4");
      set_pixel_color(0, 0, 250, 0);
      set_pixel_color(2, 0, 250, 0);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_5) {
      Serial.println("touche: TOUCHE_5");   
      set_pixel_color(0, 0, 0, 250);
      set_pixel_color(2, 0, 0, 250);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_6) {
      Serial.println("touche: TOUCHE_6");
      set_pixel_color(0, 250, 250, 0);
      set_pixel_color(2, 250, 250, 0);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_7) {
      Serial.println("touche: TOUCHE_7");
      set_pixel_color(0, 0, 250, 250);
      set_pixel_color(2, 0, 250, 250);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_8) {
      Serial.println("touche: TOUCHE_8");
      set_pixel_color(0, 250, 0, 250);
      set_pixel_color(2, 250, 0, 250);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_9) {
      Serial.println("touche: TOUCHE_9");
      set_pixel_color(0, 250, 250, 250);
      set_pixel_color(2, 250, 250, 250);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_0) {
      Serial.println("touche: TOUCHE_0");
      set_pixel_color(0, 0, 0, 0);
      set_pixel_color(2, 0, 0, 0);

    } else if (IrReceiver.decodedIRData.command == TOUCHE_ETOILE) {
      Serial.println("touche: TOUCHE_ETOILE");

    } else if (IrReceiver.decodedIRData.command == TOUCHE_DIESE) {
      Serial.println("touche: TOUCHE_DIESE");

    } else if (IrReceiver.decodedIRData.command == TOUCHE_OK) {
      Serial.println("touche: TOUCHE_OK");
      myservo1.write(90);
      myservo2.write(90);
    }
    IrReceiver.resume();
  }
}