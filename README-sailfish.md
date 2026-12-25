# Chromium B.S.U. pour Sailfish OS

Portage du [code 0.9.16.1](https://deb.debian.org/debian/pool/main/c/chromium-bsu/chromium-bsu_0.9.16.1.orig.tar.gz) sous licence Clarified Artistic (COPYING). Le rendu utilise [gl4es 1.1.6](https://github.com/ptitSeb/gl4es/tree/v1.1.6) (gl4es/LICENSE) et un contexte OpenGL ES 2 créé par SDL2. Les adaptations Sailfish couvrent les entrées, la rotation, le tir manuel, le texte FreeType, les textures libpng et le mixage WAV.

## Compilation

Depuis ce dossier, lancer `sfdk build` avec la cible SailfishOS-5.1.0.11-aarch64.default. Le RPM est placé dans RPMS/.

## Données

Le RPM installe les graphismes PNG et les sons WAV dans /usr/share/chromium-bsu/. Aucun transfert manuel de données n’est nécessaire. CHROMIUM_BSU_DATA et ~/.chromium-bsu-data/ restent prioritaires pour les fichiers personnalisés. Le dossier m4 contient des macros de compilation et reste hors du paquet.

## Commandes

Tenir le téléphone en paysage. Si la surface système reste en portrait, placer le haut du téléphone à gauche.

* Toucher la croix en haut à gauche pour quitter le jeu. Glisser hors du bouton avant de relâcher annule la sortie.
* Toucher JOUER pour démarrer. Les boutons − et + modifient directement le réglage de la ligne. Les boutons grisés indiquent les limites. Les niveaux se débloquent en jouant.
* En partie, poser le pouce à gauche puis glisser pour piloter dans toutes les directions. Le vaisseau s’arrête quand le pouce s’immobilise. Lever puis reposer le pouce permet de se recentrer sans déplacer le vaisseau.
* Maintenir à droite pour tirer. Relâcher pour arrêter. Un second contact à droite pendant le tir arme l’autodestruction. Répéter ce geste pendant l’avertissement la déclenche. Chaque doigt garde son rôle en traversant le milieu de l’écran.
* Toucher en haut à droite pour mettre en pause. REPRENDRE lance le décompte de trois secondes. Toucher à nouveau le bouton de pause pour l’interrompre. QUITTER LA PARTIE revient au menu. La perte de focus remet la partie en pause.
* Les bandes latérales indiquent les vies de réserve, la coque, le bouclier, le dernier bonus, les trois stocks de munitions et le niveau. Les vibrations de Sailfish distinguent bonus, impact et perte de vie.
* Toucher après une défaite ou une fin de niveau pour continuer.

## Test des commandes

```sh
g++ -std=c++11 tests/controls.cpp -o /tmp/cbsu-test && /tmp/cbsu-test
g++ -std=c++11 tests/ui.cpp -o /tmp/cbsu-ui && /tmp/cbsu-ui
```

Le test couvre le déplacement, le changement de côté, plusieurs doigts et la remise à zéro. Sur Jolla, le démarrage désactive par défaut la détection matérielle de gl4es (LIBGL_NOTEST=1) pour éviter un plantage avec le pilote Mali.

## Déploiement sur le téléphone

Lancer `./deploy.sh` depuis le projet. Le script lit la première ligne de `.phone`. Pour choisir temporairement une autre adresse, utiliser `PHONE=192.168.1.42 ./deploy.sh`.

Le script utilise le SDK configuré pour le projet et les accès SSH de root et defaultuser. Il compile le RPM ARM64, le transfère, ferme la partie en cours, installe le paquet puis lance le jeu avec defaultuser. Il vérifie que le processus tourne encore quatre secondes après le lancement.


## Test sur appareil

Après compilation du RPM, lancer `sfdk build-shell make tests/phone`. Le binaire séparé `tests/phone` utilise les données du RPM installé. Exécuter ce binaire dans un dossier temporaire sur le téléphone avec `HOME="$PWD" ./phone` pour isoler les réglages et records. Il simule les événements SDL, capture le rendu du jeu dans trois fichiers BMP et vérifie le menu, la pause, la perte de focus, le décompte et le retour au menu. Ces gestes simulés ne sont pas inclus dans le RPM.
