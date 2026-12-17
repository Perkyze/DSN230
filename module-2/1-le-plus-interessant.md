# Ce que j'ai trouvé le plus intéressant

Ce qui m'a le plus intéressé, c'est de faire communiquer deux cartes. Mon expérimentation était simple : relier deux ESP32 avec des fils.

![Deux cartes ESP32 reliées par des fils sur une table](images/deux-esp32.jpg)

*Mes deux ESP32, le 15 octobre 2026.*

## Ce que j'ai appris

Dans les diapos de la semaine 4, on voit comment brancher deux microcontrôleurs pour qu'ils s'échangent des messages. Il faut trois fils. Le TX d'une carte envoie les données, donc il va dans le RX de l'autre, qui les reçoit, et la même chose dans l'autre sens. Le troisième fil relie les GND, sinon les cartes n'ont pas la même référence électrique.

```mermaid
flowchart LR
  subgraph A[Carte A]
    TXA[TX]
    RXA[RX]
    GA[GND]
  end
  subgraph B[Carte B]
    RXB[RX]
    TXB[TX]
    GB[GND]
  end
  TXA --> RXB
  TXB --> RXA
  GA --- GB
```

Une fois les fils branchés, il reste à décider ce que les cartes s'envoient. Les deux programmes doivent utiliser la même vitesse et le même format de message.

## Ce que j'ai voulu explorer ensuite

On a eu la même question avec HandDrum : qu'est-ce que le pad envoie à l'ordinateur quand on frappe dessus? On a pris le MIDI, parce que c'est déjà ce que les instruments électroniques utilisent. Chaque frappe envoie trois octets : le type de message, la note et la force.

```cpp
void sendMidi(uint8_t status, uint8_t note, uint8_t velocity) {
  uint8_t msg[3] = { (uint8_t)(status | (MIDI_CHANNEL - 1)), note, velocity };
  Serial.write(msg, 3);
}
```

*Tiré de [handpad_buttons.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_buttons/handpad_buttons.ino).*

Ça nous a aussi permis d'accepter d'autres pads MIDI dans l'application, sans code spécial pour chacun.
