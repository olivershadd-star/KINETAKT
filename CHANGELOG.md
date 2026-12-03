# KINETAKT — versions

## 0.10.0 — interface façon Elektron
- **Nouveau panneau** pensé comme une machine Elektron : un grand écran au centre, 8 potards A–H à droite, les touches de page **TRIG · SRC · FLTR · AMP · FX · MOD** dessous, les **16 touches de pas** en bas et les touches de fonction à gauche.
- Plus de liste de pistes : **TRK + touche de pas** choisit la piste, **PTN + touche** le pattern, **MUTE** transforme les touches en mutes.
- **FUNC** (ou Ctrl) donne la deuxième fonction des touches : FUNC + FLTR/AMP = réverbe et delay communs, FUNC + REC = LIVE REC.
- **REC** bascule les touches de pas entre GRID (poser les pas) et **PADS** (jouer les pistes en direct) ; **LIVE REC** enregistre ce qui est joué.
- **Maintenir une touche de pas + tourner un potard = lock** sur ce pas, comme sur la machine. Les flèches règlent micro-timing et retrig du pas choisi.
- **PERF** : scènes, crossfader, et les potards A–H deviennent les 8 macros.
- L'écran dessine ce qu'on règle : forme d'onde et tranches, courbe du filtre, enveloppes, effet, LFO, clavier des notes MIDI.
- Clavier d'ordinateur : 1–8 / Q–I = touches de pas, T = TRK, P = PTN, M = MUTE, F1–F6 = pages, Ctrl = FUNC.
- Mode d'emploi réécrit pour le nouveau panneau ; `TEST-0.10.txt` dans le ZIP.
- Projets, presets et sets Live précédents s'ouvrent sans changement.

## 0.9.0 — le son Elektron
- **Page FILTRE** sur chaque piste son (entre SRC et AMP) : passe-bas 24 / 12, passe-haut, passe-bande, coupe-bande ; FRÉQUENCE, RÉSONANCE, et une enveloppe dédiée (ATTACK, DECAY, SUSTAIN, RELEASE, PROFONDEUR ±). Filtre léger écrit pour KINETAKT, grand ouvert par défaut. Verrouillable par pas, dans les scènes, le LFO et les macros.
- **Sample par pas (sample lock)** : une réserve de 128 samples par projet ; le potard SAMPLE (page SRC) choisit un autre son pour certains pas. Clic sur SAMPLE = la réserve ; un WAV glissé sur le potard y entre directement. La réserve est enregistrée avec le projet et dans le set Live.
- **Pistes MIDI** : nouvelle page NOTES avec accords (NOTE 2–4, liste d'intervalles, verrouillables par pas) et arpégiateur (montant, descendant, aller-retour, aléatoire, ordre joué ; vitesse 1/32 à 1/4, 1 à 4 octaves, longueur des notes). **Pitch bend** et **aftertouch** disponibles sur les potards CC MIDI (après le CC 127).
- Démo : la basse utilise la page FILTRE (macro M6 et scène B).
- Clic sur l'onglet FX actif = changer d'effet.
- `TEST-0.9.txt` dans le ZIP : 10 points à essayer en 10 minutes.
- Projets v6 ; les projets précédents s'ouvrent toujours.

## 0.8.0 — prise en main
- **Mode d'emploi** illustré en français (`MODE-EMPLOI-KINETAKT.pdf`, dans le ZIP et sur GitHub).
- **Clic sur un pas = il est choisi** (contour orange) et la page TRIG règle directement sa probabilité, sa condition, son micro-timing, son retrig et son slide. Plus besoin du clic droit pour ça. Re-clic sur le pas choisi = le retirer.
- Régler un réglage TRIG sur un pas vide y pose un trig au lieu de ne rien faire.
- Les potards se tournent aussi en glissant de gauche à droite ; un message dit quand un réglage est déjà au maximum ou au minimum ; le double-clic ne se déclenche plus par erreur.
- Clic (sans glisser) = liste de valeurs pour TEMPO, SWING, LONG. MAÎTRE, LONGUEUR, CONDITION, et pour FORME, CYCLE, DESTINATION et MODE du LFO et TEMPS du delay. Choisir une destination de LFO règle aussi une profondeur pour l'entendre tout de suite.
- **+ 17–32** (et suivantes) sur une piste courte propose de l'allonger (pas vides ou recopiés).
- Page FX vide : un grand bouton « choisir un effet » ; les cases sans réglage affichent « — ».
- Onglets **MACROS (8 potards)** et **SCÈNES + CROSSFADER** plus visibles.
- **DECAY** raccourcit vraiment le son avec SUSTAIN à 100 % (enveloppe façon Elektron) ; à 0, il s'affiche « entier ».
- **Démo complète** : scène B « dub » pour que le crossfader s'entende, LFO sur le charleston, filtre actif sur la basse, et 8 macros déjà assignées au premier lancement.

## 0.7.1
- **ELEKTAKT devient KINETAKT** (application, plugin, ZIP, dossier Documents\KINETAKT, projets `.kinetakt`).
  - Les projets `.elektakt` s'ouvrent toujours, les réglages et appareils MIDI de l'ancienne version sont repris.
  - Le plugin garde son identifiant VST3 : les sets Live faits avec ELEKTAKT le retrouvent. **Supprime l'ancien dossier `ELEKTAKT.vst3`** pour ne pas avoir deux fois le même plugin.
- Première version publiée comme version stable (plus « préversion »).

## 0.7.0
- **Effets partagés (envois à la Elektron)** : une réverbe et un delay communs à toutes les pistes.
  - page **AMP** : potards **ENVOI RÉVERBE** et **ENVOI DELAY** par piste, verrouillables par pas, modulables par scène, slide ou LFO ;
  - nouvelle page **FX COMMUNS** : réverbe (déclin, taille, timbre, retour, d'après Galactic d'Airwindows) et delay calé sur le tempo (1/32 à 1/2, pointé, triolet ; réinjection, timbre, retour, ping-pong) ;
  - une seule réverbe pour tout le kit coûte environ 1 % du processeur, contre 5 % par piste pour l'effet « Reverb » en insert (signalé comme lourd dans la liste).
- **Timing à l'échantillon près** : les trigs audio, le micro-timing et les retrigs ne sont plus arrondis aux blocs de 256 échantillons (5 ms). Dans le plugin, les notes MIDI sortent aussi au bon échantillon (vérifié : 1 échantillon d'écart).
- **Ergonomie** :
  - maintiens un pas et tourne la **molette** : le dernier potard touché est verrouillé sur ce pas (comme maintenir un trig sur une Elektron) ;
  - **double-clic** sur un potard : retire le lock ou la valeur de scène, sinon remet la valeur par défaut ;
  - **forme d'onde** sur la page SRC avec START / END et les tranches du découpage ;
  - **vu-mètres** et **niveau** de chaque piste dans la liste (molette sur le niveau) ;
  - **aide au survol** dans la barre d'état ;
  - **Ctrl+Z** annule aussi les réglages de son (enveloppe, effets, niveau…) ;
  - textes plus lisibles (11 points minimum), fenêtre du plugin plus grande par défaut (1440 × 810).
