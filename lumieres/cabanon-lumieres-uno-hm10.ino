/*
  LES ESPRITS DU CABANON : carte lumières DMX (OPTION Arduino Uno + module Bluetooth HM-10 + shield DMX)
  Bibliothèque à installer : « DmxSimple » (Gestionnaire de bibliothèques de l'Arduino IDE).

  À VÉRIFIER SELON TON SHIELD : DmxSimple envoie le DMX sur la broche 3 par défaut. Regarde la fiche de ton
  shield : si son signal DMX arrive sur une autre broche (souvent 2, 3 ou 4), change DMX_PIN, et mets son
  cavalier « DE/RE » sur émission. S'il utilise le port série matériel (broches 0/1), prends plutôt la carte ESP32.

  HM-10 : le module doit être un HM-10 (Bluetooth basse consommation), PAS un HC-05/HC-06.
    HM-10 VCC -> 5V   GND -> GND
    HM-10 TXD -> Arduino broche 10 (RX logiciel)
    HM-10 RXD <- Arduino broche 11 (TX logiciel) À TRAVERS un pont diviseur 1 kΩ / 2 kΩ (le HM-10 est en 3,3 V)
  Une fois : renomme le module en « CABANON-LUM » (commande AT+NAMECABANON-LUM avec un moniteur série à 9600).

  Même protocole que la carte ESP32 :
    F<fondu_ms>:<canal_de_départ>:<hexa>   Z:<canal_de_départ>:<hexa> (scène de sécurité)
  PAS TESTÉ sur du vrai matériel par l'auteur : fais le test à 1 spot avant le grand jour.
  Limites : 64 canaux ; le logiciel série à 9600 bauds peut perdre des octets pendant l'envoi DMX.
*/
#include <SoftwareSerial.h>
#include <DmxSimple.h>

#define DMX_PIN 3
#define NCH 64
#define SAFE_DELAY_MS 4000

SoftwareSerial bt(10, 11);          // RX, TX
float curV[NCH], fromV[NCH], toV[NCH];
uint8_t safeV[NCH];
bool haveSafe = false, safeDone = false, safeOff = false;
unsigned long fadeT0 = 0, fadeDur = 0, lastRx = 0;
String line;

int hexv(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' + 10; if (c >= 'A' && c <= 'F') return c - 'A' + 10; return -1; }

void applyLine(const String& s) {
  if (s.length() < 4) return;
  char kind = s[0];
  int c1 = s.indexOf(':'), c2 = s.indexOf(':', c1 + 1);
  if (c1 < 0 || c2 < 0) return;
  unsigned long fade = (kind == 'F') ? s.substring(1, c1).toInt() : 0;
  int start = s.substring(c1 + 1, c2).toInt(); if (start < 1) start = 1;
  if (kind == 'Y') { safeOff = (start == 1); if (safeOff) { haveSafe = false; safeDone = true; } return; }
  if (kind == 'Z' && safeOff) return;
  if (kind == 'Z') { for (int i = 0; i < NCH; i++) safeV[i] = 0; haveSafe = true; }
  if (kind == 'F') for (int i = 0; i < NCH; i++) fromV[i] = curV[i];
  int ch = start - 1;
  for (int i = c2 + 1; i + 1 < (int)s.length(); i += 2) {
    int h = hexv(s[i]), l = hexv(s[i + 1]);
    if (h < 0 || l < 0 || ch >= NCH) break;
    if (kind == 'F') toV[ch] = h * 16 + l; else if (kind == 'Z') safeV[ch] = h * 16 + l;
    ch++;
  }
  if (kind == 'F') { fadeT0 = millis(); fadeDur = fade; safeDone = false; }
}

void setup() {
  DmxSimple.usePin(DMX_PIN);
  DmxSimple.maxChannel(NCH);
  for (int i = 0; i < NCH; i++) { curV[i] = fromV[i] = toV[i] = 0; safeV[i] = 0; DmxSimple.write(i + 1, 0); }
  bt.begin(9600);
  lastRx = millis();
}

void loop() {
  while (bt.available()) {
    char c = bt.read(); lastRx = millis();
    if (c == '\n') { applyLine(line); line = ""; }
    else if (c != '\r') { if (line.length() < 300) line += c; }
  }
  unsigned long now = millis();
  // plus aucune donnée depuis longtemps (liaison coupée) : lumière de sécurité
  if (!safeDone && haveSafe && now - lastRx > 15000) {
    for (int i = 0; i < NCH; i++) { fromV[i] = curV[i]; toV[i] = safeV[i]; }
    fadeT0 = now; fadeDur = 2000; safeDone = true;
  }
  float f = 1;
  if (fadeDur > 0) { f = (float)(now - fadeT0) / fadeDur; if (f > 1) f = 1; }
  for (int i = 0; i < NCH; i++) {
    curV[i] = fromV[i] + (toV[i] - fromV[i]) * f;
    DmxSimple.write(i + 1, (uint8_t)(curV[i] + 0.5f));
  }
  delay(20);
}
