# Cours 2 : un jeu de réaction

J'ai fait un jeu de temps de réaction sur la carte Circuit Playground d'Adafruit. Il utilise seulement ce qu'il y a déjà sur la carte : les dix lumières, les deux boutons et le haut-parleur.

## Comment on joue

Une lumière s'allume à gauche ou à droite.

- Si elle est verte, il faut appuyer sur le bouton du même côté avant qu'elle s'éteigne.
- Si elle est rouge, il ne faut toucher à rien.

Une partie dure 20 tours au maximum et s'arrête après trois erreurs. Au début, on a 900 ms pour réagir au vert. Le temps baisse à chaque tour, jusqu'à 400 ms au dernier. L'attente avant chaque lumière est aléatoire, pour qu'on ne puisse pas deviner le moment.

Après chaque tour, toute la carte clignote en vert ou en rouge avec un son. À la fin, le score s'affiche sur les dix lumières.

On peut aussi tenir les deux boutons ensemble : une seconde pour mettre le jeu en pause, cinq secondes pour recommencer.

## Le code

Le fichier complet est ici : [jeu_de_reaction.ino](jeu_de_reaction/jeu_de_reaction.ino)

Cette fonction raccourcit le temps de réaction à mesure que la partie avance :

```cpp
unsigned long getReactionTime() {
  float progress =
    (float)roundsPlayed /
    (MAX_ROUNDS - 1);

  unsigned long reactionTime =
    START_REACTION_TIME -
    (
      progress *
      (START_REACTION_TIME - MIN_REACTION_TIME)
    );

  return reactionTime;
}
```

J'ai mis les réglages (nombre d'erreurs, temps, volume) au début du fichier. Pour changer la difficulté, il suffit de modifier ces chiffres.
