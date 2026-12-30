# Intégration RecompLauncher

Le moteur et les interfaces Windows et Linux sont dans native/. L’ancien package.py produit uniquement le correctif historique v0.2.0. Pour les versions précompilées utiliser package_native.py.

## Compilation

Depuis la racine du dépôt, mettre les deux archives publiques officielles de la v0.2.12 dans build/. Le script vérifie leur SHA-256 et réutilise le Python embarqué, les dépendances, les scripts d’import et les ressources d’interface. Les sources du moteur traduites en C++ sont dans native/generated/. Aucune ROM nécessaire pour compiler. Ne jamais archiver une installation utilisée pour jouer.

Sous Windows avec Zig dans PowerShell

    New-Item -ItemType Directory -Force build/Recomp/win
    zig c++ -O2 -s -Inative '-Wl,--subsystem,windows' native/returncore.cpp native/generated/mobactors.cpp native/returnWin.cpp native/cart.cpp -lgdi32 -lwinmm -ld3d9 -lole32 -lstrmiids -luuid -lshell32 -o build/Recomp/win/Batman-NES.exe

Sous Linux avec g++ pour reconstruire aussi la bibliothèque native. Sans ce fichier, le paquet reprend le moteur Linux inchangé du TAR officiel.

    mkdir -p build/Recomp/lin/app
    g++ -std=c++17 -O2 -fPIC -shared -Inative native/returncore.cpp native/generated/mobactors.cpp native/returnLinux.cpp native/cart.cpp -Wl,--no-undefined -o build/Recomp/lin/app/release.so

## Paquets et contrôles

Réunir les sorties dans le même dossier de travail. Utiliser Python 3.12 et le module jsonschema. Télécharger le [schéma officiel](https://raw.githubusercontent.com/elripalda/RecompLauncher/main/docs/recomplauncher.schema.json) dans build/. Pour l’AppImage, installer squashfs-tools et placer le [runtime type 2 x86_64](https://github.com/AppImage/type2-runtime/releases) dans build/runtime-x86_64. Vérifier la provenance avant de modifier l’empreinte fixée dans appimage.py.

    python3 package_native.py build/Recomp release
    python3 check_profile.py build/recomplauncher.schema.json release
    python3 appimage.py release build/runtime-x86_64

Le profil doit être à la racine de chaque paquet, y compris dans l’AppImage. Les paquets de test locaux reprennent le numéro du moteur. Pour une nouvelle publication, distinguer la version de sortie de celle des archives sources, mettre à jour les noms et le profil, puis refaire les contrôles et les rapports VirusTotal.

## Recette

Définir RECOMPLAUNCHER=1 et RECOMPLAUNCHER_DATA avec le chemin absolu du sous-dossier recompdata de l’installation extraite. Pour l’AppImage décompressée, définir APPDIR à la racine extraite, sans APPIMAGE. Utiliser Batman-NES.exe, ./Batman-NES ou ./AppRun selon le paquet.

- Lancer avec --prepare "--game=chemin absolu du fichier .nes". Une mauvaise ROM produit wrong-input game et un code non nul. La bonne ROM donne progress 1 Ready. Relancer avec --prepare seul pour obtenir progress 1 Already built.
- Une interruption peut laisser cache/import.pending. La préparation suivante élimine ce dossier de travail et vérifie les deux fichiers générés par empreinte avant de signaler la fin.
- Lancer avec --rl et les options du profil. Les commandes vont dans runtime/controls.dat sous Windows ou runtime/controls.json sous Linux. La préférence de langue Windows reste sous recompdata.
- Tester le mode classique sans les variables et arguments du lanceur. Pour des tests sans affichage, utiliser --smoke sous Windows et SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./Batman-NES --rl --test sous Linux.
- Dans RecompLauncher, ajouter le dossier dans les outils développeur et vérifier Easy Setup, les paramètres, une sauvegarde et sa restauration. Vérifier les contrôleurs sur matériel avant toute annonce de compatibilité Steam Deck.

Le dépôt public n’apparaissait pas dans le catalogue au moment du contrôle. Le badge renvoie donc à l’accueil. Les valeurs CRC32 de référence pour le format iNES avec en-tête ne sont pas documentées. Le contrôle utilise le SHA-256 exact de l’importeur original.
