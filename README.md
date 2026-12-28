# Batman NES — Recompilation PC v0.1.0

Patch expérimental de recompilation pour Windows, destiné à la version japonaise de **Batman – The Video Game** sur NES.

Le dépôt fournit les outils et le code du portage. La construction nécessite votre propre ROM et produit un exécutable local. Aucun jeu prêt à lancer, fichier de musique, enregistrement vidéo ou cœur Libretro n’est fourni.

## Construire le jeu

Environnement testé sous Windows avec Python 3.13 x64, MinGW **32 bits** (g++ et objcopy dans le PATH) et le cœur FCEUmm Libretro x64. La DLL doit correspondre à l’architecture de Python. Le compilateur cible x86.

1. Téléchargez le dépôt via **Code → Download ZIP** et décompressez-le.
2. Préparez votre ROM japonaise au format iNES et votre DLL FCEUmm. Laissez ces fichiers hors du dépôt.
3. Depuis PowerShell, dans le dossier contenant build.py, adaptez les deux chemins de la dernière commande.

```powershell
py -3.13 -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe build.py "D:\Jeux\Batman (Japan).nes" "D:\RetroArch\cores\fceumm_libretro.dll"
```

Après les contrôles, ouvrez **build/Batman-NES-v0.1.0.exe**. Le dossier build contient des données de votre cartouche. Gardez-le en local, y compris les sources générées et l’exécutable.

### Compatibilité des fichiers

Le script vérifie ces empreintes SHA-256 avant de charger les fichiers. Une autre compilation de FCEUmm, même récente, peut avoir une sérialisation différente et sera refusée. Les éditions PAL et américaine ne sont pas prises en charge.

| Fichier | SHA-256 |
| --- | --- |
| ROM japonaise avec en-tête | `39b3982742429e9226de6d1f3eb86adb94fa54e77f416a635fa58a8e7c832093` |
| FCEUmm x64 testé | `31af11d47603616347d786d5d7a04df3de854aa3873f66067a87bab249edc00a` |

## Jouer

Sur **Jouer**, appuyez sur Start, A ou Entrée pour lancer le prologue, la Batmobile puis le 1-1. Gauche et droite permettent de choisir une autre section. En partie, le menu propose les réglages, les cinématiques, les vies infinies et l’invincibilité.

| Action | Clavier | Xbox (XInput, premier emplacement) |
| --- | --- | --- |
| Se déplacer | Flèches | Croix ou stick gauche |
| Sauter | X ou Espace | A |
| Attaquer | Z ou W | X |
| Changer d’arme avec des munitions | Maj | LB précédente, RB suivante |
| Pause et reprise | Échap ou F1 | Start |
| Valider ou revenir | Entrée ou Échap | A ou B |

F2 bascule entre le cadre NES et le 16/9. F3 change le filtre CRT, F5 la stabilisation des sprites, F6 le compteur FPS et F11 le plein écran. Les menus et dialogues proposent huit langues. Les crédits et les textes incorporés aux décors restent d’origine.

## Fonctionnement et limites

- La préparation utilise FCEUmm pour capturer les états de départ des 18 sections et les huit séquences audiovisuelles. Le fichier route.txt contient les entrées de manette d’un parcours du premier niveau.
- translate.py lit les instructions de la ROM aux adresses décrites dans addresses.txt, génère des fonctions C++ et applique les adaptations du portage. Le programme Windows exécute ces blocs compilés avec une couche de compatibilité pour les registres, la mémoire, le rendu et le son. Il ne charge pas FCEUmm en jeu.
- Les cinématiques sont des captures locales. Le son du jeu est approximatif. L’affichage étendu modifie les seuils d’apparition des ennemis. Les comportements peuvent donc différer de la console.
- La compilation lance les tests du menu, du correctif des trois ennemis du 1-2, du décodage des scènes, des transitions simulées, des sections et du parcours du 1-1. Le test du 1-2 reproduit volontairement les erreurs 863a et 89da avant de vérifier le correctif. Attendez la ligne finale **OK**.
- La couverture des routines indirectes reste partielle. Pour signaler un blocage, indiquez la section, le mode d’affichage, les étapes de reproduction et, si disponible, la dernière ligne de routine.log. Ne joignez ni ROM ni fichiers générés.

Projet amateur indépendant, sans affiliation avec les titulaires des droits.
