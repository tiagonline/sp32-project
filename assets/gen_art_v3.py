#!/usr/bin/env python3
"""Arte v3 do Juquinha (25/12/2026, grillme rodada 2 do Ti):
- Home dinamica dia/noite/chuva, SEM placas estaticas (relogio e overlay
  real no renderer; atalhos vaga-lume desenhados/clicaveis no renderer).
- Clima estilo mockup aprovado (plaquinha 28C no pomar, jabuticabeira,
  cerca, flores), Agenda (calendario na parede), Luzes (sala a noite).
Reusa primitivas/cachorro de gen_art_v2.py. Saida: juquinha_art_v3.h
(cenas 233x233 indexadas) + previews PNG. Chuva/vaga-lumes animados e
AOD sao do renderer (codigo), nao da arte.
"""
import math, os, random, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw, ImageFilter
import gen_art_v2 as v2
from gen_art_v2 import S, box, W, vgrad, glow, cloud, heart, wood_sign, bubble, font

def pomar_base(variant):
    """Pomar detalhado; variant: dia | noite | chuva. Sem HUD/placas."""
    random.seed({"dia": 42, "noite": 43, "chuva": 44}[variant])
    img = Image.new("RGBA", (S(W), S(W)), (0, 0, 0, 255))
    if variant == "dia":
        vgrad(img, (70, 150, 225), (190, 225, 245), 0, 150)
    elif variant == "noite":
        vgrad(img, (10, 18, 52), (38, 52, 96), 0, 150)
    else:
        vgrad(img, (96, 112, 130), (150, 162, 172), 0, 150)
    d = ImageDraw.Draw(img)
    if variant == "dia":
        glow(img, 52, 44, 34, (255, 220, 120), 130); d = ImageDraw.Draw(img)
        d.ellipse(box(38, 30, 66, 58), fill=(255, 226, 110), outline=(240, 180, 60), width=int(S(1.6)))
        for a in range(0, 360, 30):
            x1, y1 = 52 + 19 * math.cos(math.radians(a)), 44 + 19 * math.sin(math.radians(a))
            x2, y2 = 52 + 26 * math.cos(math.radians(a)), 44 + 26 * math.sin(math.radians(a))
            d.line([(S(x1), S(y1)), (S(x2), S(y2))], fill=(255, 205, 80), width=int(S(2.4)))
        cloud(d, 130, 36, .85); cloud(d, 186, 58, .6); cloud(d, 92, 70, .5)
    elif variant == "noite":
        for _ in range(90):
            x, y = random.uniform(4, W - 4), random.uniform(4, 118)
            r = random.uniform(.7, 1.7)
            d.ellipse(box(x - r, y - r, x + r, y + r), fill=(255, 248, 210))
        glow(img, 190, 40, 26, (240, 240, 200), 90); d = ImageDraw.Draw(img)
        d.ellipse(box(176, 26, 204, 54), fill=(252, 244, 200))
        d.ellipse(box(188, 22, 214, 48), fill=(16, 26, 62))
        cloud(d, 90, 52, .7, col=(52, 64, 104), shade=(38, 48, 84))
    else:
        for cx, cy, s in ((60, 34, 1.1), (140, 26, 1.25), (205, 44, .95), (105, 58, .8)):
            cloud(d, cx, cy, s, col=(128, 140, 154), shade=(104, 116, 130))
    # morros
    hill = {"dia": (96, 168, 96), "noite": (30, 62, 58), "chuva": (74, 116, 84)}[variant]
    hill2 = {"dia": (82, 150, 88), "noite": (24, 52, 52), "chuva": (64, 104, 76)}[variant]
    d.ellipse(box(-50, 104, 120, 172), fill=hill)
    d.ellipse(box(110, 100, 290, 172), fill=hill2)
    # casinha direita (janela acesa a noite/chuva)
    wall = {"dia": (250, 238, 214), "noite": (150, 138, 128), "chuva": (214, 200, 182)}[variant]
    d.rectangle(box(166, 96, 226, 160), fill=wall, outline=(110, 78, 50), width=int(S(1.4)))
    d.polygon([(S(158), S(98)), (S(196), S(64)), (S(234), S(98))],
              fill=(176, 84, 58) if variant == "dia" else (120, 58, 44), outline=(100, 48, 34))
    d.rectangle(box(188, 122, 206, 160), fill=(128, 80, 46), outline=(84, 50, 28), width=int(S(1.4)))
    win = (255, 214, 130) if variant != "dia" else (190, 225, 245)
    if variant == "noite":
        glow(img, 180, 113, 16, (255, 205, 110), 110); glow(img, 217, 113, 16, (255, 205, 110), 110)
        d = ImageDraw.Draw(img)
    for x in (172, 211):
        d.rectangle(box(x, 106, x + 12, 120), fill=win, outline=(110, 78, 50), width=int(S(1.3)))
        d.line([(S(x + 6), S(106)), (S(x + 6), S(120))], fill=(110, 78, 50), width=int(S(1)))
        d.line([(S(x), S(113)), (S(x + 12), S(113))], fill=(110, 78, 50), width=int(S(1)))
    # cerca esquerda/centro
    fence = (146, 102, 62) if variant == "dia" else (104, 74, 46)
    for x in range(2, 92, 13):
        d.polygon([(S(x), S(150)), (S(x + 3.5), S(140)), (S(x + 7), S(150)),
                   (S(x + 7), S(168)), (S(x), S(168))], fill=fence, outline=(90, 62, 36))
    d.rectangle(box(0, 152, 96, 156), fill=fence)
    d.rectangle(box(0, 161, 96, 165), fill=fence)
    # grama
    g1, g2 = {"dia": ((104, 190, 90), (48, 130, 56)), "noite": ((34, 84, 54), (18, 56, 38)),
              "chuva": ((76, 142, 76), (40, 102, 52))}[variant]
    vgrad(img, g1, g2, 152, W); d = ImageDraw.Draw(img)
    d.ellipse(box(-30, 140, 150, 192), fill=g1)
    d.ellipse(box(90, 144, 270, 198), fill=g2)
    if variant == "chuva":  # pocinhas
        for x, y, r in ((52, 204, 20), (168, 220, 26), (116, 186, 13)):
            d.ellipse(box(x - r, y - r * .28, x + r, y + r * .28), fill=(150, 178, 196))
            d.ellipse(box(x - r * .6, y - r * .16, x + r * .3, y + r * .1), fill=(190, 214, 228))
    # jabuticabeira esquerda grande (estilo mockup Clima)
    d.polygon([(S(30), S(172)), (S(40), S(100)), (S(52), S(100)), (S(60), S(172))], fill=(104, 70, 44))
    for x1, y1 in ((8, 58), (26, 38), (62, 34), (86, 56)):
        d.line([(S(46), S(108)), (S(x1), S(y1))], fill=(104, 70, 44), width=int(S(5.5)))
    greens = [(52, 128, 62), (66, 150, 70), (42, 110, 56), (84, 168, 80), (58, 140, 88)]
    if variant == "noite":
        greens = [(24, 74, 44), (30, 88, 50), (18, 62, 40), (38, 100, 56)]
    elif variant == "chuva":
        greens = [(44, 110, 58), (54, 128, 64), (36, 96, 52), (66, 142, 72)]
    for _ in range(120):
        cx, cy = random.gauss(46, 32), random.gauss(56, 27)
        r = random.uniform(9, 20)
        d.ellipse(box(cx - r, cy - r * .8, cx + r, cy + r * .8), fill=random.choice(greens))
    for _ in range(52):
        if random.random() < .45:
            x, y = random.uniform(34, 58), random.uniform(100, 168)
        else:
            x, y = random.gauss(46, 29), random.gauss(60, 25)
        r = random.uniform(2.6, 4.2)
        d.ellipse(box(x - r, y - r, x + r, y + r), fill=(52, 34, 84))
        d.ellipse(box(x - r * .45, y - r * .55, x, y - r * .1), fill=(165, 145, 215))
    # flores + grama detalhe + vaso
    for _ in range(220):
        x, y = random.uniform(0, W), random.uniform(160, W)
        d.line([(S(x), S(y)), (S(x + random.uniform(-1.5, 1.5)), S(y - random.uniform(3, 7)))],
               fill=random.choice([g1, (150, 216, 110) if variant == "dia" else g1]), width=int(S(.9)))
    for _ in range(44):
        x, y = random.uniform(2, W - 2), random.uniform(168, W - 4)
        col = random.choice([(248, 130, 170), (252, 210, 90), (255, 255, 255), (196, 150, 240)])
        if variant == "noite":
            col = tuple(int(c * .55) for c in col)
        for dx, dy in ((-2, 0), (2, 0), (0, -2), (0, 2)):
            d.ellipse(box(x + dx - 1.6, y + dy - 1.6, x + dx + 1.6, y + dy + 1.6), fill=col)
        d.ellipse(box(x - 1.2, y - 1.2, x + 1.2, y + 1.2), fill=(250, 180, 60))
    d.polygon([(S(8), S(196)), (S(34), S(196)), (S(30), S(220)), (S(12), S(220))],
              fill=(196, 110, 72), outline=(140, 74, 46))
    for _ in range(22):
        x, y = random.gauss(21, 8), random.gauss(188, 6)
        r = random.uniform(3.5, 7)
        d.ellipse(box(x - r, y - r * .7, x + r, y + r * .7), fill=random.choice(greens))
    heart(d, 21, 184, 4.5)
    return img

