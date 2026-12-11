#!/usr/bin/env python3
"""option_text.py: the texts of the PC build's rows of the option screen, in each release's language.

Writes port/include/pc_option_text.h (PCT_* strings, chosen by DW2_REGION) from the table below. Run it after a
change here:  python3 tools/pc_port/option_text.py

Each release shows text its own way, which is why the strings are generated and not typed:
  US, Europe   plain ASCII. In a help line "|" is the cross button's sign.
  France       labels and choices in capitals without accents, as the game's own are (DIFFICULTE, CARTE MEMOIRE).
               Help lines have accents, as bytes of the game's own: e-acute b2, e-grave b3, a-grave b1,
               e-circumflex b4, i-circumflex b6, i-diaeresis b7, u-circumflex b9, o-circumflex ba, a-circumflex bc.
               (No c-cedilla or u-grave was found in the game's texts: none is used here.)
  Germany      labels and choices: [ ] ^ are the capitals A O U with umlaut (LAUTST[RKE); help lines: { | } are
               a u o with umlaut (zur|ck, w{hlen). No sharp s is used here.
  Japan        labels and choices in English, as the game's own are; help lines in Japanese, Shift-JIS. Its text
               font holds only the 1252 characters the game itself uses (knjfont, a sorted code table in its
               executable), and one it lacks is drawn as a gap: a line is checked against that table before it
               goes in here. Lacking, among others: the kanji of "subtitle", "sound", "vertical" and "outline",
               and the katakana da and wa, so those words are said another way below.
The table's own texts are the port's; the game's wording was the model for the style ("... using the directional
button.", "a l'aide de la touche directionnelle", "mit dem Richtungstaste", the Japanese help's two sentences).
"""
import os

FR_HELP = {'é': 0xb2, 'è': 0xb3, 'à': 0xb1, 'ê': 0xb4, 'î': 0xb6, 'ï': 0xb7, 'û': 0xb9, 'ô': 0xba, 'â': 0xbc}
DE_HELP = {'ä': '{', 'ü': '|', 'ö': '}'}
DE_LABEL = {'Ä': '[', 'Ö': ']', 'Ü': '^'}

