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
               executable), and one it lacks is drawn as a gap: jp_string refuses such a line.
               Lacking, among others: the kanji of "subtitle", "sound", "vertical" and "outline", and the katakana
               so, da and wa, so those words are said another way below.
The table's own texts are the port's. A help line says in plain words what the player sees or gets from the choice, and
what it costs, without the terms of graphics programming. It is one scrolling line: keep it under about 125 signs.
"""
import os, re

FR_HELP = {'é': 0xb2, 'è': 0xb3, 'à': 0xb1, 'ê': 0xb4, 'î': 0xb6, 'ï': 0xb7, 'û': 0xb9, 'ô': 0xba, 'â': 0xbc}
DE_HELP = {'ä': '{', 'ü': '|', 'ö': '}'}
DE_LABEL = {'Ä': '[', 'Ö': ']', 'Ü': '^'}

# id: (English, French, German, Japanese or None for "as English")
LABELS = {
    'MOVIES': ('MOVIES', 'CINEMATIQUES', 'FILME'),
    'MOVIES_0': ('ORIGINAL', 'ORIGINALES', 'ORIGINAL'),
    'MOVIES_1': ('SUBTITLED', 'SOUS-TITREES', 'UNTERTITELT'),
    'PROMPTS': ('BUTTON PROMPTS', 'TOUCHES AFFICHEES', 'TASTENSYMBOLE'),
    'PROMPTS_0': ('AUTOMATIC', 'AUTOMATIQUE', 'AUTOMATISCH'),
    'PROMPTS_5': ('KEYBOARD', 'CLAVIER', 'TASTATUR'),
    'PROMPTS_6': ('ORIGINAL', 'ORIGINALES', 'ORIGINAL'),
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
    'MOVIES': ("SUBTITLED plays the character movies in Japanese with English subtitles. ORIGINAL plays the ones on your disc.",
               "SOUS-TITREES : les cinématiques des personnages en japonais avec sous-titres anglais. ORIGINALES : celles de votre disque.",
               "UNTERTITELT zeigt die Filme der Figuren auf Japanisch mit englischen Untertiteln. ORIGINAL zeigt die Filme deiner Disc.",
               "ＳＵＢＴＩＴＬＥＤは日本語ボイスに英語テキストが付いたムービー、ＯＲＩＧＩＮＡＬはディスクのムービーです。"),
    'PROMPTS': ("Choose which buttons the game's texts show. AUTOMATIC shows those of the controller or keyboard you used last.",
                "Choisissez les touches que montrent les textes du jeu. AUTOMATIQUE : celles de la manette ou du clavier que vous utilisez.",
                "Wähle, welche Tasten die Texte des Spiels zeigen. AUTOMATISCH zeigt die des zuletzt benutzten Controllers oder der Tastatur.",
                "画面に表示するボタンの種類を選びます。ＡＵＴＯＭＡＴＩＣは最後に使ったコントローラーかキーボードに合わせます。"),
    'CAMSTICK': ("When ON, the right analog stick turns the camera during battle.",
                 "Sur ON, le stick analogique droit fait tourner la caméra pendant la bataille.",
                 "Auf EIN dreht der rechte Analog-Stick in der Schlacht die Kamera.",
                 "ＯＮにすると、戦闘中に右スティックでカメラを動かせます。"),
    'TEXT': ("Changes the language of the menus and text. The game restarts by itself and returns to this page.",
             "Change la langue des menus et des textes. Le jeu redémarre tout seul et revient à cette page.",
             "Die Sprache der Menüs und Texte ändern. Das Spiel startet von selbst neu und kehrt auf diese Seite zurück.",
             "メニューとテキストの言語を変えます。ゲームは自動で再起動し、この画面に戻ります。"),
    'VOICE': ("Changes the language of the voices. The new voices start when you leave Options.",
              "Change la langue des voix. Les nouvelles voix s'activent en quittant les options.",
              "Die Sprache der Stimmen ändern. Die neuen Stimmen gelten, sobald du die Optionen verlässt.",
              "ボイスの言語を変えます。オプションを終了すると切り替わります。"),
    'GRAPHICS': ("Change the resolution, frame rate, screen mode and other picture settings.",
                 "Règle la résolution, les images par seconde, le mode d'écran et le reste de l'affichage.",
                 "Auflösung, Bildrate, Bildschirmmodus und weitere Bildeinstellungen ändern.",
                 "解像度やフレームレートなど、画面表示の設定を変えます。"),
    'GRAPHICS_DEFAULT': ("Press the | button to return all Graphics settings to default.",
                         "Remet tous les paramètres Graphismes à leurs valeurs par défaut.",
                         "Alle Grafikeinstellungen auf die Standardwerte zurücksetzen.",
                         "画面表示の設定をすべて標準に戻します。○ボタンで決定します。"),
    'RES': ("Higher numbers give a sharper picture but need a faster graphics card.",
            "Des nombres plus élevés donnent une image plus nette, mais demandent une carte graphique plus rapide.",
            "Höhere Werte machen das Bild schärfer, brauchen aber eine schnellere Grafikkarte.",
            "数字が大きいほど画面がきれいになりますが、性能の高いグラフィックボードが必要です。"),
    'FPS': ("Higher numbers give smoother motion but need a faster PC. The game speed stays the same.",
            "Des nombres plus élevés rendent les mouvements plus fluides, mais demandent un PC plus rapide. La vitesse du jeu ne change pas.",
            "Höhere Werte machen Bewegungen flüssiger, brauchen aber einen schnelleren PC. Das Spieltempo bleibt gleich.",
            "数字が大きいほど動きがなめらかになりますが、性能の高いＰＣが必要です。ゲームの速さは変わりません。"),
    'MODE': ("FULL SCREEN and BORDERLESS both fill the screen. BORDERLESS makes it easier to switch to other programs.",
             "PLEIN ECRAN et SANS BORDURE remplissent tout l'écran. SANS BORDURE permet de passer plus facilement à un autre programme.",
             "VOLLBILD und RAHMENLOS füllen den ganzen Bildschirm. Mit RAHMENLOS wechselst du leichter zu anderen Programmen.",
             "ＦＵＬＬ　ＳＣＲＥＥＮとＢＯＲＤＥＲＬＥＳＳは画面全体に表示します。ＢＯＲＤＥＲＬＥＳＳは他のプログラムに切り替えやすくなります。"),
    'VSYNC': ("ON keeps the picture in step with your screen. OFF can make the controls respond faster.",
              "ON : l'image suit le rythme de votre écran. OFF : les commandes peuvent répondre plus vite.",
              "EIN passt das Bild an den Takt deines Bildschirms an. Mit AUS kann die Steuerung schneller reagieren.",
              "ＯＮは画面の表示の速さに合わせます。ＯＦＦは操作の反応が速くなることがあります。"),
    'ASPECT': ("Choose the shape that matches your screen. Wider shapes show more at the sides. Nothing is stretched.",
               "Choisissez le format de votre écran. Les formats larges montrent plus sur les côtés. L'image n'est jamais étirée.",
               "Wähle das Format, das zu deinem Bildschirm passt. Breite Formate zeigen an den Seiten mehr. Nichts wird verzerrt.",
               "お使いの画面に合う比率を選びます。横長の比率では左右が広く表示されます。"),
    'AA': ("Smooths jagged edges. FXAA is the fastest. MSAA looks cleaner but needs a faster graphics card.",
           "Adoucit les bords en escalier. FXAA est le plus rapide. MSAA est plus net, mais demande une carte graphique plus rapide.",
           "Glättet gezackte Kanten. FXAA ist am schnellsten. MSAA sieht sauberer aus, braucht aber eine schnellere Grafikkarte.",
           "人物や物のふちをなめらかにします。ＦＸＡＡは速く、ＭＳＡＡはよりきれいですが性能の高いグラフィックボードが必要です。"),
    'CAMX': ("How fast the right analog stick turns the camera left and right.",
             "Vitesse de la caméra vers la gauche et la droite avec le stick analogique droit.",
             "Wie schnell der rechte Analog-Stick die Kamera nach links und rechts dreht.",
             "右スティックでカメラが左右に回る速さです。"),
    'CAMY': ("How fast the right analog stick tilts the camera up and down.",
             "Vitesse de la caméra vers le haut et le bas avec le stick analogique droit.",
             "Wie schnell der rechte Analog-Stick die Kamera nach oben und unten neigt.",
             "右スティックでカメラが上下に動く速さです。"),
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


JP_FONT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'game_c', '_data',
                       'data_only_knjfont.c', '_data.c')


def jp_string(text):
    """Shift-JIS, every byte escaped (a second byte may be a backslash); only signs the game's font has"""
    with open(JP_FONT, encoding='ascii') as f:
        font = {int(c, 16) for c in re.findall(r'0x0000([0-9a-f]{4})\b', f.read())}
    lacking = [ch for ch in text if int.from_bytes(ch.encode('shift_jis'), 'big') not in font]
    assert not lacking, 'the Japanese font lacks %s in %r' % (' '.join(lacking), text)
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
