# Ce que j'ai trouvé le plus intéressant : faire communiquer deux objets

## L'expérimentation

Mon expérimentation a été de relier deux ESP32 ensemble.

![Deux cartes ESP32 reliées par des fils sur une table](images/deux-esp32.jpg)

*Les deux ESP32 reliés par des fils, le 15 octobre 2026.*

## Ce que j'ai appris

Un microcontrôleur seul a ses entrées et ses sorties. Quand on en relie deux, la sortie de l'un devient l'entrée de l'autre : l'objet peut réagir à un autre objet, pas seulement à une personne.

La semaine 4 du module (« L'objet et le monde ») donne la règle pour une liaison série entre deux microcontrôleurs :

```mermaid
flowchart LR
  subgraph A[Carte A]
    TXA[TX : envoie]
    RXA[RX : reçoit]
    GA[GND]
  end
  subgraph B[Carte B]
    RXB[RX : reçoit]
    TXB[TX : envoie]
    GB[GND]
  end
  TXA --> RXB
  TXB --> RXA
  GA --- GB
```

- **Les fils se croisent.** Ce qu'une carte envoie (TX) doit arriver là où l'autre écoute (RX).
- **La masse (GND) est commune.** Les deux cartes ont besoin de la même référence pour lire le signal.
- **Le branchement ne suffit pas.** Les deux côtés doivent aussi s'entendre sur la vitesse et sur le sens des messages.

## Ce que j'ai eu envie d'explorer

Ce dernier point mène à une question de design : si deux objets se parlent, quelle langue choisir?

Dans HandDrum, la réponse a été le MIDI, le langage standard des instruments de musique. Une frappe tient en trois octets : le type de message, la note et la force.

```cpp
void sendMidi(uint8_t status, uint8_t note, uint8_t velocity) {
  uint8_t msg[3] = { (uint8_t)(status | (MIDI_CHANNEL - 1)), note, velocity };
  Serial.write(msg, 3);
}
```

*Extrait de [handpad_buttons.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_buttons/handpad_buttons.ino).*

Grâce à ce standard, l'application accepte aussi d'autres pads MIDI, et le pad peut parler à des logiciels de musique.
