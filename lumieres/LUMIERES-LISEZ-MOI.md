# 💡 Lumières du cabanon (DMX par Bluetooth)

Facultatif. Si la carte n'est pas là ou tombe en panne, **le jeu marche exactement pareil, sans lumière**.

```
Tablette (Chrome, Android)  --Bluetooth-->  carte ESP32 + MAX485  --câble XLR-->  spot 1 -> spot 2 -> ...
```

Rien n'a pu être testé sur du vrai matériel avant l'envoi. Fais l'essai à 1 spot (étape 5) bien avant le 31.

## 1. À acheter (tu as déjà l'ESP32)

| Pièce | Environ |
|---|---|
| Module **MAX485** (petite carte « TTL to RS485 ») | 2 à 3 € |
| Prise **XLR 3 broches mâle** à souder, ou un vieux câble DMX/micro à couper | 3 à 5 € |
| Fils Dupont, batterie externe USB 5 V | déjà là ? |

Prix indicatifs, non vérifiés. Pas de shield DMX : l'ESP32 a le Bluetooth intégré. L'Arduino Uno marche aussi (croquis `cabanon-lumieres-uno-hm10.ino`) mais il lui faut un module Bluetooth **HM-10** et un shield DMX : plus cher.

## 2. Câblage ESP32 → MAX485 → XLR

| ESP32 | MAX485 | Prise XLR |
|---|---|---|
| GPIO 17 | DI | |
| GPIO 4 | DE **et** RE (reliés ensemble) | |
| 5V (broche VIN) | VCC | |
| GND | GND | broche 1 (masse) |
| | A | broche 3 |
| | B | broche 2 |
| *(ne rien brancher)* | RO | |

Si rien ne s'allume au test : **inverse A et B**.
Dans le dernier spot de la chaîne, mets un bouchon 120 Ω (ou le commutateur « terminaison » du spot) si des spots clignotent bizarrement.

## 3. Mettre le programme dans la carte

Il faut un **ordinateur** et un câble USB qui transmet les données (pas un câble de charge seule). Aucun programmateur à acheter.
1. Installe l'application **Arduino IDE** (gratuite).
2. Ajoute les cartes ESP32 : Fichier → Préférences → « URL de gestionnaire de cartes » : `https://espressif.github.io/arduino-esp32/package_esp32_index.json`, puis Outils → Gestionnaire de cartes → cherche « esp32 » et installe.
3. Branche la carte. Si l'ordinateur ne la voit pas, installe le pilote CP2102 ou CH340 (selon la puce écrite sur la carte).
4. Ouvre `cabanon-lumieres-esp32.ino`, Outils → Carte : **ESP32 Dev Module**, choisis le port, puis **Téléverser**. Si ça reste bloqué sur « Connexion… », maintiens le bouton **BOOT** de la carte jusqu'au début du transfert.
5. La carte annonce un Bluetooth nommé **CABANON-LUM**. La LED bleue s'allume quand la tablette est reliée.

## 4. Régler les spots

Sur chaque spot (menu ou petits interrupteurs) :
- mets-le en **mode DMX** (pas en couleur manuelle ni en programme auto/son) ;
- donne à chaque spot sa propre adresse (écran `d.xxx`). Tes spots (LED 7×12 W RGBW) ont **8 canaux** : 6 spots possibles : salle 1 = `d.001` et `d.025`, salle 2 = `d.009`, `d.017` et `d.033`, **salle 3 = `d.041`** (spot de victoire). On espace de 8. Un spot absent ne gêne rien.

**Trouver à quoi sert chaque canal (spots sans notice)** : mets le spot sur le plus petit mode (3CH si possible) et sur l'adresse 1. Dans le jeu : ⚙ → 💡 Lumières → **🔧 Testeur de canaux**. Bouge les curseurs 1 à 8 un par un et note ce que chacun fait. Exemples fréquents : 3CH = R,G,B · 6CH = D,R,G,B,strobe,programme · 7CH = D,R,G,B,strobe,programme,vitesse. Écris ensuite le résultat dans la ligne du spot, en mettant un chiffre fixe `0` sur les canaux strobe/programme, par exemple `1:1:D,R,G,B,0,0`. Pour tes spots à 8 canaux, les canaux mesurés au testeur sont : 1 dimmer, 2 flash, 3 fade, 4 vide, 5 rouge, 6 vert, 7 bleu, 8 blanc.