def scene_clima():
    img = pomar_base("dia")
    d = ImageDraw.Draw(img)
    # faixa superior estilo mockup (titulo e do overlay real? aqui placeholder)
    d.rounded_rectangle(box(38, 10, 196, 36), radius=S(8), fill=(205, 235, 250),
                        outline=(120, 175, 210), width=int(S(1.2)))
    f = font(13); d.text((S(66), S(15)), "Clima", font=f, fill=(74, 48, 32))
    d.ellipse(box(48, 16, 62, 30), fill=(255, 214, 90))
    cloud(d, 56, 30, .34)
    f2 = font(8.5)
    d.text((S(150), S(13)), "Hoje", font=f2, fill=(120, 70, 50))
    d.text((S(150), S(23)), "Quintal", font=f2, fill=(120, 70, 50))
    # plaquinha grande de dados (mockup): SEM valores na arte — temp/condicao/
    # umidade/vento reais sao overlay do renderer (weather Open-Meteo).
    wood_sign(d, 112, 108, 224, 196, [])
    d = ImageDraw.Draw(img)
    d.rounded_rectangle(box(126, 120, 138, 162), radius=S(6), fill=(255, 248, 238),
                        outline=(150, 90, 60), width=int(S(1.4)))
    d.ellipse(box(124, 152, 140, 168), fill=(232, 76, 60), outline=(150, 90, 60), width=int(S(1.2)))
    for x in (128, 206):  # pes da placa
        d.rectangle(box(x, 196, x + 8, 216), fill=(100, 62, 34))
    return img

