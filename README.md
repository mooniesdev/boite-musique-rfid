# Boîte à musique vinyle RFID

Une boîte à musique façon tourne-disque : des mini-vinyles faits main,
chacun équipé d'un tag RFID. On pose le vinyle sur la boîte, la musique
associée se lance. On le retire, elle s'arrête.

## Fonctionnement

1. Le lecteur RFID (MFRC522) lit l'UID du tag collé sous le vinyle
2. L'UID est associé à une piste MP3 stockée sur la carte micro-SD
   du DFPlayer Mini, qui la joue sur le haut-parleur amplifié
3. Si le vinyle est retiré (aucune lecture pendant 1 seconde),
   la musique s'arrête automatiquement (timeout non bloquant via `millis()`)

## Détails techniques

- **10 vinyles / 10 musiques** mappés par UID
- Anti-« pop » sonore au démarrage : volume à 0, stop, puis remontée
  progressive du volume
- Détection de retrait sans capteur supplémentaire, uniquement par
  timeout de lecture RFID

## Matériel

| Composant | Rôle |
|---|---|
| Arduino (Uno/Nano) | Microcontrôleur |
| MFRC522 | Lecteur RFID (SPI) |
| DFPlayer Mini | Lecture MP3 + carte micro-SD |
| Haut-parleur + ampli | Sortie audio |

## Bibliothèques

- `MFRC522`
- `DFRobotDFPlayerMini`
- `SoftwareSerial`
