# Journal final : Handrum

Le Handrum, c'est un petit drum qu'on joue avec les doigts, branché à une app qui t'apprend la batterie de zéro. On l'a fait en équipe.

Le journal complet, avec toutes les photos, est dans le repo du projet : https://github.com/Perkyze/Handrum

## Contexte

Au début, on hésitait entre un pad avancé pour les gens qui font de la musique à l'ordi et un pad simple qui vient avec un jeu. Ce qui existe, c'est soit des petits pads pour producteurs, soit des instruments chers (autour de 1000 $), soit des kits jouets sans vrai jeu. Il manquait un pad à la taille des mains, pas trop cher, avec un jeu pour apprendre. On est allés là.

On a gardé l'idée « Kit map » : les pads sont placés comme sur une vraie batterie.

```
  (1)  [2]  [3]  [4]  [5]  (6)      1 tom 1   2 tom 2   3 caisse claire
           [  7  ]  [  8  ]         4 hi-hat ouvert   5 hi-hat   6 ride
                                    7 tom basse   8 grosse caisse
```

La main gauche joue 1, 2, 3 et 7 (orange). La main droite joue 4, 5, 6 et 8 (bleu).

## Diagrammes

Premier plan, en novembre : des capteurs piézo sous les pads, lus par un ESP32 qui envoie du MIDI à l'app.

```mermaid
flowchart LR
  A[Pads piézo] --> B[ESP32 DevKitC] -->|MIDI par port série| C[App : Connecter en série]
```

Ça posait deux problèmes. L'ESP32 n'a pas d'USB natif, donc il fallait se connecter en série dans l'app. Et il lit seulement 6 pads analogiques, alors qu'on en avait 8.

Version finale : des boutons à la place des piézos, et un Raspberry Pi Pico. Le Pico se branche comme un clavier USB et chaque bouton tape une touche. Il n'y a rien à installer.

```mermaid
flowchart LR
  A[8 boutons] --> B[Raspberry Pi Pico] -->|clavier USB| C[App Handrum dans le navigateur] --> D[Son]
```

## Fabrication

**Premier test.** Un bouton, deux fils et le Pico branché à l'ordi, pour voir si ça marche avant de faire les huit.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/01-test-pico.jpg" width="240">

**Première soudure.** Les huit boutons soudés au Pico. Ça marchait, mais les fils étaient trop courts et c'était dur à réparer.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/02-premiere-soudure.jpg" width="240">

**Première impression.** Les touches imprimées en 3D, avec la forme de chaque pad.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/03-premiere-impression.jpg" width="240">

**Deuxième soudure.** On a tout ressoudé avec des fils plus longs, et on a testé les touches sur les boutons.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/04-soudure.jpg" width="240">

**Assemblage.** Le boîtier imprimé en 3D, avec les boutons sur des supports et le Pico dans le coin. Les touches se posent sur le couvercle.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/05-boitier.jpg" width="240">

**Peinture.** Le boîtier en noir, puis les touches en bleu pour la main droite et en orange pour la main gauche, comme dans l'app.

<img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/06-resultat.jpg" width="240">

## L'app et l'expo

L'app tourne dans le navigateur : 24 leçons en 8 chapitres, chacune sous forme de petit jeu en trois étapes. Les pads à l'écran ont les mêmes formes et les mêmes couleurs que le vrai Handrum. Elle est en ligne : https://perkyze.github.io/Handrum/

À l'expo, le Handrum était sur un socle devant un grand écran avec deux haut-parleurs, et les gens pouvaient jouer directement.

<p>
  <img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/08-handrum.jpg" width="240">
  <img src="https://raw.githubusercontent.com/Perkyze/Handrum/main/journal/images/08-expo.jpg" width="240">
</p>
