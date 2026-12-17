# Cours 4 : HandDrum

J'ai travaillé sur HandDrum, une batterie qu'on joue avec les mains. C'est devenu notre projet final d'équipe.

Il y a huit boutons branchés sur un Raspberry Pi Pico. L'ordinateur voit le Pico comme un clavier, donc chaque bouton envoie une touche. Notre application web reçoit la touche, joue le son et s'en sert pour un jeu qui montre à jouer de la batterie.

La capture et le code viennent de la version de décembre.

![Écran d'accueil de HandDrum avec les huit pads](../../journal-final/images/handpad-accueil.png)

Voici la partie du code du Pico qui dit quelle touche envoyer pour chaque bouton. Le premier chiffre est la broche, le deuxième élément est la touche.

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

- Fichier complet : [handpad_pico.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_pico/handpad_pico.ino)
- Tout le code : https://github.com/Perkyze/Handrum
- L'application : https://perkyze.github.io/Handrum/

La suite du projet est dans le [journal final](../../journal-final/README.md).
