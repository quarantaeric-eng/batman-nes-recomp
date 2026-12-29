# Batman NES — Recompilation PC v0.2.5

**[Télécharger pour Windows x64 · ZIP · 24,8 Mo](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.5/Batman-NES-v0.2.5-Windows-x64.zip)**

**[Télécharger pour Linux x64 · TAR.GZ · 36,5 Mo](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/download/v0.2.5/Batman-NES-v0.2.5-Linux-x64.tar.gz)**

[Notes de version et empreintes SHA-256](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/tag/v0.2.5) · [Dernière version à partager](https://github.com/quarantaeric-eng/batman-nes-recomp/releases/latest)

## Jouer avec sa ROM

1. Décompressez toute l’archive dans un dossier accessible en écriture. Gardez le sous-dossier `app` à côté du lanceur.
2. Placez votre propre ROM japonaise `Batman (Japan).nes` dans le même dossier que le lanceur.
3. Lancez `Batman-NES-v0.2.5.exe` sous Windows ou `./Batman-NES-v0.2.5` sous Linux.

Le moteur est précompilé. Au premier lancement, laissez la préparation des niveaux et des cinématiques se terminer. Elle se fait hors ligne, sans compilateur à installer. Conservez votre ROM et les données générées sur votre ordinateur.

## Nouveautés depuis la v0.2.2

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

Les scripts de compilation actuellement présents sur la branche principale correspondent à l’ancien lanceur Windows. Pour jouer à la v0.2.5, utilisez les archives précompilées en haut de cette page.

La préparation utilise FCEUmm pour capturer les états de départ des 18 sections et les huit séquences audiovisuelles. Le moteur exécute les routines traduites en C++ avec une couche de compatibilité pour les registres, la mémoire, le rendu et le son. Il ne charge pas FCEUmm en partie.

Les tests intégrés vérifient les séquences, les transitions simulées, les sections et un parcours du 1-1. La couverture des routines indirectes reste partielle, le son est approximatif et les seuils d’apparition des ennemis sont adaptés au 16/9.

Projet amateur indépendant, sans affiliation avec les titulaires des droits.