## 5. Réglages dans le jeu (⚙ → 💡 Lumières)

1. Coche **Activer les lumières**.
2. Dans **Tes spots**, écris une ligne par spot : `salle:adresse:canaux`. Par défaut :
```
1:1:D,0,0,0,R,G,B,W
2:9:D,0,0,0,R,G,B,W
2:17:D,0,0,0,R,G,B,W
1:25:D,0,0,0,R,G,B,W
2:33:D,0,0,0,R,G,B,W
3:41:D,0,0,0,R,G,B,W
```
 = 2 spots dans la salle 1, 3 dans la salle 2, 1 dans la salle 3 (D = dimmer mis à fond, les `0` = flash, fade et canal vide laissés à zéro, W = LED blanche). Canaux possibles : R,G,B · R,G,B,W · D,R,G,B · D seul (projecteur à un canal). Un chiffre fixe est possible : `255,R,G,B`. Le **spot UV de la salle 3 n'est pas dans le DMX** : branche-le directement sur une prise, toujours allumé.
3. **🔗 Connecter les lumières** → choisis **CABANON-LUM**. À refaire à chaque ouverture de la page (bouton aussi sur l'écran d'accueil).
4. Teste : 🔴 🟢 🔵 ⚪ 🌑, puis **🔦 Un spot à la fois** pour vérifier chaque adresse. **↩ Auto** pour revenir au jeu.
5. Lance l'**🧪 Assistant de test du matériel** (juste en dessous, voir ci-dessous), puis le **✔ Check avant partie**.

### 🧪 L'assistant de test (16 étapes, à faire une fois tout branché)

Dans ⚙ → 💡 Lumières → **🧪 Assistant de test du matériel**. Pour chaque étape : ▶ Lancer, puis ✅ OK, ❌ Pas bon (affiche quoi vérifier) ou ⏭ Passer. À la fin, **📋 Copier** donne la liste des résultats. Monte le volume de la tablette : plusieurs étapes jouent du son.

1. Liaison Bluetooth · 2. Plein feu (sécurité) · 3. Un spot à la fois (adresses) · 4. Couleurs rouge/vert/bleu/blanc · 5. Montée du rouge en 20 s, avec le son de montée (paliers ?) · 6. Jamais noir · 7. Cœur qui bat, **son + vibration + flash** qui accélèrent (le flash doit tomber sur le son) · 8. Cœur : le vrai fichier son · 9. Effets avec sons (indice, souffle de Louis, sang + coups, réussite + porte, or + gong) · 10. Défaite (son, noir 3,5 s, puis blanc) · 11. Victoire (spot de la salle 3) · 12. Coupure Bluetooth : plein feu après ~20 s (à la main) · 13. Portée en marchant dans les 3 salles, cœur avec son · 14. Avec la sono Bluetooth : ambiance + cœur pendant 90 s · 15. Salle 3 : rébus lisible en rouge + UV.

Si une étape est ❌, le **🔧 Testeur de canaux** sert à corriger l'ordre des canaux.

## 6. Le scénario lumineux

