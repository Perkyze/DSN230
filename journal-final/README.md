# Journal de bord final : HandDrum

HandDrum est une batterie qui se joue avec les mains, sans baguettes. Elle combine un objet, le **Handpad** (huit pads), et une application web qui enseigne la batterie à partir de zéro, sous forme de jeu. Le projet a été réalisé en équipe.

- Application : https://perkyze.github.io/Handrum/
- Code : https://github.com/Perkyze/Handrum

> Ces entrées ont été rédigées à la fin du projet. Les dates et les étapes viennent de l'historique Git et des documents de travail de l'époque.

| Entrée | Date | Sujet |
|---|---|---|
| [1](#entrée-1--7-novembre--pour-qui) | 7 novembre | Contexte et intention |
| [2](#entrée-2--du-18-au-25-novembre--du-pad-au-jeu) | 18 au 25 novembre | Le jeu et les boutons |
| [3](#entrée-3--9-et-10-décembre--brancher-et-jouer) | 9 et 10 décembre | Le Pico et la disposition finale |

## Entrée 1 · 7 novembre · Pour qui?

### Contextualisation

La question ouverte était : un pad avancé pour les gens qui produisent de la musique, ou un pad plus simple accompagné d'un jeu de rythme?

Notre recherche montrait un marché rempli de petites grilles pour le bout des doigts, des instruments expressifs autour de 1 000 $ et des jouets à petit prix sans vrai jeu. Il restait une place entre les trois : un objet à la taille de la main, à prix moyen et livré avec un jeu.

La proposition était de prototyper d'abord la version jeu, tout en gardant le MIDI pour que le pad reste utilisable dans un logiciel de musique.

### Premier diagramme

```mermaid
flowchart LR
  A[La main frappe le pad] --> B[Capteur piézo]
  B --> C[ESP32 : seuil, puis recherche du pic pendant 2 ms]
  C --> D[Message MIDI : note et force]
  D --> E[Application web]
  E --> F[Son de batterie]
```

### Notes de processus

- Un ESP32-DevKitC lit directement 6 pads au maximum quand le Wi-Fi ou le Bluetooth est actif. Au-delà, il faut un multiplexeur ou une deuxième carte.
- Un piézo peut produire des dizaines de volts sur un coup fort. Chaque capteur demande donc une résistance et une diode Zener pour protéger la carte.
- Un piézo continue de vibrer après le coup. Le code ignore le pad pendant 40 ms pour éviter une deuxième note.

## Entrée 2 · Du 18 au 25 novembre · Du pad au jeu

### Ce qui a changé

L'application est devenue un jeu d'apprentissage : 24 courtes leçons réparties dans 8 lieux. Le 23 novembre, les leçons sont passées de 5 étapes à 3, pour que chacune ait un rôle différent.

Le même jour, les touches du clavier ont été replacées pour imiter la disposition du pad. Dans la première version, elles formaient une simple rangée (A S D F J K L ;).

### Deuxième diagramme

Le 25 novembre, un programme pour huit boutons-poussoirs s'est ajouté. Un bouton ne mesure pas la force, mais il se branche sans résistance ni diode, et les huit tiennent sur une seule carte.

```mermaid
flowchart LR
  A[Le doigt appuie sur un bouton] --> B[ESP32 : anti-rebond de 10 ms]
  B --> C[MIDI par le port série]
  C --> D[Application web]
  C --> E[Script serial-keys]
  E --> F[Touche de clavier]
  F --> D
  D --> G{Au bon moment?}
  G -->|à 50 ms près| H[Perfect]
  G -->|à 120 ms près| I[Good]
  G -->|sinon| J[Miss]
```

### Réflexion

Ce diagramme est plus long que le premier, et c'est un signal. Le script entre la carte et l'ordinateur est une étape que la personne qui joue ne devrait pas avoir à connaître.

## Entrée 3 · 9 et 10 décembre · Brancher et jouer

### Troisième diagramme

Le Raspberry Pi Pico prend la place de l'ESP32 pour les boutons. Comme il a l'USB natif, il se présente comme un clavier et le script disparaît.

```mermaid
flowchart LR
  A[Le doigt appuie sur un pad] --> B[Raspberry Pi Pico : anti-rebond de 10 ms]
  B --> C[Touche de clavier USB]
  C --> D[Application HandDrum]
  D --> E[Son de batterie]
  D --> F[Lueur verte, jaune ou rouge selon le moment]
  F --> A
```

La flèche de retour est la partie importante : la personne voit si elle est en avance ou en retard, puis ajuste le coup suivant.

### Évolution de la disposition

Le 9 décembre, les six pads du haut et les deux du bas étaient placés ainsi :

```text
  (Tom 1) [Tom 2] [Tom basse]       [Hi-hat ouvert] [Hi-hat] (Ride)
                [ Caisse claire ]   [ Grosse caisse ]
```

Le 10 décembre, la caisse claire et le tom basse ont été échangés. La caisse claire se joue maintenant avec l'index gauche, et le tom basse avec le pouce :

```text
  (Tom 1) [Tom 2] [Caisse claire]   [Hi-hat ouvert] [Hi-hat] (Ride)
                    [ Tom basse ]   [ Grosse caisse ]
```

![Écran d'accueil de HandDrum avec la disposition finale du Handpad](images/handpad-accueil.png)

*L'écran d'accueil : orange pour la main gauche, bleu pour la main droite, et des touches placées comme les pads.*

### Penser à la démonstration

Le mode « Partie rapide » a été ajouté le 9 décembre pour les démos : une personne qui découvre le projet peut jouer tout de suite, sans passer par les leçons. Deux pads servent aussi à naviguer dans les écrans. La ride valide et le tom 1 revient en arrière, donc on peut garder les mains sur l'objet.

![Mode Partie rapide de HandDrum avec un aperçu de chaque rythme](images/handpad-quick-play.png)

*Partie rapide : chaque rythme montre son tempo et un aperçu de ses notes.*

## Bilan

D'un diagramme à l'autre, le projet est devenu plus simple pour la personne qui joue. Le compromis : les boutons du Pico ne demandent aucune configuration, mais ils ne captent pas la force du coup, qui faisait partie de l'idée de départ.

La suite logique serait de revenir aux piézos avec une carte qui a l'USB natif, pour retrouver l'expressivité et garder le « brancher et jouer ».
