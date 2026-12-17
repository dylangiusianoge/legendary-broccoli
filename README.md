# Le Rituel de Minuit

Escape game fait maison pour le réveillon du 31 décembre : tablette des joueurs, téléphone du maître du jeu, voix, sons et documents à imprimer.

## Ce que contient ce dossier

| Fichier | Rôle |
|---|---|
| `index.html` | L'app : tablette des joueurs **et** téléphone du maître du jeu |
| `documents-a-imprimer-esprits-du-cabanon.pdf` | Tous les papiers à imprimer |
| `sons/` | Les 20 sons et ambiances |
| `voix.json` | Les voix enregistrées (à garder !) |
| `lumieres/` | Lumières DMX facultatives : programme de la carte ESP32 et mode d'emploi |
| `sw.js`, `manifest.webmanifest`, `icon-*.png` | Fonctionnement hors ligne + icône sur l'écran d'accueil |

## Mettre en ligne sur GitHub Pages (gratuit, sans rien installer)

1. Connecte-toi sur **github.com** (ou crée un compte gratuit).
2. En haut à droite : **+** → **New repository**.
   - Nom : `rituel-de-minuit`
   - Coche **Public**
   - Clique **Create repository**.
3. Sur la page du dépôt, clique **uploading an existing file**.
4. Fais glisser **tout le contenu** du dossier `rituel-de-minuit` (les fichiers **et** le dossier `sons`), puis **Commit changes**.
   - Sur téléphone, c'est plus simple depuis un ordinateur. Sinon, envoie d'abord les fichiers, puis ouvre le dossier `sons` du dépôt → **Add file → Upload files** pour les MP3.
5. **Settings** → **Pages** → *Branch* : `main`, dossier `/ (root)` → **Save**.
6. Attends 1 à 2 minutes : ton jeu est en ligne à
   `https://TON-PSEUDO.github.io/rituel-de-minuit/`
   et le guide à

> Un dépôt « Public » est visible par n'importe qui qui connaît l'adresse, y compris les solutions. Ne la partage pas avec les joueurs avant la partie !

## Le soir du jeu

**Tablette (dans le cabanon)**
1. Ouvre l'adresse dans Safari ou Chrome. Sur iPad : Partager → **Sur l'écran d'accueil** pour l'avoir en plein écran.
2. L'accueil affiche un **code à 5 chiffres**.

**Ton téléphone (maître du jeu)**
1. Ouvre la même adresse → **Ouvrir en maître du jeu**.
2. Tape le code de la tablette → **Relier**.
3. Tu vois tout en direct et tu pilotes la partie (indices, messages, sons, finale…).

La liaison tablette ⇄ téléphone passe par internet (wifi ou partage de connexion), sans compte.
Sans internet, la tablette marche seule (une fois la page chargée au moins une fois), mais sans suivi à distance.

## Les voix

- Sur cette version, le **micro fonctionne directement** : Réglages → 🎙 Enregistrer / modifier les textes → ⏺.
- Pour chaque phrase : un effet (Esprit, **Petite fille**, Petite fille hantée, Démon, Murmure, Naturel) et une intensité.
- Enregistré sur ton téléphone ? Relie-le à la tablette puis **📤 Envoyer toutes les voix à la tablette**.
- **💾 Sauvegarder** crée un fichier avec toutes les voix et textes ; **📥 Restaurer** le recharge (sur un autre appareil, ou si le navigateur a tout effacé). Fais une sauvegarde avant le 31 !
