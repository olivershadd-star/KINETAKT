#!/usr/bin/env python3
"""Builds docs/MODE-EMPLOI-KINETAKT.pdf from the interface screenshots.

Screenshots come from the Cairo harness (TRIG-UI-Render, Linux build with
-DTRIG_UI_HARNESS=ON, run with the demo kit next to it):
    python3 tools/make_manual.py <screenshots folder> <version>
Needs Pillow and reportlab, and the DejaVu fonts.
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont
from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import (Image as RLImage, KeepTogether, PageBreak, Paragraph, SimpleDocTemplate, Spacer, Table,
                                TableStyle)

SHOTS = sys.argv[1] if len(sys.argv) > 1 else "."
VERSION = sys.argv[2] if len(sys.argv) > 2 else "0.8.0"
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "docs", "MODE-EMPLOI-KINETAKT.pdf")
WORK = os.path.join("/tmp", "kinetakt-manual")
os.makedirs(WORK, exist_ok=True)

FONT_DIR = "/usr/share/fonts/truetype/dejavu/"
pdfmetrics.registerFont(TTFont("Sans", FONT_DIR + "DejaVuSans.ttf"))
pdfmetrics.registerFont(TTFont("Sans-Bold", FONT_DIR + "DejaVuSans-Bold.ttf"))
pdfmetrics.registerFontFamily("Sans", normal="Sans", bold="Sans-Bold", italic="Sans", boldItalic="Sans-Bold")

RED, BLUE, INK, MUTED = "#EF343E", "#19B9FF", "#10151E", "#5A6270"
title = ParagraphStyle("t", fontName="Sans-Bold", fontSize=26, leading=32, textColor=colors.HexColor(INK))
h1 = ParagraphStyle("h1", fontName="Sans-Bold", fontSize=17, leading=22, spaceBefore=4, spaceAfter=8, textColor=colors.HexColor(INK))
h2 = ParagraphStyle("h2", fontName="Sans-Bold", fontSize=12.5, leading=16, spaceBefore=8, spaceAfter=4, textColor=colors.HexColor("#1C6FA8"))
body = ParagraphStyle("b", fontName="Sans", fontSize=10.5, leading=14.5, spaceAfter=5)
small = ParagraphStyle("s", fontName="Sans", fontSize=9.5, leading=13, textColor=colors.HexColor(MUTED))
cell = ParagraphStyle("c", fontName="Sans", fontSize=9.5, leading=12.5)
cellb = ParagraphStyle("cb", parent=cell, fontName="Sans-Bold")
center = ParagraphStyle("ce", parent=small, alignment=TA_CENTER)

marker_font = ImageFont.truetype(FONT_DIR + "DejaVuSans-Bold.ttf", 26)


def annotate(name, boxes):
    """Numbered red frames on a 1600×900 screenshot. boxes = [(x, y, w, h, number)]"""
    image = Image.open(os.path.join(SHOTS, name)).convert("RGB")
    draw = ImageDraw.Draw(image)
    for x, y, w, h, number in boxes:
        draw.rounded_rectangle([x - 3, y - 3, x + w + 3, y + h + 3], radius=10, outline=RED, width=4)
        cx, cy = x + 2, y + 2
        draw.ellipse([cx - 19, cy - 19, cx + 19, cy + 19], fill=RED, outline="white", width=3)
        text = str(number)
        bounds = draw.textbbox((0, 0), text, font=marker_font)
        draw.text((cx - (bounds[2] - bounds[0]) / 2 - bounds[0], cy - (bounds[3] - bounds[1]) / 2 - bounds[1]), text, fill="white",
                  font=marker_font)
    path = os.path.join(WORK, name)
    image.save(path)
    return path


def picture(name, boxes=(), caption=None, size=176):
    path = annotate(name, boxes)
    width = size * mm
    parts = [RLImage(path, width=width, height=width * 900 / 1600)]
    if caption:
        parts.append(Paragraph(caption, center))
    parts.append(Spacer(1, 6))
    return KeepTogether(parts)


def legend(rows):
    data = [[Paragraph(f"<font color='{RED}'><b>{n}</b></font>", cellb), Paragraph(t, cell)] for n, t in rows]
    table = Table(data, colWidths=[9 * mm, 171 * mm])
    table.setStyle(TableStyle([("VALIGN", (0, 0), (-1, -1), "TOP"), ("BOTTOMPADDING", (0, 0), (-1, -1), 2), ("TOPPADDING", (0, 0), (-1, -1), 2)]))
    return table


def grid(rows, widths=(45, 135)):
    data = [[Paragraph(a, cellb), Paragraph(b, cell)] for a, b in rows]
    table = Table(data, colWidths=[w * mm for w in widths])
    table.setStyle(TableStyle([("VALIGN", (0, 0), (-1, -1), "TOP"), ("GRID", (0, 0), (-1, -1), .4, colors.HexColor("#C9CED6")),
                               ("BACKGROUND", (0, 0), (0, -1), colors.HexColor("#EEF2F6")), ("TOPPADDING", (0, 0), (-1, -1), 3),
                               ("BOTTOMPADDING", (0, 0), (-1, -1), 3)]))
    return table


def P(text):
    return Paragraph(text, body)


def steps(items):
    return [Paragraph(f"<b>{i}.</b> {t}", body) for i, t in enumerate(items, 1)]


story = []
# ---------------------------------------------------------------- cover
story += [Spacer(1, 30 * mm), Paragraph("KINETAKT", title), Spacer(1, 2 * mm),
          Paragraph("Mode d'emploi · séquenceur à la Elektron, pistes son et MIDI", h1),
          Paragraph(f"Version {VERSION} · ANKS Labs · logiciel libre et gratuit (AGPL-3.0)", small), Spacer(1, 8 * mm),
          picture("ui-1-demo.png"), Spacer(1, 6 * mm),
          P("KINETAKT se présente comme une machine Elektron : un écran au centre, 8 potards A à H, des touches de page, "
            "16 touches de pas et quelques touches de fonction. Tout se fait avec ces éléments ; ce guide les présente dans l'ordre."),
          P("<b>La règle d'or :</b> si quelque chose ne réagit pas, regarde la barre tout en bas. Elle dit ce qui se passe, "
            "et affiche une aide quand tu survoles un élément. Le bandeau au-dessus des touches de pas rappelle le mode en cours."),
          PageBreak()]

# ---------------------------------------------------------------- 1
story += [Paragraph("1. Le panneau", h1),
          picture("ui-1-demo.png", [(16, 80, 286, 280, 1), (316, 16, 740, 46, 2), (316, 64, 740, 272, 3), (328, 344, 716, 206, 4),
                                    (1076, 16, 508, 372, 5), (1076, 400, 508, 70, 6), (1076, 480, 508, 84, 7), (316, 596, 760, 40, 8),
                                    (316, 660, 1262, 110, 9), (16, 596, 286, 174, 10)]),
          legend([(1, "<b>Touches de fonction</b> : TRK (piste), PTN (pattern), MUTE, FUNC (fonction secondaire, ou touche Ctrl), "
                      "PERF (scènes et macros), SONS, FICHIER, KIT, SONG, RÉGLAGES, GÉNÉRER, COPIER…, la sortie MIDI et les flèches."),
                  (2, "<b>Haut de l'écran</b> : pattern (A–P), piste active (clic = menu de la piste), TEMPO, SWING, LONG. MAÎTRE "
                      "(clic = liste, ou glisser / molette)."),
                  (3, "<b>La page</b> : son nom (TRIG, SRC, FLTR…) et un dessin : forme d'onde, courbe du filtre, enveloppe, LFO…"),
                  (4, "<b>Les 8 paramètres de la page</b>, rangés comme les potards : A B C D en haut, E F G H en bas. "
                      "On peut aussi les tourner directement ici."),
                  (5, "<b>Les potards A–H</b> : glisser vers le haut ou la droite = monter, molette aussi, Maj = réglage fin, "
                      "double-clic = valeur par défaut."),
                  (6, "<b>Les touches de page</b> : TRIG, SRC, FLTR, AMP, FX, MOD. FUNC + FLTR ou FUNC + AMP = réverbe et delay communs."),
                  (7, "<b>La piste</b> : LONGUEUR, VITESSE, SON ou MIDI, SAMPLE (charger) ou CANAL MIDI ; copier, coller, effacer la piste."),
                  (8, "<b>PAGE et voyants 1:4…4:4</b> : une piste a jusqu'à 64 pas, vus 16 par 16. Un voyant « + » rallonge la piste."),
                  (9, "<b>Les 16 touches de pas</b> : rouge = trig, rouge pâle = lock sans note, blanc = tête de lecture."),
                  (10, "<b>Transport</b> : REC (GRID ↔ PADS), ▶, ■, FILL, LIVE REC et CLOCK (horloge MIDI).")]),
          PageBreak()]

# ---------------------------------------------------------------- 2
story += [Paragraph("2. Premier son en 2 minutes", h1)]
story += steps(["Lance <b>KINETAKT.exe</b> (ou le plugin dans Ableton). La démo est chargée.",
                "Clique ▶ (ou Espace). Dans Ableton, lance la lecture de Live.",
                "Clique <b>TRK</b> puis la touche de pas <b>1</b> : tu es sur la piste 1 (grosse caisse).",
                "Clique des touches de pas éteintes : elles s'allument en rouge et jouent. Re-clic sur un pas choisi (contour orange) = l'éteindre.",
                "Clique <b>PERF</b> et glisse le crossfader vers la droite : la basse se ferme, la caisse claire et le clap partent dans les effets. "
                "Les potards A–H sont alors les 8 macros. Re-clic sur PERF pour revenir.",
                "Clique <b>TRK</b> puis <b>13</b> (la basse), puis la touche de page <b>FLTR</b> : tourne A (FRÉQUENCE) et B (RÉSONANCE).",
                "Pour changer un son : SAMPLE ▾ (à droite), ou <b>SONS</b> pour parcourir tes dossiers, ou glisse un WAV sur la fenêtre."])
story += [Spacer(1, 4), Paragraph("Au clavier de l'ordinateur", h2),
          P("<b>1 à 8</b> et <b>Q à I</b> = les 16 touches de pas · <b>T</b> maintenu = TRK · <b>P</b> maintenu = PTN · <b>Ctrl</b> = FUNC · "
            "<b>Espace</b> = lecture · <b>F</b> maintenu = FILL · <b>F1–F6</b> = touches de page · <b>M</b> = mode MUTE · "
            "flèches = pages de pas et pistes, ou micro-timing / retrig quand un pas est choisi."),
          PageBreak()]

# ---------------------------------------------------------------- 3
story += [Paragraph("3. Les modes des touches de pas", h1),
          P("Comme sur une Elektron, les 16 touches changent de rôle. Le bandeau à droite au-dessus d'elles indique le mode."),
          grid([("GRID (REC allumé)", "Mode normal : les touches posent et retirent les trigs de la piste active."),
                ("PADS (REC éteint)", "Les touches jouent les pistes 1 à 16, comme des pads. Avec <b>LIVE REC</b> et la lecture lancée, ce que tu joues s'enregistre."),
                ("TRK", "Clique TRK puis une touche : choisir la piste. Clic droit sur une touche = menu de la piste."),
                ("PTN", "Clique PTN puis une touche : choisir le pattern A–P (il démarre à la fin de la boucle). Clic droit = copier, coller, effacer."),
                ("MUTE", "Vert = la piste joue. Clic = la rendre muette ou la rallumer, clic droit = solo."),
                ("FUNC", "La prochaine action fait sa fonction secondaire (écrite en orange) : FUNC + clic sur un pas = lock sans note.")]),
          Spacer(1, 6), picture("ui-6-trk.png", [(16, 80, 88, 48, 1), (316, 660, 1262, 130, 2)], size=150),
          legend([(1, "TRK allumé…"), (2, "…les touches montrent les pistes (la piste active est allumée, les autres clignotent quand elles jouent).")]),
          picture("ui-7-mute.png", [(214, 80, 88, 48, 1), (316, 660, 1262, 130, 2)], size=150),
          legend([(1, "MUTE allumé…"), (2, "…vert = la piste joue, éteint = muette (ici la piste 3).")]),
          PageBreak()]

# ---------------------------------------------------------------- 4
story += [Paragraph("4. Le séquenceur : page TRIG", h1),
          picture("ui-3-trig.png", [(472, 660, 72, 110, 1), (316, 64, 740, 272, 2), (328, 344, 716, 206, 3), (16, 370, 286, 106, 4)], size=160),
          legend([(1, "<b>Pas choisi</b> (contour orange) : clic sur un pas éteint = il joue et il est choisi ; clic sur un autre pas allumé = il devient le pas choisi ; "
                      "re-clic = il s'éteint."),
                  (2, "La page TRIG montre le pas choisi et toute la piste en petit (jusqu'à 64 pas)."),
                  (3, "Ses 8 réglages (tableau ci-dessous). Sans pas choisi, NOTE, VÉLOCITÉ et LONGUEUR règlent les futurs pas."),
                  (4, "Avec un pas choisi, les flèches ◀ ▶ règlent son micro-timing et ▲ ▼ son retrig, comme en maintenant un pas sur la machine.")]),
          grid([("NOTE", "Pistes MIDI : la note jouée. (Pistes son : la hauteur se règle avec PITCH, page SRC.)"),
                ("VÉLOCITÉ", "La force de la frappe (1 à 127)."),
                ("LONGUEUR", "Combien de pas la note dure."),
                ("PROBABILITÉ", "Chance que le pas joue à chaque passage."),
                ("CONDITION", "Clic = liste : <b>1:4</b> = au 1er passage sur 4, <b>FILL</b> = seulement avec FILL, <b>1ST</b> = premier passage, "
                              "<b>PRE</b> = si le pas précédent a joué, <b>NEI</b> = si la piste du dessus a joué…"),
                ("MICRO", "Décale le pas un peu avant ou après (en 24e de pas)."),
                ("RETRIG", "Répète le son 2 à 8 fois dans le pas."),
                ("SLIDE", "Glisse vers les valeurs du pas suivant, comme une 303.")]),
          Spacer(1, 4),
          P("<b>Longueur, vitesse, swing :</b> LONGUEUR et VITESSE à droite (chaque piste a les siennes : polyrythmes), SWING et LONG. MAÎTRE "
            "en haut de l'écran. <b>GÉNÉRER</b> : euclidien, aléatoire, humaniser, décaler, inverser, découper un sample (Ctrl+Z pour annuler)."),
          PageBreak()]

# ---------------------------------------------------------------- 5
story += [Paragraph("5. Varier un son pas par pas : les parameter locks", h1),
          P("Un <b>lock</b> change un réglage de son pour un seul pas. Sur la machine, on maintient une touche de pas et on tourne un potard ; "
            "à la souris, on <b>maintient le pas par un clic droit</b> (HOLD)."),
          picture("ui-2-locks.png", [(550, 660, 72, 110, 1), (1076, 16, 121, 182, 2), (316, 806, 1268, 40, 3)], size=160),
          legend([(1, "<b>Clic droit</b> sur un ou plusieurs pas : ils sont maintenus (contour blanc)."),
                  (2, "Tourne un potard sur n'importe quelle page (ici PITCH, page SRC) : il devient rouge, sa case à l'écran porte un « L ». "
                      "Double-clic ou clic droit sur le potard = retirer le lock."),
                  (3, "Le bandeau rouge le confirme. COPIER LES PAS / COLLER ICI / EFFACER LOCKS / RELÂCHER (ou Échap).")]),
          Paragraph("Les gestes rapides", h2),
          P("Touche un potard, puis <b>maintiens le clic sur un pas et tourne la molette</b> : ce potard est verrouillé sur ce pas. "
            "<b>FUNC + clic</b> sur un pas éteint = lock sans note (trigless) : le son change à partir de là sans rejouer."),
          PageBreak()]

# ---------------------------------------------------------------- 6
story += [Paragraph("6. Le son d'une piste : SRC, FLTR, AMP, FX", h1),
          Paragraph("SRC : le sample", h2),
          picture("ui-15-src.png", [(316, 100, 740, 240, 1), (328, 344, 716, 206, 2)], size=130),
          legend([(1, "La forme d'onde : trait vert = START, rouge = END, traits orange = tranches d'un sample découpé."),
                  (2, "PITCH, START, END, LEVEL, PAN et <b>SAMPLE</b> : un autre son pour certains pas (clic = la réserve du projet, "
                      "« Ajouter un WAV… » ; puis maintiens des pas et tourne SAMPLE).")]),
          Paragraph("FLTR : le filtre", h2),
          picture("ui-10-filter.png", [(316, 100, 740, 240, 1), (328, 344, 716, 206, 2)], size=130),
          legend([(1, "La courbe du filtre ; le trait orange montre jusqu'où l'enveloppe l'ouvre."),
                  (2, "FRÉQUENCE, RÉSONANCE, TYPE (clic = liste : passe-bas 24 / 12, passe-haut, passe-bande, coupe-bande), PROFONDEUR (+ / −), "
                      "puis l'enveloppe ATTACK, DECAY, SUSTAIN, RELEASE.")]),
          PageBreak(),
          Paragraph("AMP : l'enveloppe et les envois", h2),
          picture("ui-12-amp.png", [(316, 100, 740, 240, 1), (328, 344, 716, 206, 2)], size=130),
          legend([(1, "L'enveloppe du volume dessinée."),
                  (2, "ATTACK, DECAY (« entier » = tout le sample ; une valeur raccourcit le son), SUSTAIN, RELEASE, "
                      "ENVOI RÉVERBE et ENVOI DELAY vers les effets communs.")]),
          Paragraph("FX : 4 effets par piste", h2),
          picture("ui-5-fx-empty.png", [(470, 64, 460, 36, 1), (328, 108, 716, 226, 2)], size=130),
          legend([(1, "FX 1 à 4 : re-clic sur la touche FX = emplacement suivant. Clic sur le nom = changer d'effet ; ACTIF / BYPASS à droite."),
                  (2, "Emplacement vide : clique dedans pour choisir parmi 31 effets (filtres, saturations, compresseurs, delays, lo-fi…).")]),
          PageBreak()]

# ---------------------------------------------------------------- 7
story += [Paragraph("7. Réverbe et delay communs", h1),
          P("FUNC + FLTR (ou FUNC + AMP) ouvre la page des effets partagés par toutes les pistes, comme sur une Digitakt. "
            "Chaque piste y envoie du son avec ENVOI RÉVERBE et ENVOI DELAY (page AMP), verrouillables par pas."),
          picture("ui-13-shared.png", [(328, 344, 352, 206, 1), (688, 344, 356, 206, 2), (940, 64, 106, 36, 3)], size=160),
          legend([(1, "<b>Réverbe</b> : DÉCLIN, TAILLE, TIMBRE, RETOUR."),
                  (2, "<b>Delay</b> calé sur le tempo : TEMPS (clic = liste), RÉINJ., TIMBRE, RETOUR."),
                  (3, "<b>PING-PONG</b> : les échos alternent gauche / droite.")]),
          PageBreak()]

# ---------------------------------------------------------------- 8
story += [Paragraph("8. Faire bouger le son : MOD et PERF", h1),
          Paragraph("MOD : le LFO de la piste", h2),
          picture("ui-9-lfo.png", [(316, 100, 740, 240, 1), (328, 344, 716, 206, 2)], size=130),
          legend([(1, "La forme du LFO et sa destination ; le point vert = sa valeur en direct."),
                  (2, "FORME, CYCLE, PROFONDEUR (+ / −, à 0 rien ne bouge), DESTINATION (clic = liste : filtre, hauteur, PAN, envois…), MODE "
                      "(LIBRE, TRIG = repart à chaque pas, UNE FOIS).")]),
          Paragraph("PERF : scènes, crossfader et macros", h2),
          picture("ui-8-perf.png", [(328, 108, 716, 120, 1), (328, 250, 716, 60, 2), (1076, 16, 508, 372, 3)], size=130),
          legend([(1, "16 scènes. Clic = <b>éditer</b> la scène (en vert) : quitte PERF et tourne les potards de n'importe quelle piste, "
                      "ils écrivent dans la scène. Clic droit = la mettre en A ou en B, copier, effacer."),
                  (2, "Le <b>crossfader</b> passe de la scène A à la scène B (dans la démo, B est une version dub). Clic droit = MIDI Learn."),
                  (3, "En PERF, les potards A–H sont les <b>8 macros</b>. Clic droit sur une macro = l'assigner au dernier potard touché, ou MIDI Learn.")]),
          PageBreak()]

# ---------------------------------------------------------------- 9
story += [Paragraph("9. Patterns, morceau, sons", h1),
          grid([("PTN + touche", "Jouer un autre pattern A–P (en fin de boucle). Clic droit = copier / coller / effacer."),
                ("COPIER…", "Copier, coller ou effacer le pattern en cours."),
                ("SONG", "Enchaîne des patterns (A ×4, B ×2…) pour construire un morceau."),
                ("KIT", "Chaque pattern utilise un kit de 16 sons. Plusieurs patterns peuvent partager le même kit."),
                ("SONS", "Navigateur : clic = écouter, double-clic = charger sur la piste active. RÉÉCHANTILLONNER enregistre le pattern dans un WAV ; "
                         "DÉCOUPER le joue en tranches."),
                ("FICHIER", "Nouveau, ouvrir, enregistrer (.kinetakt), importer un projet KICK, kits, exporter le pattern en WAV et les pistes séparées."),
                ("Ctrl+Z / Ctrl+Y", "Annuler / rétablir (64 fois).")]),
          Spacer(1, 6), picture("ui-11-browser.png", caption="Le navigateur SONS"),
          PageBreak()]

# ---------------------------------------------------------------- 10 MIDI
story += [Paragraph("10. Les pistes MIDI : piloter un synthé", h1),
          P("Choisis la piste (TRK + touche), puis <b>MIDI</b> à droite. Les touches de page changent de sens : <b>SRC = notes</b> (accords et "
            "arpégiateur), <b>AMP = CC</b>, <b>MOD = LFO</b>. Règle le CANAL MIDI à droite et la SORTIE MIDI à gauche (loopMIDI pour Ableton, "
            "ou MIDI du plugin)."),
          picture("ui-4-midi.png", [(316, 100, 740, 240, 1), (328, 344, 530, 100, 2), (328, 450, 716, 100, 3)], size=140),
          legend([(1, "Le clavier montre l'accord joué."),
                  (2, "<b>NOTE 2, 3, 4</b> : notes ajoutées (clic = liste : tierce, quinte, septième…), verrouillables par pas."),
                  (3, "<b>Arpégiateur</b> : MODE, VITESSE, OCTAVES, LONG. Il égrène l'accord pendant la LONGUEUR du pas (page TRIG).")]),
          picture("ui-14-cc.png", [(328, 344, 716, 206, 1)], size=140),
          legend([(1, "<b>Page CC</b> : 8 contrôleurs ; molette sur le nom = numéro de CC, puis PITCH BEND et AFTERTOUCH après le 127. "
                      "Verrouillables par pas.")]),
          PageBreak()]

# ---------------------------------------------------------------- 10
story += [Paragraph("11. Dans Ableton (plugin VST3)", h1)]
story += steps(["Copie le dossier <b>KINETAKT.vst3</b> du ZIP dans <b>C:\\Program Files\\Common Files\\VST3</b>. "
                "Si tu avais l'ancienne version ELEKTAKT, supprime d'abord <b>ELEKTAKT.vst3</b>.",
                "Dans Live : Préférences → Plug-ins → Dossier système VST3 = On, puis <b>Relancer l'analyse</b>.",
                "Navigateur : Plug-ins → <b>ANKS Labs → KINETAKT</b>, glisse-le sur une piste MIDI.",
                "Lance la lecture de Live : KINETAKT suit le tempo et la position (bouton SYNC LIVE)."])
story += [grid([("Sorties séparées", "Clic sur le nom de la piste en haut de l'écran (ou clic droit sur TRK) → Sortie audio de la piste → Sortie 2 à 9. Dans Live, crée une "
                                     "piste audio : Audio From = la piste de KINETAKT → KINETAKT / Sortie 2… Idéal pour enregistrer des stems."),
                ("Pistes MIDI vers un synthé de Live", "SORTIE DES PISTES MIDI = MIDI du plugin, puis sur la piste du synthé : MIDI From = la piste de KINETAKT."),
                ("Jouer depuis un clavier", "Les notes reçues jouent la piste choisie (ou les 16 pistes en mode pads, dans RÉGLAGES). Avec LIVE REC, elles s'enregistrent."),
                ("Sauvegarde", "Tout est enregistré dans le set Live.")]),
          Spacer(1, 10), Paragraph("Raccourcis clavier", h2),
          grid([("Espace", "Lecture / stop (application autonome)"), ("1–8, Q–I", "Les 16 touches de pas"), ("T / P maintenus", "TRK / PTN"),
                ("Ctrl", "FUNC"), ("M", "Mode MUTE"), ("F (maintenu)", "FILL"), ("Échap", "Relâcher, quitter TRK / PTN / MUTE, finir l'édition de scène"),
                ("Suppr", "Effacer les locks des pas maintenus"), ("← →", "Pages de pas, ou micro-timing du pas choisi"),
                ("↑ ↓", "Pistes, ou retrig du pas choisi"), ("F1 – F6", "Touches de page TRIG SRC FLTR AMP FX MOD (Maj = FUNC)"),
                ("Ctrl+R", "LIVE REC"), ("Ctrl+S / Ctrl+O / Ctrl+N", "Enregistrer / ouvrir / nouveau"),
                ("Ctrl+C / Ctrl+V", "Copier / coller les pas maintenus ou la piste"), ("Ctrl+Z / Ctrl+Y", "Annuler / rétablir"),
                ("Maj + potard", "Réglage fin")]),
          PageBreak()]

# ---------------------------------------------------------------- lexique
story += [Paragraph("Petit lexique", h1),
          grid([("Pas (step)", "Une case du séquenceur : 16 pas = une mesure en doubles croches."),
                ("Trig", "Un pas allumé : il déclenche le son ou la note."),
                ("Parameter lock", "Un réglage de son valable pour un seul pas."),
                ("Trigless lock", "Un lock sur un pas vide : change le son sans rien jouer."),
                ("Condition", "Règle qui décide si un pas joue (1:4, FILL, 1ST…)."),
                ("Probabilité", "Chance qu'un pas joue."),
                ("Micro-timing", "Petit décalage d'un pas pour le groove."),
                ("Retrig", "Répétition rapide du son dans un pas."),
                ("Slide", "Glissement vers les valeurs du pas suivant."),
                ("Polyrythme", "Pistes de longueurs différentes qui se décalent les unes par rapport aux autres."),
                ("Scène", "Photo de réglages ; le crossfader passe d'une scène à l'autre."),
                ("Macro", "Grand potard raccourci vers un réglage de n'importe quelle piste."),
                ("LFO", "Oscillateur lent qui fait bouger un réglage tout seul."),
                ("Envoi (send)", "Quantité de son envoyée vers la réverbe ou le delay communs."),
                ("Resample", "Enregistrer ce qui joue dans un nouveau sample."),
                ("Chop", "Découper un sample en tranches jouées par les pas."),
                ("Stems", "Un fichier WAV par piste, pour mixer ailleurs.")]),
          Spacer(1, 10),
          Paragraph("KINETAKT s'inspire de la façon de travailler des machines Elektron. Elektron, Digitakt et Ableton sont des marques de "
                    "leurs propriétaires ; ANKS Labs n'est ni affilié à ces fabricants ni approuvé par eux. "
                    "Effets : Airwindows (Chris Johnson, licence MIT).", small)]


def page_decor(canvas, doc):
    canvas.saveState()
    canvas.setFont("Sans", 8)
    canvas.setFillColor(colors.HexColor(MUTED))
    if doc.page > 1:
        canvas.drawString(15 * mm, 10 * mm, f"KINETAKT {VERSION} · mode d'emploi")
        canvas.drawRightString(195 * mm, 10 * mm, str(doc.page))
    canvas.restoreState()


doc = SimpleDocTemplate(OUT, pagesize=A4, leftMargin=15 * mm, rightMargin=15 * mm, topMargin=14 * mm, bottomMargin=16 * mm,
                        title="KINETAKT — mode d'emploi", author="ANKS Labs", subject=f"KINETAKT {VERSION}")
doc.build(story, onFirstPage=page_decor, onLaterPages=page_decor)
print("wrote", OUT)
