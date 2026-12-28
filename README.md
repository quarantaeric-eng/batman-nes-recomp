# Batman NES — Recompilation PC v0.2.0

**[Télécharger le lanceur Windows x64 (60 Ko)](https://github.com/quarantaeric-eng/batman-nes-recomp/raw/refs/heads/main/Windows/Batman-NES-v0.2.0.exe)**

## Jouer avec sa ROM

1. Placez le lanceur dans un dossier accessible en écriture, par exemple un dossier Jeux dans vos Documents.
2. Ouvrez **Batman-NES-v0.2.0.exe** et sélectionnez votre ROM japonaise au format .nes. Si elle est dans le même dossier, le lanceur la détecte automatiquement. Vous pouvez aussi la glisser sur le lanceur.
3. Laissez la fenêtre ouverte. Le jeu démarre après la préparation et les tests. Les fois suivantes, ouvrez le même lanceur, même hors ligne.

Windows 10 ou 11 x64 avec .NET Framework 4.8 est recommandé. Au premier lancement, prévoyez Internet, environ 105 Mo de téléchargements, plusieurs minutes de calcul et plusieurs Go libres pour la compilation. Aucun outil à installer manuellement. La ROM reste sur votre PC.

### Quel fichier partager ?

Partagez uniquement le lien du lanceur ci-dessus. Il contient les sources du patch. Le dossier Batman-NES-v0.2.0 créé à côté contient des données de votre cartouche, y compris dans le jeu généré. Conservez-le en local.

Le lanceur est indépendant et non signé. Son empreinte SHA-256 est `175CB292BDB7F31749F9BA377ABFD9BBE5704EFB7EB79BEA1D77C2D773AFAD5F`.

### Compatibilité et dépannage

Seule la version japonaise de Batman – The Video Game sur NES est prise en charge. L’empreinte SHA-256 attendue pour la ROM iNES avec en-tête est `39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093`. Décompressez votre propre fichier .nes avant de le sélectionner.

Le lanceur télécharge Python portable depuis python.org, NumPy, py65 et Zig depuis PyPI, ainsi que FCEUmm depuis Libretro. Les empreintes des dépendances sont contrôlées. La version diffusée par Libretro peut changer. Si elle ne correspond plus aux versions validées, la préparation s’arrête. Consultez le fichier build/installation.log dans le dossier généré et signalez le message d’erreur sans joindre de ROM ni de fichiers du jeu.

## Commandes

Sur **Jouer**, appuyez sur Start, A ou Entrée pour lancer le prologue, la Batmobile puis le 1-1. Gauche et droite permettent de choisir une autre section. Échap ou Start permet de régler les options, dont les vies infinies et l’invincibilité.

| Action | Clavier | Xbox (XInput, premier emplacement) |
| --- | --- | --- |
| Déplacement | Flèches | Croix ou stick gauche |
| Saut | X ou Espace | A |
| Attaque | Z ou W | X |
| Changement d’arme avec munitions | Maj | LB précédente, RB suivante |
| Pause | Échap ou F1 | Start |
| Valider ou revenir | Entrée ou Échap | A ou B |

F2 bascule entre NES et 16/9, F3 change le filtre CRT, F5 la stabilisation des sprites, F6 le compteur FPS et F11 le plein écran. Huit langues sont proposées pour les menus et dialogues.

## Sources et limites

Pour reconstruire le lanceur depuis les sources, utilisez Python 3 et la commande `python package.py` sous Windows avec le compilateur C# du .NET Framework. Le résultat est dans release/. Le fichier package.py énumère les fichiers embarqués. Aucun binaire du jeu, aucune capture, aucune musique et aucune ROM ne sont inclus dans le lanceur.

La préparation utilise FCEUmm pour capturer les états de départ des 18 sections et les huit séquences audiovisuelles. translate.py traduit les blocs d’instructions de la ROM en C++ puis Zig les compile pour Windows x64. Le jeu utilise une couche de compatibilité pour les registres, la mémoire, le rendu et le son. Il ne charge pas FCEUmm en partie.

Les tests intégrés vérifient les séquences, les transitions simulées, les sections et un parcours du 1-1. La couverture des routines indirectes reste partielle, le son est approximatif et les seuils d’apparition des ennemis sont adaptés au 16/9.

Projet amateur indépendant, sans affiliation avec les titulaires des droits.
