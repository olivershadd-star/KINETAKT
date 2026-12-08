<div align="center">

# KINETAKT
### ELEKTRON-STYLE SEQUENCER · SOUND + MIDI TRACKS · FREE

![Status](https://img.shields.io/badge/VERSION-0.10.0-3DDC84?style=for-the-badge&labelColor=10151E)
![Windows](https://img.shields.io/badge/WINDOWS-10%20%2F%2011_X64-19B9FF?style=for-the-badge&labelColor=10151E)
![VST3](https://img.shields.io/badge/VST3-ABLETON_LIVE-19B9FF?style=for-the-badge&labelColor=10151E)
![Licence](https://img.shields.io/badge/LICENCE-AGPL--3.0--or--later-F5C343?style=for-the-badge&labelColor=10151E)

**ANKS LABS // BUILD. BREAK. REWIRE. LISTEN.**

[![TÉLÉCHARGER](https://img.shields.io/badge/T%C3%89L%C3%89CHARGER-DERNI%C3%88RE_VERSION-EF343E?style=for-the-badge&labelColor=10151E)](../../releases/latest)
[![MODE D'EMPLOI](https://img.shields.io/badge/MODE_D'EMPLOI-PDF-19B9FF?style=for-the-badge&labelColor=10151E)](docs/MODE-EMPLOI-KINETAKT.pdf)
[![TOUTES LES VERSIONS](https://img.shields.io/badge/TOUTES_LES-VERSIONS-F5C343?style=for-the-badge&labelColor=10151E)](../../releases)

</div>

![KINETAKT — sélection d'un pas et parameter lock de hauteur](docs/apercu.png)

> **FR —** KINETAKT (anciennement ELEKTAKT) est un séquenceur gratuit pour Windows, en application autonome et en **plugin VST3 pour Ableton**, inspiré de la façon de travailler des machines Elektron : des **parameter locks** par pas, des **trig conditions**, une **longueur et une vitesse par piste**, du micro-timing et des retrigs. Chaque piste joue soit un **sample** (avec 4 effets Airwindows), soit des **notes MIDI** envoyées vers Ableton ou un autre logiciel. Il reprend le moteur audio du projet KICK d'ANKS Labs.
>
> **EN —** KINETAKT (formerly ELEKTAKT) is a free Windows sequencer, standalone and as a **VST3 plugin for Ableton**, inspired by the Elektron workflow: per-step **parameter locks**, **trig conditions**, **per-track length and speed**, micro-timing and retrigs. Each track plays either a **sample** (with four Airwindows effects) or **MIDI notes** sent to Ableton or any other software. It reuses the audio engine of the ANKS Labs KICK project.

## 01 // TÉLÉCHARGER ET LANCER — DOWNLOAD & RUN

1. Ouvre **[la dernière version](../../releases/latest)** et télécharge `KINETAKT-Windows-x64-0.10.0.zip` (le numéro est dans le nom : prends toujours le plus grand).
2. Clic droit sur le ZIP → **Extraire tout**. Garde le dossier `demo-kit` à côté de `KINETAKT.exe`.
3. Lance **KINETAKT.exe**. Aucune installation. Un pattern de démonstration est chargé : appuie sur **Espace**.
4. Ouvre le **mode d'emploi** (`MODE-EMPLOI-KINETAKT.pdf`, dans le ZIP ou [ici](docs/MODE-EMPLOI-KINETAKT.pdf)) : 12 pages illustrées, tout y est expliqué pas à pas.

![KINETAKT — scènes et crossfader](docs/apercu-scenes.png)

*Windows peut afficher « Windows a protégé votre ordinateur » : clique sur **Informations complémentaires → Exécuter quand même** (le programme n'est pas signé, c'est normal pour un projet gratuit).*

**EN —** Download the latest ZIP from Releases, extract everything, keep `demo-kit` next to `KINETAKT.exe` and run it. No installation.

## 02 // DANS ABLETON — THE VST3 PLUGIN

Le ZIP contient aussi **`VST3/KINETAKT.vst3`** : le même séquenceur, les mêmes écrans, dans Ableton Live (Live Lite compris).

1. Copie le dossier **`KINETAKT.vst3`** dans **`C:\Program Files\Common Files\VST3`**.
2. Dans Live : **Préférences → Plug-ins → Dossier système VST3 = On**, puis **Relancer l'analyse**.
3. Dans le navigateur : **Plug-ins → ANKS Labs → KINETAKT**, glisse-le sur une **piste MIDI**.
*Tu avais la version **ELEKTAKT** (0.7.0 ou avant) ? C'est le même projet, renommé. Supprime l'ancien dossier `ELEKTAKT.vst3` du dossier VST3 avant de copier `KINETAKT.vst3` : tes sets Live retrouvent le plugin, et tes projets `.elektakt` s'ouvrent toujours.*

4. Lance la lecture dans Live : KINETAKT suit le **tempo**, la **position** et les **boucles** de Live (bouton **SYNC LIVE**).

| Dans Live | Comment faire |
|:--|:--|
| **Sorties séparées** | Clic sur le nom de la piste en haut de l'écran (ou clic droit sur TRK) → **Sortie audio de la piste** → Sortie 2 à 9. Dans Live, crée une piste audio : **Audio From** = la piste de KINETAKT, puis **KINETAKT / Sortie 2…**. Idéal pour enregistrer des stems. |
| **Pistes MIDI → un synthé de Live** | **SORTIE DES PISTES MIDI = MIDI du plugin**, puis sur la piste du synthé : **MIDI From** = la piste de KINETAKT → **KINETAKT**. Live ramène tout ce MIDI sur **un seul canal** : un seul synthé par instance. |
| **Plusieurs synthés** | Choisis un port **loopMIDI** comme sortie : chaque piste MIDI garde son canal (même réglage que l'application). |
| **Jouer depuis Live** | Les notes reçues jouent la piste sélectionnée, ou les 16 pistes en **mode pads** (RÉGLAGES). Avec LIVE REC, elles s'enregistrent. |
| **Sauvegarde** | Patterns, locks, scènes et réglages sont gardés **dans le set Live**. Les samples restent là où ils sont (garde-les en place). Le kit démo, `samples` et `projets` sont dans **Documents\KINETAKT**. |

## 02b // LE PANNEAU — THE PANEL

KINETAKT se joue comme une machine Elektron : **un écran au centre, 8 potards A–H à droite, les touches de page TRIG · SRC · FLTR · AMP · FX · MOD, 16 touches de pas en bas** et les touches de fonction à gauche. Le **[mode d'emploi illustré](docs/MODE-EMPLOI-KINETAKT.pdf)** explique tout pas à pas.

| Fonction | Comment faire |
|:--|:--|
| **Touches de pas (GRID)** | Clic sur une touche éteinte = trig (rouge), et le pas est **choisi** (contour orange) : la page **TRIG** règle sa note, vélocité, longueur, probabilité, condition, micro-timing, retrig, slide. Re-clic = le retirer. Les flèches ◀ ▶ / ▲ ▼ règlent micro-timing et retrig du pas choisi. |
| **Parameter lock** | **Clic droit** sur des pas = **HOLD** (contour blanc), puis tourne un potard : la valeur ne vaut que pour ces pas. Ou maintiens le clic sur un pas et tourne la molette. **FUNC + clic** = lock sans note (trigless). |
| **TRK / PTN / MUTE** | **TRK** puis une touche de pas = choisir la piste. **PTN** puis une touche = choisir le pattern A–P. **MUTE** : les touches montrent les pistes (vert = joue), clic = muet, clic droit = solo. |
| **REC / PADS / LIVE REC** | **REC** allumé = GRID (poser les pas). REC éteint = **PADS** : les touches jouent les pistes 1–16. **LIVE REC** enregistre ce que tu joues (touches, clavier MIDI) pendant la lecture. |
| **Pages** | Pistes son : **TRIG**, **SRC** (sample, hauteur, START/END, niveau, pan, sample par pas), **FLTR** (filtre et son enveloppe), **AMP** (enveloppe, envois réverbe / delay), **FX** (4 effets Airwindows, re-clic = emplacement suivant), **MOD** (LFO). **FUNC + FLTR / AMP** = réverbe et delay communs. Pistes MIDI : TRIG, **SRC = notes** (accords, arpégiateur), **AMP = CC** (dont pitch bend, aftertouch), MOD. |
| **Écran** | Le nom de la page, un dessin (forme d'onde, courbe du filtre, enveloppe, LFO, clavier de l'accord…) et les 8 paramètres rangés comme les potards. Clic sur le nom de la piste = menu de la piste (charger, type, canal, sortie du plugin, copier…). TEMPO, SWING, LONG. MAÎTRE : clic = liste, ou glisser / molette. |
| **PERF** | Scènes et crossfader à l'écran ; les potards A–H deviennent les **macros M1–M8** (clic droit = assigner / MIDI Learn). |
| **Conditions** | `1:2`… `8:8`, `FILL` / `!FILL`, `PRE` / `!PRE`, `NEI` / `!NEI`, `1ST` / `!1ST` (clic sur CONDITION = la liste expliquée). |
| **GÉNÉRER** | Euclidien, aléatoire, muter, vélocités, accidents, locks au hasard, hauteurs, décaler, inverser, découper. **Ctrl+Z** si ça ne plaît pas. |
| **SONS** | Navigateur de WAV, **rééchantillonner** le pattern et le **découper** en tranches. |
| **Annuler** | **Ctrl+Z** / **Ctrl+Y** (64 niveaux) : pas, locks, réglages de piste, scènes, réglages de son. |

![KINETAKT — réverbe et delay partagés (FUNC + FLTR)](docs/apercu-fx.png)

![KINETAKT — forme d'onde et tranches sur la page SRC](docs/apercu-onde.png)

## 03 // RELIER À ABLETON — CONNECT TO ABLETON

1. Installe **[loopMIDI](https://www.tobias-erichsen.de/software/loopmidi.html)** (gratuit) et crée un port avec le bouton **+**.
2. Dans KINETAKT, clique sur **SORTIE MIDI** et choisis le port loopMIDI. Passe une piste en **MIDI** (bouton SON | MIDI à droite) et choisis son **CANAL MIDI** juste à côté.
3. Dans Ableton : **Préférences → Link, Tempo & MIDI**, ligne d'entrée loopMIDI : **Piste = On** (notes) et **Sync = On** (horloge). Dans Live, clique sur **EXT** à côté du tempo pour suivre KINETAKT.
4. Sur une piste MIDI d'Ableton : entrée = loopMIDI, canal = celui de la piste KINETAKT, **Monitor = In**.

Le bouton **CLOCK** coupe ou rétablit l'envoi de l'horloge. Les notes MIDI sont envoyées au moment où le son de KINETAKT sort des haut-parleurs, pour rester calées.

## 04 // RACCOURCIS — SHORTCUTS

`Espace` lecture / stop · `1`–`8` et `Q`–`I` = les 16 touches de pas · `T` maintenu = TRK · `P` maintenu = PTN · `Ctrl` = FUNC · `M` = mode MUTE · `F` maintenu = FILL · `F1`–`F6` touches de page · `Échap` relâcher · `Suppr` effacer les locks · `←` `→` pages de pas (ou micro-timing du pas choisi) · `↑` `↓` pistes (ou retrig) · `Ctrl+R` LIVE REC · `Ctrl+S` / `Ctrl+O` / `Ctrl+N` · `Ctrl+C` / `Ctrl+V` · `Ctrl+Z` / `Ctrl+Y` · `Maj` + potard = réglage fin.

## 05 // FICHIERS — FILES

| Fichier | Contenu |
|:--|:--|
| `.kinetakt` | Projet complet : patterns, pistes, locks, song, kits. |
| `.kicklab` | Projet KICK : **FICHIER → Importer un projet KICK** convertit ses pas en trigs. |
| `.kickkit` | Kit de 16 sons et leurs réglages (compatible KICK). |
| `.wav` | **FICHIER → Exporter le pattern en WAV** : 1, 2, 4 ou 8 cycles du pattern, 48 kHz / 24 bits. Choisis 4 cycles si tu utilises des conditions (1:4, !1ST…). |
| `…-T03-….wav` | **FICHIER → Exporter les pistes séparées (stems)** : le mix plus un WAV par piste son, même durée, prêts à glisser dans Ableton ou dans ta banque de loops. |

L'historique des versions est dans [CHANGELOG.md](CHANGELOG.md). Les réglages des macros, du crossfader et des appareils MIDI sont gardés à côté de `KINETAKT.exe` (`KINETAKT-settings.txt`, `KINETAKT-devices.txt`).

## 06 // FEUILLE DE ROUTE — ROADMAP

- [x] Séquenceur 16 pistes × 64 pas, longueur et vitesse par piste
- [x] Parameter locks, trigless locks, trig conditions, probabilité, micro-timing, retrig
- [x] Pistes son (samples + 4 effets) et pistes MIDI, horloge MIDI
- [x] Macros M1–M8 avec MIDI Learn, import des projets KICK
- [x] Scènes avec crossfader A/B, parameter slide (0.2.0)
- [x] Copier / coller de pas et de pages, annuler / rétablir (0.2.0)
- [x] LFO par piste, mode pads pour l'entrée MIDI (0.3.0)
- [x] Générateur (euclidien, aléatoire, mutation, accidents), export des stems (0.4.0)
- [x] Navigateur de sons, rééchantillonnage, découpage en tranches (0.5.0)
- [x] Version VST3 pour Ableton : synchro Live, sorties séparées, état dans le set (0.6.0)
- [x] Réverbe et delay partagés avec envois verrouillables, timing à l'échantillon près, ergonomie (0.7.0)
- [x] Nouveau nom KINETAKT, première version stable (0.7.1)
- [x] Prise en main simplifiée et mode d'emploi illustré (0.8.0)
- [x] Filtre par piste, sample par pas, accords et arpégiateur MIDI (0.9.0)
- [x] Interface façon Elektron : écran, potards A–H, touches de page et de pas, modes TRK / PTN / MUTE / PADS (0.10.0)

## 07 // COMPILER — BUILD FROM SOURCE

Windows, Visual Studio 2022 + CMake (le VST3 télécharge JUCE automatiquement) :

```powershell
cmake -S . -B build -A x64 -DKINETAKT_PLUGIN=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Linux (tests du moteur et rendu de l'interface en PNG) : `cmake -S . -B build -DTRIG_UI_HARNESS=ON && cmake --build build && ./build/TRIG-Test`.
Compilation croisée MinGW : `-DCMAKE_TOOLCHAIN_FILE=tools/mingw.cmake`.

## 08 // LICENCE & SOURCES

KINETAKT est libre et gratuit, sous **AGPL-3.0-or-later**. Il est construit sur le moteur **KICK** d'ANKS Labs, basé sur le code ouvert **AudIO / KICK de Music Tribe** ([0700-AAM](https://github.com/MusicTribeOpenSource/0700-AAM), AGPL-3.0), le plugin utilise **[JUCE](https://juce.com)** (AGPLv3), avec les effets **[Airwindows](https://www.airwindows.com/)** de Chris Johnson (MIT) et **AudioFile** d'Adam Stark (MIT). Détails : [NOTICES.txt](NOTICES.txt).

L'ergonomie s'inspire des machines **Elektron**. Elektron, Ableton, Behringer, Music Tribe et KICK sont des marques de leurs propriétaires ; ANKS Labs n'est ni affilié à ces fabricants ni approuvé par eux.

---

<div align="center">

**ANKS LABS // EXPERIMENTAL AUDIO DEVELOPMENT**

</div>

## Attribution / Paternité

Contributions originales : **Aniki Shad / ANKS Labs**. La réutilisation est encouragée dans le respect de la licence et des [mentions d'attribution](ATTRIBUTION.md), sans effacer les crédits des tiers.

Original contributions: **Aniki Shad / ANKS Labs**. Reuse is welcome under the applicable licence; see [attribution terms](ATTRIBUTION.md) and preserve third-party credits.