# id: (English, French, German, Japanese or None for "as English")
LABELS = {
    'MOVIES': ('MOVIES', 'CINEMATIQUES', 'FILME'),
    'MOVIES_0': ('ORIGINAL', 'ORIGINALES', 'ORIGINAL'),
    'MOVIES_1': ('SUBTITLED', 'SOUS-TITREES', 'UNTERTITELT'),
    'CAMSTICK': ('CAMERA STICK', 'STICK CAMERA', 'KAMERA-STICK'),
    'OFF': ('OFF', 'OFF', 'AUS'),
    'ON': ('ON', 'ON', 'EIN'),
    'TEXT': ('TEXT', 'TEXTE', 'TEXT'),
    'VOICE': ('VOICE', 'VOIX', 'STIMMEN'),
    'LANG_JP': ('JAPANESE', 'JAPONAIS', 'JAPANISCH'),
    'LANG_EN': ('ENGLISH', 'ANGLAIS', 'ENGLISCH'),
    'LANG_EN_US': ('ENGLISH US', 'ANGLAIS US', 'ENGLISCH US'),
    'LANG_EN_EU': ('ENGLISH EU', 'ANGLAIS EU', 'ENGLISCH EU'),
    'LANG_FR': ('FRENCH', 'FRANCAIS', 'FRANZÖSISCH'),
    'LANG_DE': ('GERMAN', 'ALLEMAND', 'DEUTSCH'),
    'GRAPHICS': ('GRAPHICS', 'GRAPHISMES', 'GRAFIK'),
    'RES': ('RESOLUTION', 'RESOLUTION', 'AUFLÖSUNG'),
    'FPS': ('FRAME RATE', 'IMAGES PAR SECONDE', 'BILDRATE'),
    'MODE': ('SCREEN MODE', 'MODE ECRAN', 'BILDSCHIRMMODUS'),
    'MODE_0': ('WINDOW', 'FENETRE', 'FENSTER'),
    'MODE_1': ('FULL SCREEN', 'PLEIN ECRAN', 'VOLLBILD'),
    'MODE_2': ('BORDERLESS', 'SANS BORDURE', 'RAHMENLOS'),
    'UNLOCKED': ('UNLOCKED', 'ILLIMITE', 'UNBEGRENZT'),
    'VSYNC': ('VSYNC', 'SYNCHRO VERTICALE', 'VSYNC'),
    'ASPECT': ('ASPECT RATIO', 'FORMAT IMAGE', 'SEITENVERHÄLTNIS'),
    'AA': ('ANTI-ALIASING', 'ANTICRENELAGE', 'KANTENGLÄTTUNG'),
    'CAMX': ('CAMERA SPEED X', 'VITESSE CAMERA X', 'KAMERATEMPO X'),
    'CAMY': ('CAMERA SPEED Y', 'VITESSE CAMERA Y', 'KAMERATEMPO Y'),
}
HELP = {
    'MOVIES': ("Select the disc's character movies or the Japanese ones with subtitles using the directional button.",
               "Sélectionne les cinématiques du disque ou les japonaises sous-titrées à l'aide de la touche directionnelle.",
               "Mit dem Richtungstaste die Filme der Disc oder die japanischen mit Untertiteln wählen.",
               "ディスクのムービーか、日本語ボイスに英語テキストが付いたムービーを選びます。方向キー左右で選んでください。"),
    'CAMSTICK': ("Turn the camera control of the right analog stick On/Off using the directional button.",
                 "Active/désactive le contrôle de la caméra avec le stick analogique droit.",
                 "Die Kamerasteuerung mit dem rechten Analog-Stick aktivieren/deaktivieren.",
                 "右スティックによるカメラ操作のオン・オフを設定します。方向キー左右で選んでください。"),
    'TEXT': ("Select the language of the text using the directional button.",
             "Sélectionne la langue du texte à l'aide de la touche directionnelle.",
             "Die Sprache der Texte mit dem Richtungstaste wählen.",
             "テキストの言語を設定します。方向キー左右で選んでください。"),
    'VOICE': ("Select the language of the voices using the directional button.",
              "Sélectionne la langue des voix à l'aide de la touche directionnelle.",
              "Die Sprache der Stimmen mit dem Richtungstaste wählen.",
              "ボイスの言語を設定します。方向キー左右で選んでください。"),
    'GRAPHICS': ("Review and adjust the display settings.",
                 "Affiche et modifie les paramètres d'affichage.",
                 "Die Grafikeinstellungen einsehen und ändern.",
                 "画面表示の設定を行います。"),
    'GRAPHICS_DEFAULT': ("Return Graphics settings to default using the | button.",
                         "Rétablit les valeurs par défaut des paramètres Graphismes.",
                         "Die Grafikeinstellungen auf die Standardwerte zurücksetzen.",
                         "画面表示の設定を標準の設定に戻します。○ボタンで決定します。"),
    'RES': ("Select the resolution the game is drawn at using the directional button.",
            "Sélectionne la résolution d'affichage du jeu à l'aide de la touche directionnelle.",
            "Die Auflösung des Spiels mit dem Richtungstaste wählen.",
            "ゲームの解像度を設定します。方向キー左右で選んでください。"),
    'FPS': ("Select the frame rate using the directional button.",
            "Sélectionne le nombre d'images par seconde à l'aide de la touche directionnelle.",
            "Die Bildrate mit dem Richtungstaste wählen.",
            "フレームレートを設定します。方向キー左右で選んでください。"),
    'MODE': ("Select a window, the full screen or a borderless window using the directional button.",
             "Sélectionne une fenêtre, le plein écran ou une fenêtre sans bordure à l'aide de la touche directionnelle.",
             "Mit dem Richtungstaste Fenster, Vollbild oder rahmenloses Fenster wählen.",
             "ウィンドウ、フルスクリーン、フチなしウィンドウから選びます。方向キー左右で選んでください。"),
    'VSYNC': ("Turn vertical sync On/Off using the directional button.",
              "Active/désactive la synchronisation verticale.",
              "Die vertikale Synchronisation aktivieren/deaktivieren.",
              "ＶＳＹＮＣのオン・オフを設定します。方向キー左右で選んでください。"),
    'ASPECT': ("Select the shape of the picture using the directional button. The wide ones show more at the sides.",
               "Sélectionne le format de l'image à l'aide de la touche directionnelle. Les formats larges montrent plus sur les côtés.",
               "Das Seitenverhältnis des Bildes mit dem Richtungstaste wählen. Die breiten Formate zeigen an den Seiten mehr.",
               "画面の比率を設定します。１６：９と２１：９では左右が広く表示されます。方向キー左右で選んでください。"),
    'AA': ("Select how much the edges are smoothed using the directional button. The game is drawn larger and scaled down.",
           "Sélectionne le lissage des contours à l'aide de la touche directionnelle. Le jeu est dessiné plus grand puis réduit.",
           "Die Kantenglättung mit dem Richtungstaste wählen. Das Spiel wird in höherer Auflösung gezeichnet und verkleinert.",
           "モデルのふちをなめらかにする度合いを設定します。方向キー左右で選んでください。"),
    'CAMX': ("Adjust how fast the right analog stick turns the camera sideways using the directional button.",
             "Règle la vitesse de rotation horizontale de la caméra avec le stick analogique droit à l'aide de la touche directionnelle.",
             "Mit dem Richtungstaste einstellen, wie schnell der rechte Analog-Stick die Kamera seitlich dreht.",
             "右スティックでカメラが左右に回る速さを調整します。方向キー左右で調整してください。"),
    'CAMY': ("Adjust how fast the right analog stick tilts the camera up and down using the directional button.",
             "Règle la vitesse d'inclinaison verticale de la caméra avec le stick analogique droit à l'aide de la touche directionnelle.",
             "Mit dem Richtungstaste einstellen, wie schnell der rechte Analog-Stick die Kamera nach oben und unten neigt.",
             "右スティックでカメラが上下に動く速さを調整します。方向キー左右で調整してください。"),
}