def scene_agenda():
    random.seed(7)
    img = v2.office_base(); d = ImageDraw.Draw(img)
    # calendario grande na parede
    d.rounded_rectangle(box(52, 26, 196, 176), radius=S(6), fill=(255, 250, 240),
                        outline=(120, 84, 54), width=int(S(2)))
    d.rounded_rectangle(box(52, 26, 196, 54), radius=S(6), fill=(214, 92, 84))
    f = font(14); d.text((S(86), S(32)), "Dezembro", font=f, fill=(255, 248, 238))
    for x in (72, 176):
        d.ellipse(box(x - 4, 20, x + 4, 34), fill=(90, 90, 100))
    f2 = font(9, bold=False)
    days = ["D", "S", "T", "Q", "Q", "S", "S"]
    for i, t in enumerate(days):
        d.text((S(64 + i * 18), S(58)), t, font=f2, fill=(150, 110, 80))
    n = 1
    for row in range(5):
        for col in range(7):
            if n > 31: break
            x, y = 60 + col * 18, 74 + row * 19
            if n == 25:
                heart(d, x + 7, y + 7, 8)
                d.text((S(x + 2), S(y + 1)), str(n), font=f2, fill=(255, 255, 255))
            else:
                d.text((S(x + 2), S(y + 1)), str(n), font=f2, fill=(90, 64, 44))
            n += 1
    bubble(d, 96, 182, 224, 222, ["Hoje: Natal!", "sem compromisso, sô"], tail_x=130, sz=9.5)
    return img

