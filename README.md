# Batman NES — Recompilation PC v0.2.16

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

## Jouer avec RecompLauncher

La v0.2.16 inclut le profil RecompLauncher dans les paquets Windows et Linux. Le jeu reste utilisable sans lanceur ni compte.

1. Si vous avez accès aux outils développeur, ajoutez le dossier extrait. Pour un ajout personnel, ouvrez Bibliothèque puis Importer vos recomps et choisissez le dossier du jeu. L’import du lanceur peut demander une connexion au catalogue.
2. Dans Easy Setup, sélectionnez votre propre ROM japonaise de Batman au format iNES (`.nes`, 262 160 octets). La préparation des niveaux et des cinématiques se fait hors ligne.
3. Choisissez le format d’écran, le filtre CRT, le son et le compteur FPS puis lancez le jeu. F6 affiche les FPS pendant la partie.

**Changement pour les installations gérées** — Les sauvegardes `progress.sav` et `quick.sav` vont dans `recompdata`. Les fichiers de la partie autonome restent à leur emplacement habituel. Le dossier `recompdata/runtime/build` conserve une copie privée de la ROM pour reconstruire les données après une mise à jour. Ne partagez pas ce dossier. Pour une musique personnelle, placez `intro.mp3` dans `recompdata/Music`. Les journaux d’import sont dans `recompdata/logs`.

En dehors du lanceur, placez la ROM près de `Batman-NES.exe`, de `Batman-NES` ou de l’AppImage. L’AppImage autonome conserve ses données dans `$XDG_DATA_HOME/batman-nes` ou `~/.local/share/batman-nes`.

## Nouveautés de la v0.2.16

Le lanceur Windows affiche la bonne version et distingue les fichiers manquants, les erreurs de lecture, la taille et le contenu de la ROM, ainsi que les échecs de préparation des niveaux et des cinématiques. Les messages sont en français ou en anglais selon la langue de Windows.

Extrayez toute l’archive. Placez votre ROM japonaise décompressée au format iNES (262 160 octets) à côté du programme. Le nom du fichier est libre avec l’extension `.nes`. Si l’importation échoue, consultez le chemin du journal indiqué dans le message.

## Correction de la v0.2.15

Au niveau 2-4 en 16/9, le tapis supérieur retrouve sa longueur NES. Le saut vers la machine de gauche conserve la même portée et les mêmes collisions qu’en 4/3. Les panneaux latéraux prolongent le décor sans répéter les canons. Les tirs des canons du bas traversent désormais la marge gauche et peuvent y toucher Batman.

## Nouveautés de la v0.2.14

- Décors 16/9 revus dans les salles des boss du 3-4, du 4-4 et de la tour.
- Correction du poing au 5-2 et du sens de tir du Joker au 5-3.
- Ajustements des palettes en haut de l’écran et de l’affichage des ennemis.
- Sous Windows, le stick droit permet de remonter jusqu’à 30 secondes ou d’accélérer de ×2 à ×8. Ces fonctions se désactivent dans les options.

## Téléchargements

**[Télécharger pour Windows x64 · ZIP · 27,9 Mio](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.16/Batman-NES-v0.2.16-Windows-x64.zip)**

**[Télécharger pour Linux x64 · AppImage](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.16/Batman-NES-v0.2.16-Linux-x86_64.AppImage)**

**[Télécharger pour Linux x64 · TAR.GZ · 37,5 Mio](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.16/Batman-NES-v0.2.16-Linux-x64.tar.gz)**

[Notes de version et empreintes SHA-256](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/tag/v0.2.16) · [Dernière version à partager](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/latest)

## Jouer avec sa ROM

1. Décompressez toute l’archive dans un dossier accessible en écriture. Gardez le sous-dossier `app` à côté du lanceur.
2. Placez votre propre ROM japonaise `Batman (Japan).nes` dans le même dossier que le lanceur.
3. Lancez `Batman-NES.exe` sous Windows ou `./Batman-NES` sous Linux.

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
