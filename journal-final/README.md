# Journal final : HandDrum

HandDrum est une batterie qu'on joue avec les mains, sans baguettes. Il y a un objet avec huit pads, le Handpad, et une application web avec des leçons et un jeu de rythme. On l'a fait en équipe.

- L'application : https://perkyze.github.io/Handrum/
- Le code : https://github.com/Perkyze/Handrum

J'ai écrit ces entrées à la fin du projet. Pour les dates et les étapes, je me suis fié à l'historique Git et à nos documents.

## 7 novembre : choisir pour qui on le fait

Au début, on hésitait entre deux idées : un pad avancé pour les gens qui font de la musique à l'ordinateur, ou un pad plus simple qui vient avec un jeu de rythme.

On a regardé ce qui se vend déjà. Il y a beaucoup de petites grilles qu'on joue du bout des doigts, des instruments plus complets qui coûtent autour de 1 000 $, et des jouets pas chers sans vrai jeu. On n'a pas trouvé de pad de la grandeur d'une main, à prix moyen, qui vient avec un jeu. On a donc proposé de commencer par la version jeu, en gardant le MIDI pour que le pad fonctionne aussi avec les logiciels de musique.

Notre premier plan était d'utiliser des capteurs piézo, qui mesurent la force du coup :

```mermaid
flowchart LR
  A[La main frappe le pad] --> B[Capteur piézo]
  B --> C[ESP32 : mesure la force du coup]
  C --> D[Message MIDI : note et force]
  D --> E[Application web]
  E --> F[Son de batterie]
```

En faisant nos recherches, on a vu que les piézos ont quelques contraintes :

- Un ESP32 peut en lire six directement si on veut garder le Wi-Fi ou le Bluetooth. Pour plus de pads, il faut une pièce de plus ou une deuxième carte.
- Un coup fort peut produire des dizaines de volts. Il faut une résistance et une diode par capteur pour ne pas briser la carte.
- Le capteur vibre encore après le coup. Le code doit l'ignorer pendant 40 ms, sinon il compte deux coups.

## 18 au 25 novembre : le jeu et les boutons

C'est à ce moment que l'application est devenue un jeu. Il y a 24 leçons réparties dans huit lieux. Les leçons avaient cinq étapes au départ. On les a réduites à trois le 23 novembre, parce que plusieurs étapes se répétaient.

On a aussi changé les touches du clavier. Au début, c'était une rangée de lettres (A S D F J K L ;) qui n'avait aucun rapport avec la forme du pad. On les a placées comme les vrais pads, pour que la position des mains soit la même avec ou sans l'objet.

Le 25 novembre, on a ajouté un programme pour lire huit boutons-poussoirs. On perd la force du coup, mais les boutons se branchent sans résistance ni diode et les huit entrent sur une seule carte.

```mermaid
flowchart LR
  A[Le doigt appuie sur un bouton] --> B[ESP32]
  B --> C[MIDI par la connexion série]
  C --> D[Application web]
  C --> E[Script sur l'ordinateur]
  E --> F[Touche de clavier]
  F --> D
  D --> G{Au bon moment?}
  G -->|à 50 ms près| H[Perfect]
  G -->|à 120 ms près| I[Good]
  G -->|sinon| J[Miss]
```

Le script au milieu était la partie à améliorer. Il fallait le lancer avant de jouer, et quelqu'un qui essaie le pad pour la première fois ne peut pas le savoir.

## 9 et 10 décembre : le Pico et la démo

On a remplacé l'ESP32 par un Raspberry Pi Pico pour les boutons. L'ordinateur le voit comme un clavier, donc on n'a plus besoin du script.

```mermaid
flowchart LR
  A[Le doigt appuie sur un pad] --> B[Raspberry Pi Pico]
  B --> C[Touche de clavier USB]
  C --> D[Application HandDrum]
  D --> E[Son de batterie]
  D --> F[Lumière verte, jaune ou rouge à l'écran]
  F --> A
```

Pendant le jeu, la couleur à l'écran dit si on a frappé au bon moment (vert), trop tôt ou trop tard (jaune), ou si on a manqué la note (rouge). On s'en sert pour corriger le coup suivant.

On a changé la disposition des pads jusqu'à la fin. Le 9 décembre, elle ressemblait à ça :

```text
  (Tom 1) [Tom 2] [Tom basse]       [Hi-hat ouvert] [Hi-hat] (Ride)
                [ Caisse claire ]   [ Grosse caisse ]
```

Le 10 décembre, on a échangé la caisse claire et le tom basse. La caisse claire se joue maintenant avec l'index gauche, et le tom basse avec le pouce :

```text
  (Tom 1) [Tom 2] [Caisse claire]   [Hi-hat ouvert] [Hi-hat] (Ride)
                    [ Tom basse ]   [ Grosse caisse ]
```

![Écran d'accueil de HandDrum avec la disposition finale](images/handpad-accueil.png)

*L'écran d'accueil. L'orange est pour la main gauche et le bleu pour la main droite.*

Pour la démo, on a ajouté le mode « Partie rapide », où on choisit un rythme et on joue sans passer par les leçons. On peut aussi naviguer avec le pad : la ride sert à valider et le tom 1 à revenir en arrière.

![Le mode Partie rapide](images/handpad-quick-play.png)

*Le mode Partie rapide, avec le tempo et un aperçu des notes de chaque rythme.*

## Ce que je changerais

La dernière version est plus simple à utiliser que la première, parce qu'il n'y a rien à installer ni à configurer. Par contre, on a perdu la force du coup, qui faisait partie de l'idée de départ. Si on continuait le projet, j'essaierais de ramener les piézos avec une carte qui se branche aussi facilement que le Pico.
