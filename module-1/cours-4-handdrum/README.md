# Cours 4 : HandDrum

## Ce que j'ai fait

J'ai travaillé sur HandDrum, une batterie qui se joue avec les mains. Huit boutons sont lus par un Raspberry Pi Pico, qui se présente à l'ordinateur comme un clavier. Une application web reçoit les touches, joue les sons et enseigne la batterie sous forme de jeu.

Ce projet est devenu mon projet final, réalisé en équipe. L'image et le code ci-dessous montrent sa version de décembre.

![Écran d'accueil de HandDrum avec les huit pads](../../journal-final/images/handpad-accueil.png)

## Le code

Chaque bouton est associé à une broche du Pico et à une touche du clavier :

```cpp
Button buttons[] = {
  { 2, '2' },  // button 1  tom 1
  { 3, '3' },  // button 2  tom 2
  { 4, '4' },  // button 3  snare
  { 5, '8' },  // button 4  open hi-hat
  { 6, '9' },  // button 5  closed hi-hat
  { 7, '0' },  // button 6  ride
  { 8, 'v' },  // button 7  floor tom
  { 9, 'n' },  // button 8  kick
};
```

*Extrait de [handpad_pico.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_pico/handpad_pico.ino).*

- Code complet : https://github.com/Perkyze/Handrum
- Application : https://perkyze.github.io/Handrum/

## Ce que j'en retiens

- **Entrée, traitement, sortie.** Un doigt appuie, le Pico lit le bouton, l'application répond par un son et une image.
- **La suite.** Les étapes du projet, les diagrammes et les choix de design sont dans le [journal final](../../journal-final/README.md).
