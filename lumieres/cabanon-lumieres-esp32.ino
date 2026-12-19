/*
  LES ESPRITS DU CABANON : carte lumières DMX pilotée en Bluetooth
  Carte : ESP32 (DevKit) + petit module MAX485.   Aucune bibliothèque à installer.

  Câblage :
    ESP32 GPIO17  ->  DI  du MAX485
    ESP32 GPIO4   ->  DE et RE du MAX485 (les deux broches reliées ensemble)
    ESP32 5V (VIN)->  VCC du MAX485
    ESP32 GND     ->  GND du MAX485  (et broche 1 de la prise XLR)
    MAX485 A      ->  XLR broche 3  (DATA+)   ; si rien ne s'allume, inverse A et B
    MAX485 B      ->  XLR broche 2  (DATA-)
    Ne branche PAS RO.

  Arduino IDE : carte « ESP32 Dev Module », puis Téléverser.
  Le jeu parle à la carte avec des lignes de texte :
    F<fondu_ms>:<canal_de_départ>:<valeurs en hexa>   -> nouvelle scène (fondu fait par la carte)
    Z:<canal_de_départ>:<valeurs en hexa>             -> scène de SÉCURITÉ (plein feu)
    Y:1:  sécurité désactivée  /  Y:2:  sécurité activée (réglage de l'appli)
  Si le Bluetooth est coupé plus de 20 s, la carte passe toute seule en scène de sécurité.
  PAS TESTÉ sur du vrai matériel par l'auteur : fais le test à 1 spot avant le grand jour.
*/
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

#define PIN_TX   17
#define PIN_DE    4
#define PIN_LED   2
#define NCH     256                 // nombre de canaux DMX envoyés
#define SAFE_DELAY_MS 20000         // coupure Bluetooth -> sécurité après ce délai (les joueurs se baladent)
#define SVC_UUID "0000ffe0-0000-1000-8000-00805f9b34fb"
#define CHR_UUID "0000ffe1-0000-1000-8000-00805f9b34fb"
#define RXN 2048

uint8_t dmx[NCH + 1];               // dmx[0] = start code (0)
float curV[NCH], fromV[NCH], toV[NCH];
uint8_t safeV[NCH];
bool haveSafe = false, safeDone = false, needAdv = false, safeOff = false;
volatile bool connected = false;
volatile uint32_t discAt = 0;
uint32_t fadeT0 = 0, fadeDur = 0;

volatile uint16_t rxHead = 0, rxTail = 0;
char rx[RXN];
String line;

class SrvCb : public BLEServerCallbacks {
  void onConnect(BLEServer*) { connected = true; discAt = 0; safeDone = false; digitalWrite(PIN_LED, HIGH); }
  // demande une liaison Bluetooth rapide (7,5 à 15 ms) pour réduire la latence des lumières
  void onConnect(BLEServer* s, esp_ble_gatts_cb_param_t* p) { s->updateConnParams(p->connect.remote_bda, 6, 12, 0, 400); }
  void onDisconnect(BLEServer*) { connected = false; discAt = millis(); needAdv = true; digitalWrite(PIN_LED, LOW); }
};
class RxCb : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic* c) {
    auto v = c->getValue();
    for (size_t i = 0; i < v.length(); i++) { rx[rxHead] = v[i]; rxHead = (rxHead + 1) % RXN; }
  }
};

int hexv(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' + 10; if (c >= 'A' && c <= 'F') return c - 'A' + 10; return -1; }

void applyLine(const String& s) {
  if (s.length() < 4) return;
  char kind = s[0];
  int c1 = s.indexOf(':'), c2 = s.indexOf(':', c1 + 1);
  if (c1 < 0 || c2 < 0) return;
  uint32_t fade = (kind == 'F') ? s.substring(1, c1).toInt() : 0;
  int start = s.substring(c1 + 1, c2).toInt();
  if (start < 1) start = 1;
  if (kind == 'Y') { safeOff = (start == 1); if (safeOff) { haveSafe = false; safeDone = true; } return; }  // Y:1: sécurité désactivée, Y:2: activée
  if (kind == 'Z' && safeOff) return;
  if (kind == 'Z') { memset(safeV, 0, sizeof(safeV)); haveSafe = true; }
  if (kind == 'F') { for (int i = 0; i < NCH; i++) fromV[i] = curV[i]; }
  int ch = start - 1;
  for (int i = c2 + 1; i + 1 < (int)s.length(); i += 2) {
    int h = hexv(s[i]), l = hexv(s[i + 1]);
    if (h < 0 || l < 0 || ch >= NCH) break;
    if (kind == 'F') toV[ch] = h * 16 + l; else if (kind == 'Z') safeV[ch] = h * 16 + l;
    ch++;
  }
  if (kind == 'F') { fadeT0 = millis(); fadeDur = fade; safeDone = false; }
}

void sendDMX() {
  Serial2.flush();
  Serial2.updateBaudRate(90000);     // un octet 0x00 à 90 000 bauds = le « break » DMX (~100 µs)
  Serial2.write((uint8_t)0);
  Serial2.flush();
  Serial2.updateBaudRate(250000);    // puis les données à 250 000 bauds
  Serial2.write(dmx, NCH + 1);
}

void setup() {
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_DE, OUTPUT); digitalWrite(PIN_DE, HIGH);      // le MAX485 reste en émission
  Serial2.begin(250000, SERIAL_8N2, -1, PIN_TX);
  memset(dmx, 0, sizeof(dmx));
  for (int i = 0; i < NCH; i++) { curV[i] = fromV[i] = toV[i] = 0; safeV[i] = 0; }

  BLEDevice::init("CABANON-LUM");
  BLEServer* srv = BLEDevice::createServer();
  srv->setCallbacks(new SrvCb());
  BLEService* svc = srv->createService(SVC_UUID);
  BLECharacteristic* chr = svc->createCharacteristic(CHR_UUID, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  chr->setCallbacks(new RxCb());
  svc->start();
  BLEAdvertising* adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(SVC_UUID);
  adv->setScanResponse(true);
  BLEDevice::startAdvertising();
}

void loop() {
  while (rxTail != rxHead) {
    char c = rx[rxTail]; rxTail = (rxTail + 1) % RXN;
    if (c == '\n') { applyLine(line); line = ""; }
    else if (c != '\r') { if (line.length() < 800) line += c; }
  }
  if (needAdv) { needAdv = false; delay(200); BLEDevice::startAdvertising(); }

  uint32_t now = millis();
  // coupure Bluetooth prolongée : on passe en lumière de sécurité
  if (!connected && discAt && !safeDone && haveSafe && now - discAt > SAFE_DELAY_MS) {
    for (int i = 0; i < NCH; i++) { fromV[i] = curV[i]; toV[i] = safeV[i]; }
    fadeT0 = now; fadeDur = 2000; safeDone = true;
  }
  float f = 1;
  if (fadeDur > 0) { f = (float)(now - fadeT0) / fadeDur; if (f > 1) f = 1; }
  for (int i = 0; i < NCH; i++) {
    curV[i] = fromV[i] + (toV[i] - fromV[i]) * f;
    dmx[i + 1] = (uint8_t)(curV[i] + 0.5f);
  }
  sendDMX();
  delay(15);
}
