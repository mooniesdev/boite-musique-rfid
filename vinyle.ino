#include <SPI.h>
#include <MFRC522.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// RFID
#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

// DFPlayer
SoftwareSerial mySerial(2, 3);
DFRobotDFPlayerMini player;

// Variables
String lastUID = "";
unsigned long lastReadTime = 0;
bool isPlaying = false;

void setup() {
  Serial.begin(9600);

  // RFID
  SPI.begin();
  rfid.PCD_Init();

  // DFPlayer
  mySerial.begin(9600);
  player.begin(mySerial);

  // Anti bruit démarrage
  player.volume(0);
  delay(500);
  player.stop();
  delay(200);
  player.volume(25);

  Serial.println("Pret !");
}

void loop() {

  // 🔍 Lecture carte
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {

    delay(100);

    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      uid += String(rfid.uid.uidByte[i], HEX);
    }

    Serial.println(uid);

    lastReadTime = millis(); // mise à jour du temps

    // 🔥 évite relance
    if (uid != lastUID) {
      lastUID = uid;
      isPlaying = true;

      // 🎵 MUSIQUES
      if (uid == "cbc84f48") player.play(1);
      else if (uid == "cbc85a48") player.play(2);
      else if (uid == "cbc86248") player.play(3);
      else if (uid == "cbc85d48") player.play(4);
      else if (uid == "cbc85c48") player.play(5);
      else if (uid == "cbc85b48") player.play(6);
      else if (uid == "cbc85548") player.play(7);
      else if (uid == "cbc85448") player.play(8);
      else if (uid == "cbc85348") player.play(9);
      else if (uid == "cbc85248") player.play(10);
    }
  }

  // 🔥 STOP si carte retirée
  if (isPlaying && (millis() - lastReadTime > 1000)) {
    Serial.println("Carte retiree → STOP");
    player.stop();
    lastUID = "";
    isPlaying = false;
  }
}