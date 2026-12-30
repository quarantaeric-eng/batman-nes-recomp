# Batman NES — Recompilation PC v0.2.12

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## Jouer avec RecompLauncher

Utilisez une archive contenant `recomplauncher.json` à sa racine. Les téléchargements historiques de la v0.2.12 ci-dessous sont autonomes et ne contiennent pas ce profil.

1. Dans les outils développeur de RecompLauncher, ajoutez le dossier extrait du nouveau paquet local.
2. Dans Easy Setup, sélectionnez votre propre ROM japonaise de Batman au format iNES (`.nes`, 262 160 octets). La préparation des niveaux et des cinématiques se fait hors ligne.
3. Choisissez le format d’écran, le filtre CRT, le son et le compteur FPS puis lancez le jeu. F6 affiche les FPS pendant la partie.

**Changement pour les installations gérées** — Les sauvegardes `progress.sav` et `quick.sav` vont dans `recompdata`. Les fichiers de la partie autonome restent à leur emplacement habituel. Le dossier `recompdata/runtime/build` conserve une copie privée de la ROM pour reconstruire les données après une mise à jour. Ne partagez pas ce dossier. Pour une musique personnelle, placez `intro.mp3` dans `recompdata/Music`. Les journaux d’import sont dans `recompdata/logs`.

En dehors du lanceur, placez la ROM près de `Batman-NES.exe`, de `Batman-NES` ou de l’AppImage. L’AppImage autonome conserve ses données dans `$XDG_DATA_HOME/batman-nes` ou `~/.local/share/batman-nes`.

## Téléchargements historiques

**[Télécharger pour Windows x64 · ZIP · 27,9 Mio](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.12/Batman-NES-v0.2.12-Windows-x64.zip)**

**[Télécharger pour Linux x64 · TAR.GZ · 37,5 Mio](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.12/Batman-NES-v0.2.12-Linux-x64.tar.gz)**

[Notes de version et empreintes SHA-256](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/tag/v0.2.12) · [Dernière version à partager](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/latest)

## Jouer avec sa ROM

1. Décompressez toute l’archive dans un dossier accessible en écriture. Gardez le sous-dossier `app` à côté du lanceur.
2. Placez votre propre ROM japonaise `Batman (Japan).nes` dans le même dossier que le lanceur.
3. Lancez `Batman-NES-v0.2.12.exe` sous Windows ou `./Batman-NES-v0.2.12` sous Linux.

Le moteur est précompilé. Au premier lancement, laissez la préparation des niveaux et des cinématiques se terminer. Elle se fait hors ligne, sans compilateur à installer. Conservez votre ROM et les données générées sur votre ordinateur.

## Nouveautés de la v0.2.12

- Réapparition des ennemis lors des demi-tours en 16/9 et retour des deux jetpacks du 1-2. Certains ennemis peuvent s’activer plus tôt dans le champ élargi.
- Écran titre animé et musique facultative dans `Music/intro.mp3`.
- Menus Jouer, Charger et Options. Échap affiche les options sur la partie en pause.
- LT/L2 enregistre une sauvegarde rapide et RT/R2 la recharge. Chaque nouvelle sauvegarde rapide remplace la précédente.

## Autres améliorations

- Correction des projectiles qui réapparaissaient derrière Batman en 16/9.
- Colonnes latérales restaurées dans la première arène et écran Game Over recentré.
- Munitions infinies en option, retour au titre et personnalisation des commandes du clavier et de la manette.

## Compatibilité et dépannage

Seule la version japonaise de **Batman – The Video Game** sur NES est prise en charge. Aucune ROM n’est fournie. Si la détection échoue, vérifiez que le fichier `.nes` est décompressé et que son empreinte SHA-256 avec en-tête iNES correspond à `39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093`.

L’exécutable Windows est non signé. La version Linux a été testée sous Ubuntu 24.04 x86_64 via WSL. En cas d’erreur de préparation, consultez `app/import.log` et signalez le message sans joindre votre ROM ni les données extraites.

## Commandes

Sur **Jouer**, appuyez sur Start, A ou Entrée pour lancer le prologue, la Batmobile puis le 1-1. Gauche et droite permettent de choisir une autre section. Échap ou Start permet de régler les options, dont les vies infinies et l’invincibilité.

| Action | Clavier | Xbox (XInput, premier emplacement) |
| --- | --- | --- |
| Déplacement | Flèches | Croix ou stick gauche |
| Saut | X ou Espace | A |
| Attaque | Z ou W | X |
| Changement d’arme avec munitions | Q précédente, Maj (Windows) ou E (Linux) suivante | LB précédente, RB suivante |
| Pause | Échap ou F1 | Start |
| Valider ou revenir | Entrée ou Échap | A ou B |

F2 bascule entre NES et 16/9, F3 change le filtre CRT, F5 la stabilisation des sprites, F6 le compteur FPS et F11 le plein écran. Huit langues sont proposées pour les menus.

## Sources et limites

La [compilation native et la fabrication des paquets](NATIVE.md) utilisent les sources du dossier native. Le script historique de la v0.2.0 reste disponible séparément.

La préparation utilise FCEUmm pour capturer les états de départ des 18 sections et les huit séquences audiovisuelles. Le moteur exécute les routines traduites en C++ avec une couche de compatibilité pour les registres, la mémoire, le rendu et le son. Il ne charge pas FCEUmm en partie.

Les tests intégrés vérifient les séquences, les transitions simulées, les sections et un parcours du 1-1. La couverture des routines indirectes reste partielle, le son est approximatif et les seuils d’apparition des ennemis sont adaptés au 16/9.

Projet amateur indépendant, sans affiliation avec les titulaires des droits.