| Moment | Lumière |
|---|---|
| Avant la partie | blanc chaud doux (rien n'a commencé) |
| Briefing | blanc rosé qui respire, avec un peu de rouge |
| La partie avance | du rouge-orangé au rouge sang et cramoisi, plus intense à chaque étape. Les nuances dérivent lentement, différemment dans chaque salle |
| En permanence | l'intensité monte et descend, plus ou moins fort : jamais de noir total (réglage « Luminosité minimum ») |
| Salle active | la salle où ils jouent est la plus lumineuse, les autres restent basses mais visibles |
| Battements de cœur | flash rouge **doux**, d'intensité variable, au même instant que le son et la vibration de la tablette |
| Moins de 4 min 15 | tout en rouge vif, de plus en plus intense et agité |
| Voix de Louis | éclat rouge qui vacille |
| Épreuve réussie | court flash blanc puis éclat rouge-orangé vif, puis retour au rouge |
| Indice | lueur rouge clair (Jeanne) |
| Brouillage, noirs de l'écran | rouge très sombre, jamais noir |
| Montée finale | rouge qui grimpe, flash blanc, puis très sombre |
| Libération | or chaud qui respire (le seul moment qui n'est pas rouge) |
| Défaite | **noir complet 3,5 s**, puis blanc qui reste (pour sortir) |
| Pause | blanc chaud, pour se déplacer |

Pour changer : ⚙ → 💡 Lumières → **Scènes (avancé)**, par exemple `{"surge":{"c":[255,200,90]}}` pour une réussite en or. c = [R,V,B], lvl = intensité 0 à 1, uv = niveau UV.

## 7. Pendant la partie (téléphone MJ)

- Onglet **Esprit → 💡 Lumières** : éclair, rouge sang, Louis, lueur de Jeanne, succès, très sombre 15 s.
- **🔆 PLEIN FEU** (aussi dans l'onglet 🎬 Fin) : allume tout en blanc et reste ainsi jusqu'à **↩ Lumières en automatique**.
- Un bandeau rouge sur le téléphone MJ te prévient si les lumières sont déconnectées. La tablette retente seule toutes les quelques secondes.

## 8. Sécurité

- Les flashs de battement sont doux (fondus) et restent sous 3 par seconde, sans stroboscope.
- Si le Bluetooth est coupé plus de 20 s, la carte passe seule en **plein feu** (scène de sécurité envoyée à la connexion). Les lumières DMX sont les seules lumières des salles 1 et 2 : garde donc une lampe de poche à portée, et une petite lampe ordinaire dans la salle 3 (le spot UV n'éclaire presque pas).
- Garde une lampe de poche et ne bloque jamais une sortie. Pas de fumée ni de bougie.

## 9. Si ça ne marche pas

| Problème | À essayer |
|---|---|
| CABANON-LUM n'apparaît pas | carte alimentée ? tablette sous Chrome (pas Firefox) ? Bluetooth et localisation de la tablette activés ? |
| Relié mais rien ne s'allume | inverser A et B ; vérifier GPIO 4 et 17 ; adresse et mode du spot ; câble XLR |
| Mauvaises couleurs | revoir les canaux de la ligne du spot selon le mode d'emploi du spot |
| Un seul spot réagit | espacement des adresses : 8 canaux → d.001, d.009, d.017 |
| L'enceinte sono se coupe | la tablette gère mal 2 appareils Bluetooth : essaie de relier la carte avant l'enceinte, ou branche la sono par câble |
| Pas de Bluetooth du tout | joue sans lumière : désactive « Activer les lumières » |

## Rendre les lumières plus sombres
Réglages → 💡 Lumières :
- **Luminosité maximum** (de 2 à 100 %) : plafond de toutes les scènes.
- **Luminosité minimum** (0 à 40 %) : plancher en jeu (jamais noir).
- **Niveau « très sombre »** (1 à 30 %, 14 par défaut) : rouge de veille et « noir de peur » (bouton 🌑 du tel MJ). Baisse-le à 3–5 % pour une obscurité presque totale ; en dessous de 2 %, certains spots scintillent ou s'éteignent (limite du DMX à bas niveau).

## Le spot de la salle 3 (victoire + réaction aux sons)
- Il est **éteint au repos**. Il **réagit aux sons** (ambiance, cœur, effets) : plus c'est fort, plus il s'allume en rouge, jusqu'à ~70 %. Réglage « Spot salle 3 : réaction aux sons » dans ⚙ → 💡 Lumières (0 = jamais).
- À chaque **« boom »** (impact, claquement, coup), il fait un **flash rouge** à pleine puissance.
- **Victoire** : flash blanc, puis les salles 1 et 2 restent très sombres 20 s pendant que le spot de la salle 3 monte doucement en rouge en respirant. Ensuite **les 3 salles passent à l'or doux** jusqu'à la fin.
- Plein feu de sécurité, blanc de fin de défaite et tests : il s'allume aussi. Noir de défaite : éteint.
- Test : bouton 🎆 dans les réglages lumières, ou « 🎆 Victoire (test lumière) » sur le tel MJ.

## Fiche des adresses (jour J)
⚙ → 💡 Lumières affiche, pour chaque spot, la salle, la lettre et l'adresse `d.xxx` à régler sur son afficheur (calculée d'après tes lignes).

## Plein feu automatique (option)
⚙ → 💡 Lumières → case **« Plein feu automatique si le Bluetooth est coupé plus de 20 s »** (cochée par défaut). Décochée : les spots gardent leur dernière lumière et le jeu continue normalement. Pour que le changement soit pris en compte tout de suite par la carte, **re-téléverse le programme** `.ino` (nouvelle commande `Y:`). Sans re-téléversement, éteins puis rallume la carte après avoir décoché.

## Autre modèle : LOTRONIC COMBOPAR-FX (13 canaux)
⚙ → 💡 Lumières → **Modèle de spot** → « LOTRONIC COMBOPAR-FX · 13 canaux » : l'appli remplace les lignes des spots et la fiche des adresses (`A.001`, `A.014`, `A.027`, `A.040`, `A.053`, `A.066`, espacées de 13).
**Centre = rouge fixe** (jamais éteint, réglable : « Rouge fixe au centre », 20 % par défaut ; éteint en salle 3 sauf victoire/sons ; or à la fin de la victoire). **Les effets passent sur les 3 LED « 2 »** et l'anneau.
Canaux : 1 dimmer · 2-5 LED centrale R,V,B,Blanc · 6-9 trois LED R,V,B,Blanc · 10 anneau blanc · 11 modes auto (**0**) · 12 vitesse (0) · 13 flash (0, sauf le stroboscope du sursaut, 0,8 s).
Effets renforcés : l'anneau blanc pulse sur le cœur, monte pendant la montée finale et s'allume sur les sursauts, indices, Louis et le sang ; double flash sur les impacts ; vrai stroboscope sur le sursaut.
Sur chaque spot : MENU → Addr → adresse `A.xxx` puis mode 13 canaux. Mets r1, g1, b1, u1, r2, g2, b2, u2, u3 à 12. N'utilise pas ASC, ACC, FAde, SOUF.
En ambiance rouge, l'anneau blanc reste éteint ; il ne s'allume que sur les flashs blancs, le plein feu et l'accueil.

## Mode 26 canaux : les tourbillons (le plus spectaculaire)
⚙ → 💡 Lumières → Modèle « LOTRONIC COMBOPAR-FX · 26 canaux (tourbillons) ». Chaque spot passe en mode **26 canaux** (MENU → Addr → 26). Adresses espacées de 26 : `A.001`, `A.027`, `A.053`, `A.079`, `A.105`, `A.131`.
Canaux : 1 dimmer · 2-5 centre RVB+blanc (rouge fixe) · 6-9, 10-13, 14-17 les 3 têtes RVB+blanc · 18-23 les 6 LED blanches de l'anneau · 24-25 modes auto (0) · 26 flash.
Effets : sur Louis, le sang, les « surge », les indices, la lueur de Jeanne, la montée finale (qui accélère) et la victoire, les têtes et l'anneau **s'allument à tour de rôle en tournant**. Jeu normal : rotation lente et discrète, plus rapide en fin de partie.
⚠️ **Il faut re-téléverser le programme `cabanon-lumieres-esp32.ino`** (il envoie maintenant 256 canaux au lieu de 128 : 6 spots × 26 = 156 canaux). Si la lumière saccade (beaucoup de données en Bluetooth), repasse sur le modèle 13 canaux.

## Latence (lumière en retard sur le son)
- Le bouton « 💡 Lumières reliées ✓ · NN ms » affiche le temps d'écriture Bluetooth mesuré (≈ 50-150 ms normal ; plus de 400 ms = Bluetooth saturé).
- Certaines scènes montent lentement **exprès** (accueil 2 s, jeu 2,5 s) : ce n'est pas de la latence.
- Le programme de la carte demande maintenant au téléphone une liaison rapide (7,5-15 ms) : **re-téléverse `cabanon-lumieres-esp32.ino`**.
- Si le retard persiste : rapproche la tablette de la carte, évite les autres appareils Bluetooth, passe en 13 canaux.

## 🧪 Test complet en 1 clic (≈ 2 min)
Tel MJ → onglet « esprit » → **🧪 TEST COMPLET**, ou tablette ⚙ → 💡 → « Test complet 2 min ». Impossible pendant une partie.
Il enchaîne : toutes les ambiances de lumière (veille, accueil, brief, pause, 4 étapes de jeu, cœur qui accélère, montée finale), les effets (impact, sang, indice, réussite, Louis, sursaut + stroboscope, blackout, bip, grondement), **tous les sons** de la bibliothèque (💡 = avec lumière), le plein feu de sécurité, la défaite et la victoire (salle 3 rouge puis or).
Pendant le test, le tel MJ affiche l'étape ; **⚠ Problème ici** note l'étape en cours. Un son qui ne démarre pas est signalé automatiquement. À la fin : « Tout est bon » ou la liste « à revoir » (aussi dans le journal).
