/**
 * ============================================================
 *  AS5047P — Lecture de l'angle avec bibliothèque
 *  Plateforme : Raspberry Pi Pico  |  Arduino IDE
 *
 *  Bibliothèque utilisée :
 *    "AS5047P" de jonas-merkle
 *    Installation : Croquis → Inclure une bibliothèque → Gérer les bibliothèques
 *                   Recherchez "AS5047P" et installez.
 *
 *  Compatible aussi avec : AS5047D, AS5147, AS5147P, AS5247
 * ============================================================
 *
 *  CÂBLAGE :
 *
 *    AS5047P           Raspberry Pi Pico
 *    ──────────────────────────────────
 *    VDD  ──────────── 3.3V  (broche 36)
 *    GND  ──────────── GND   (broche 38)
 *    MISO (DO) ──────── GPIO16 (broche 21)
 *    MOSI (DI) ──────── GPIO19 (broche 25)
 *    SCK  (CLK) ─────── GPIO18 (broche 24)
 *    CSn  ──────────── GPIO17 (broche 22)  ← défini dans BROCHE_CS ci-dessous
 *
 *    Le AS5047P fonctionne en 3.3V — NE PAS connecter au 5V !
 *
 *  Moniteur Série : 115200 bauds
 * ============================================================
 */

#include <AS5047P.h>   // Bibliothèque jonas-merkle/AS5047P

// ============================================================
//    CONFIGURATION — modifiez selon votre câblage
// ============================================================
#define BROCHE_CS       17          // Broche Chip Select du capteur
#define FREQ_SPI        1000000     // Fréquence SPI en Hz (1 MHz ; max : 10 MHz)
#define INTERVALLE_MS   100         // Intervalle entre chaque affichage Série (ms)
#define OFFSET_DEGRES   0.0f        // Correction du zéro mécanique en degrés
                                    // Ex : mettez -15.0 si le capteur lit 15° à votre zéro

// ============================================================
//  Création de l'objet capteur
//  Paramètres : (broche CS, fréquence SPI)
// ============================================================
AS5047P capteur(BROCHE_CS, FREQ_SPI);


// ============================================================
//  Setup — exécuté une seule fois au démarrage
// ============================================================
void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }   // Attend la connexion USB (nécessaire sur le Pico)

  // Initialise la communication SPI avec le capteur
  // initSPI() retourne true si la communication est établie avec succès
  if (!capteur.initSPI()) {
    Serial.println("ERREUR : Impossible d'initialiser le AS5047P.");
    Serial.println("Vérifiez le câblage et la broche CS.");
    while (true) { delay(1000); }  // Bloque jusqu'à correction du problème
  }

  Serial.println("AS5047P initialisé avec succès !");
  Serial.print("Offset appliqué : ");
  Serial.print(OFFSET_DEGRES);
  Serial.println(" deg");
  Serial.println("──────────────────────────");
}


// ============================================================
//  Loop — exécuté en continu
// ============================================================
void loop() {
  // Lit l'angle en degrés avec compensation dynamique d'erreur angulaire (DAEC)
  // L'argument "true" active la compensation — utilisez "false" pour l'angle brut
  float angle = capteur.readAngleDegree(true) + OFFSET_DEGRES;

  // Maintient le résultat dans l'intervalle [0°, 360°)
  while (angle >= 360.0f) angle -= 360.0f;
  while (angle <    0.0f) angle += 360.0f;

  // Affiche dans le Moniteur Série
  Serial.print("Angle : ");
  Serial.print(angle, 2);
  Serial.println(" deg");

  delay(INTERVALLE_MS);
}