def scene_luzes():
    random.seed(9)
    img = Image.new("RGBA", (S(W), S(W)), (0, 0, 0, 255))
    vgrad(img, (44, 52, 92), (30, 36, 70), 0, 176)
    d = ImageDraw.Draw(img)
    # janela com lua
    d.rectangle(box(24, 26, 92, 116), fill=(16, 24, 58), outline=(90, 70, 52), width=int(S(3)))
    d.ellipse(box(58, 38, 80, 60), fill=(252, 244, 200))
    d.ellipse(box(68, 34, 88, 56), fill=(16, 24, 58))
    for _ in range(26):
        x, y = random.uniform(28, 88), random.uniform(30, 110)
        d.ellipse(box(x - 1, y - 1, x + 1, y + 1), fill=(255, 248, 210))
    d.line([(S(58), S(26)), (S(58), S(116))], fill=(90, 70, 52), width=int(S(2.4)))
    d.line([(S(24), S(71)), (S(92), S(71))], fill=(90, 70, 52), width=int(S(2.4)))
    # varal de luzinhas
    for i in range(14):
        x = 12 + i * 16; y = 20 + 14 * math.sin(i * .9)
        glow(img, x, y + 6, 9, (255, 210, 120), 100)
    d = ImageDraw.Draw(img)
    pts = [(S(12 + i * 16), S(20 + 14 * math.sin(i * .9))) for i in range(14)]
    d.line(pts, fill=(60, 48, 40), width=int(S(1.2)))
    for i in range(14):
        x = 12 + i * 16; y = 20 + 14 * math.sin(i * .9)
        d.ellipse(box(x - 3.4, y + 2, x + 3.4, y + 9), fill=(255, 222, 140),
                  outline=(200, 150, 70), width=int(S(.8)))
    # sofa + abajur aceso
    glow(img, 196, 112, 42, (255, 205, 120), 120); d = ImageDraw.Draw(img)
    d.line([(S(196), S(168)), (S(196), S(122))], fill=(70, 52, 40), width=int(S(3.4)))
    d.polygon([(S(178), S(122)), (S(214), S(122)), (S(206), S(96)), (S(186), S(96))],
              fill=(250, 210, 130), outline=(170, 120, 60))
    d.rounded_rectangle(box(14, 140, 128, 196), radius=S(12), fill=(104, 120, 168),
                        outline=(64, 76, 116), width=int(S(1.6)))
    d.rounded_rectangle(box(22, 128, 70, 168), radius=S(10), fill=(124, 142, 190))
    d.rounded_rectangle(box(74, 128, 120, 168), radius=S(10), fill=(124, 142, 190))
    d.rounded_rectangle(box(34, 146, 62, 172), radius=S(7), fill=(244, 150, 120))
    # piso + tapete + mesinha com caneca
    vgrad(img, (110, 76, 48), (80, 52, 32), 196, W); d = ImageDraw.Draw(img)
    d.ellipse(box(60, 202, 200, 240), fill=(150, 84, 96))
    d.ellipse(box(84, 208, 178, 236), fill=(178, 108, 118))
    d.rectangle(box(150, 168, 206, 176), fill=(128, 84, 50))
    for x in (156, 194):
        d.rectangle(box(x, 176, x + 6, 202), fill=(100, 64, 38))
    d.rounded_rectangle(box(166, 150, 188, 170), radius=S(4), fill=(252, 246, 238),
                        outline=(150, 120, 100), width=int(S(1.2)))
    heart(d, 177, 160, 5)
    return img

def main():
    here = os.path.dirname(os.path.abspath(__file__))
    scenes = {"home_dia": pomar_base("dia"), "home_noite": pomar_base("noite"),
              "home_chuva": pomar_base("chuva"), "clima": scene_clima(),
              "agenda": scene_agenda(), "luzes": scene_luzes()}
    dogs = {e: v2.draw_dog(e) for e in ("feliz", "sono", "neutro")}
    place = {"home_dia": ("feliz", 59, 80, .82), "home_noite": ("sono", 59, 80, .82),
             "home_chuva": ("neutro", 59, 80, .82), "clima": ("feliz", 8, 96, .8),
             "agenda": ("neutro", 8, 92, .8), "luzes": ("feliz", 92, 96, .8)}
    mask = Image.new("L", (466, 466), 0)
    ImageDraw.Draw(mask).ellipse([0, 0, 465, 465], fill=255)
    for name, bg in scenes.items():
        e, x, y, sc = place[name]
        comp = bg.copy()
        dog = dogs[e].resize((int(S(v2.DOG) * sc), int(S(v2.DOG) * sc)), Image.LANCZOS)
        comp.alpha_composite(dog, (S(x), S(y)))
        prev = v2.finalize(comp, 466)
        out = Image.new("RGB", (466, 466), (0, 0, 0))
        out.paste(prev.convert("RGB"), (0, 0), mask)
        out.save(os.path.join(here, f"v3_preview_{name}.png"))
    with open(os.path.join(here, "juquinha_art_v3.h"), "w") as f:
        f.write("/* Arte v3 gerada por assets/gen_art_v3.py — nao editar a mao.\n"
                " * Cenas 233x233 indexadas (x2 = 466). Home dia/noite/chuva sem\n"
                " * placas; relogio/atalhos/chuva animada sao overlay do renderer. */\n"
                "#pragma once\n#include <stdint.h>\n")
        for name, bg in scenes.items():
            q = v2.quantize(v2.finalize(bg, W))
            v2.emit_indexed(f, f"jq_bg_{name}", q)
    print("ok: previews v3 + juquinha_art_v3.h")

if __name__ == "__main__":
    main()
