# Ce que j'ai trouvé le plus difficile

Le plus difficile a été de faire communiquer la carte avec l'ordinateur pour HandDrum.

## Le problème

On avait des ESP32-DevKitC V4. Comme ils se branchent en USB, on pourrait croire que l'ordinateur peut les voir comme un clavier ou un instrument. Ce n'est pas le cas : sur cette carte, l'USB passe par une puce qui fait seulement une connexion série. L'ordinateur reçoit des données, mais il ne sait pas que ce sont des notes ou des touches.

Les boutons ont aussi un défaut. Quand on appuie, le contact rebondit pendant quelques millisecondes et la carte peut lire plusieurs pressions au lieu d'une. Avec une batterie, on entend alors la note en double.

## Ce qu'on a essayé

1. L'ESP32 envoie les notes par la connexion série et l'application web les lit. Il faut utiliser Chrome ou Edge et cliquer sur « Connect serial » pour brancher la carte.
2. Un script sur l'ordinateur lit les notes et appuie sur les touches du clavier à notre place. Il faut le lancer avant de jouer.
3. On est passés au Raspberry Pi Pico, qui peut se faire passer pour un vrai clavier USB. On le branche et ça marche dans n'importe quel programme.

Pour les rebonds, le code accepte le premier contact tout de suite, puis ignore le bouton pendant 10 ms :

```cpp
if (pressed != isDown[i] && now - changedMs[i] >= DEBOUNCE_MS) {
  isDown[i] = pressed;
  changedMs[i] = now;
  if (pressed) Keyboard.press(buttons[i].key);
  else         Keyboard.release(buttons[i].key);
}
```

*Tiré de [handpad_pico.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_pico/handpad_pico.ino).*

## Ce que je ne sais pas encore

Avec des boutons, on ne sait pas si la personne a frappé fort ou doucement. Il faudrait des capteurs piézo, mais je ne sais pas comment éviter qu'un coup sur un pad déclenche aussi celui d'à côté.

Je me demande aussi si on pourrait enlever le fil sans ajouter un délai qu'on remarque en jouant.