- **Optimisation** : l'interface ne se redessine plus que quand quelque chose change ; elle ne copie plus que le pattern affiché (au lieu des 16) ; plus aucune allocation mémoire pour le MIDI dans le fil audio.
- Format de projet v5 (envois et effets partagés) : les projets précédents s'ouvrent toujours.
- Code source reformaté (clang-format) pour être plus lisible.

## 0.6.0
- **Plugin VST3 pour Ableton Live** (éditeur ANKS Labs), avec la même interface que l'application :
  - synchronisé sur Live : lecture, tempo, position et boucles ;
  - 44,1 / 48 / 96 kHz (conversion interne) ;
  - **8 sorties stéréo séparées** en plus de la sortie principale, au choix par piste ;
  - pistes MIDI vers Live (un canal) ou vers un port loopMIDI (multicanal) ;
  - notes reçues de Live : piste sélectionnée ou mode pads, enregistrement REC ;
  - tout le projet est sauvegardé dans le set Live ; kit démo et samples dans Documents\KINETAKT.
- Vérifié automatiquement à chaque version : hôte de test (lecture synchronisée, arrêt, sauvegarde / rechargement, éditeur) et **pluginval**.
- Moteur : l'interface n'utilise plus de grosses copies sur la pile (nécessaire dans un plugin).

## 0.5.0
- **Navigateur SONS** : kit démo, dossier `samples` ou un dossier de ton choix (mémorisé), écoute au clic, chargement au double-clic.
- **Rééchantillonnage** : le pattern (1 à 8 cycles) devient un WAV dans `samples` et se charge sur la piste choisie.
- **Découpage (chop)** : 8, 16 ou 32 tranches d'un sample posées sur les pas avec des locks START / END, dans l'ordre ou au hasard.

## 0.4.0
- **GÉNÉRER ▾** par piste : euclidien (3–11 coups), aléatoire 25/50/75 %, mutation de 20 % des pas, vélocités au hasard, « accidents » (probabilités, cycles, retrigs, micro-décalages), locks au hasard sur le dernier potard touché, hauteurs au hasard en gamme mineure, décalage d'un pas, inversion. Tout s'annule avec Ctrl+Z.
- **Export des stems** : le mix et un WAV par piste son, de même durée.
- Les exports WAV durent 1, 2, 4 ou 8 cycles, pour entendre les conditions (1:4, !1ST…).

## 0.3.0
- **LFO par piste** (page LFO) : 6 formes, cycle de ½ à 256 pas calé sur la vitesse de la piste, profondeur ±, destination (enveloppe, volume, pan, paramètres d'effet, ou CC MIDI), modes LIBRE / TRIG / UNE FOIS, sortie visible en direct.
- **Mode pads** pour l'entrée MIDI : notes 36–51 → pistes 1–16 (MPK mini, LPD8…), avec enregistrement REC sur la bonne piste.
- Format de projet v3 : les projets 0.1.0 et 0.2.0 s'ouvrent toujours.

## 0.2.0
- **Scènes** : 16 par pattern, édition en direct sur toutes les pistes, scènes A / B et **crossfader** (souris, molette, MIDI Learn).
- **Parameter slide** : les valeurs verrouillées d'un pas glissent jusqu'au lock suivant (volume, pan, enveloppe, effets, CC MIDI).
- **Copier / coller** des pas sélectionnés (avec leurs locks) et des pages de 16 pas.
- **Annuler / rétablir** (Ctrl+Z / Ctrl+Y, 64 niveaux) pour les pas, locks, pistes et scènes.
- Les pas affichent le **nombre de locks** (8 maximum).
- Corrigé : la tête de lecture restait sur le pas 1, le bouton FILL et le clignotement des pistes ne s'allumaient pas, et le bouton CLOCK OUT ne pouvait plus être réactivé après l'avoir coupé.
- Format de projet : les fichiers 0.1.0 s'ouvrent toujours.

## 0.1.0
- Première version : séquenceur 16 pistes × 64 pas à la Elektron (parameter locks, trigless locks, trig conditions, probabilité, micro-timing, retrig, longueur et vitesse par piste), pistes son et pistes MIDI, sortie MIDI et horloge vers Ableton, macros, patterns, song, import KICK, export WAV.
