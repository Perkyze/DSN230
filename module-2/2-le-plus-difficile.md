# Ce que j'ai trouvé le plus difficile : faire parler la carte et l'ordinateur

## Le défi

Relier deux cartes est une chose. Faire en sorte qu'un ordinateur comprenne une carte en est une autre, et c'est ce que HandDrum demandait.

## Ce qui est difficile à comprendre

Un port USB ne garantit pas qu'une carte peut se présenter comme un clavier ou un instrument. Sur nos ESP32-DevKitC V4, il passe par une puce de conversion série. L'ordinateur voit donc un port série, pas un clavier ni un appareil MIDI.

Le bouton a aussi une difficulté cachée. Un contact mécanique rebondit : une seule pression peut être lue comme plusieurs. Sur une batterie, cela donne des notes en double.

## Comment nous avons contourné le problème

| Étape | Solution | Limite |
|---|---|---|
| 1 | L'ESP32 envoie du MIDI par le port série, et l'application web le lit | Il faut cliquer sur « Connect serial » dans Chrome ou Edge |
| 2 | Un script sur l'ordinateur transforme ces messages en touches de clavier | Il faut lancer le script avant de jouer |
| 3 | Un Raspberry Pi Pico, qui a l'USB natif, se présente directement comme un clavier | Un bouton ne mesure pas la force de la frappe |

Pour les rebonds, le code réagit au premier contact, puis ignore les changements pendant 10 ms. La frappe n'est donc pas retardée :

```cpp
if (pressed != isDown[i] && now - changedMs[i] >= DEBOUNCE_MS) {
  isDown[i] = pressed;
  changedMs[i] = now;
  if (pressed) Keyboard.press(buttons[i].key);
  else         Keyboard.release(buttons[i].key);
}
```

*Extrait de [handpad_pico.ino](https://github.com/Perkyze/Handrum/blob/5f1d639/firmware/handpad_pico/handpad_pico.ino).*

La leçon : le choix de la carte est aussi un choix d'expérience utilisateur. Avec le Pico, on branche et on joue.

## Les questions qui restent

- Comment capter la force de la frappe avec des piézos, sans qu'un coup sur un pad déclenche le pad voisin?
- Peut-on passer au sans-fil sans que le délai se sente en jouant?
- Quelle surface donne un bon rebond sous la main sans faire mal?
