//ajout de library
#include <Adafruit_NeoPixel.h>
#include <IRremote.h>
#include <Servo.h>

// DEFINITION DES PINS DES LED
#define LED_PIN 
// DEFINITION NOMBRE DE LED SUR LE RUBAN
#define LED_COUNT 4

#define SERVO1_PIN 5
#define SERVO2_PIN 6

// DEFINITION DES PINS DE l'INFRA ROUGE
#define IR_PIN 8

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

// Déclaration des variables servo moteur
Servo myservo1;
Servo myservo2;

// Déclaration variable pour le ruban de led
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

///////////INITIALISATION
// fonction `setup` appelée une fois au démarrage de la carte Arduino
void setup() {
  strip.begin();            // initialisation NeoPixel ruban de led
  strip.show();             // eteint le ruban de led
  strip.setBrightness(50);  // limite la luminosité ( 50 / 255 )

  Serial.begin(9600);       // initialisation moniteur serie

  Serial.println("Enabling IR");
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);   // initialisation infra rouge
  Serial.println("Enabled IR");

  randomSeed(analogRead(A2)); // initialisation nombres aléatoires

  myservo1.attach(SERVO1_PIN);
  myservo2.attach(SERVO2_PIN);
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
    if (IrReceiver.decodedIRData.command == FLECHE_HAUT) { // avancer //
      myservo1.write(90);
      myservo2.write(90);

      Serial.println("touche: FLECHE_HAUT");
      myservo1.write(180);
      myservo2.write(0);

    } else if (IrReceiver.decodedIRData.command == FLECHE_BAS) { // reculer //
      myservo1.write(90);
      myservo2.write(90);


      Serial.println("touche: FLECHE_BAS");
      myservo1.write(0);
      myservo2.write(180);
    } else if (IrReceiver.decodedIRData.command == FLECHE_GAUCHE) {
      myservo1.write(90);
      myservo2.write(90);

      Serial.println("touche: FLECHE_GAUCHE");
      myservo1.write(0);
      myservo2.write(0);

    } else if (IrReceiver.decodedIRData.command == FLECHE_DROITE) {
      myservo1.write(90);
      myservo2.write(90);

      Serial.println("touche: FLECHE_DROITE");
      myservo1.write(180);
      myservo2.write(180);
    } else if (IrReceiver.decodedIRData.command == TOUCHE_1) { // colors //
      set_pixel_color(0, 50, 0, 0);
      set_pixel_color(1, 50, 0, 0);
      set_pixel_color(2, 50, 0, 0);
      set_pixel_color(3, 50, 0, 0);
      Serial.println("touche: TOUCHE_1");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_2) {
      set_pixel_color(0, 0, 50, 0);
      set_pixel_color(1, 0, 50, 0);
      set_pixel_color(2, 0, 50, 0);
      set_pixel_color(3, 0, 50, 0);
      Serial.println("touche: TOUCHE_2");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_3) {
      set_pixel_color(0, 0, 0, 50);
      set_pixel_color(1, 0, 0, 50);
      set_pixel_color(3, 0, 0, 50);
      set_pixel_color(2, 0, 0, 50);
      Serial.println("touche: TOUCHE_3");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_4) {
      set_pixel_color(0, 50, 50, 50);
      set_pixel_color(1, 50, 50, 50);
      set_pixel_color(2, 50, 50, 50);
      set_pixel_color(3, 50, 50, 50);
      Serial.println("touche: TOUCHE_4");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_5) {
      set_pixel_color(0, 25, 25, 25);
      set_pixel_color(1, 25, 25, 25);
      set_pixel_color(2, 25, 25, 25);
      set_pixel_color(3, 25, 25, 25);
      Serial.println("touche: TOUCHE_5");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_6) {
      Serial.println("touche: TOUCHE_6");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_7) {
      Serial.println("touche: TOUCHE_7");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_8) {
      Serial.println("touche: TOUCHE_8");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_9) {
      Serial.println("touche: TOUCHE_9");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_0) {
      Serial.println("touche: TOUCHE_0");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_ETOILE) { // bouche //
      set_pixel_color(0, 0, 0, 50);
      set_pixel_color(1, 0, 0, 50);
      Serial.println("touche: TOUCHE_ETOILE");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_DIESE) { // yeux //
      set_pixel_color(2, 0, 0, 0);
      set_pixel_color(3, 0, 0, 0);
      Serial.println("touche: TOUCHE_DIESE");
    } else if (IrReceiver.decodedIRData.command == TOUCHE_OK) {

      myservo1.write(90);
      myservo2.write(90);

      Serial.println("touche: TOUCHE_OK");
      myservo1.write(90);
      myservo2.write(90);
    }
    IrReceiver.resume();
  }
}