def c_string(data):
    """bytes as a C string literal: printable ASCII as it is, the rest as octal escapes"""
    out = []
    for b in data:
        if b in (0x22, 0x5c):
            out.append('\\' + chr(b))
        elif 0x20 <= b < 0x7f:
            out.append(chr(b))
        else:
            out.append('\\%03o' % b)
    return '"' + ''.join(out) + '"'


def encode(text, table):
    out = bytearray()
    for ch in text:
        if ch in table:
            v = table[ch]
            out += bytes([v]) if isinstance(v, int) else v.encode('ascii')
        else:
            assert ord(ch) < 0x7f, 'no way to write %r in %r' % (ch, text)
            out += ch.encode('ascii')
    return bytes(out)


def jp_string(text):
    """Shift-JIS, every byte escaped (a second byte may be a backslash)"""
    return '"' + ''.join('\\%03o' % b for b in text.encode('shift_jis')) + '"'


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    path = os.path.join(here, '..', '..', 'port', 'include', 'pc_option_text.h')
    lines = ['/* pc_option_text.h: the texts of the PC build\'s rows of the option screen, in each release\'s language.',
             '   Written by tools/pc_port/option_text.py from the table there: change them there, not here. */',
             '#ifndef PC_OPTION_TEXT_H', '#define PC_OPTION_TEXT_H', '']
    for cond, k, label_table, help_table in (
            ('#if DW2_REGION == DW2_REGION_FR', 1, {}, FR_HELP),
            ('#elif DW2_REGION == DW2_REGION_DE', 2, DE_LABEL, DE_HELP),
            ('#elif DW2_REGION == DW2_REGION_JP', 3, {}, None),
            ('#else', 0, {}, {})):
        lines.append(cond)
        for name, t in LABELS.items():
            text = t[k] if k < 3 else t[0]                  # Japan's labels are English
            lines.append('#define PCT_%s %s' % (name, c_string(encode(text, label_table))))
        for name, t in HELP.items():
            if k == 3:
                lines.append('#define PCT_%s_HELP %s' % (name, jp_string(t[3])))
            else:
                lines.append('#define PCT_%s_HELP %s' % (name, c_string(encode(t[k], help_table))))
    lines += ['#endif', '', '#endif', '']
    with open(path, 'w', encoding='ascii', newline='\n') as f:
        f.write('\n'.join(lines))
    print('wrote', os.path.normpath(path))


if __name__ == '__main__':
    main()
