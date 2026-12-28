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

def blob(d, cx, cy, rx, ry, col):
    d.ellipse(box(cx - rx, cy - ry, cx + rx, cy + ry), fill=col)

def ridge(d, pts, col):
    """Silhueta de serra suavizada (cosseno entre os pontos)."""
    line = []
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        for i in range(12):
            t = i / 12; e = (1 - math.cos(math.pi * t)) / 2
            line.append((S(x0 + (x1 - x0) * t), S(y0 + (y1 - y0) * e)))
    line.append((S(pts[-1][0]), S(pts[-1][1])))
    d.polygon(line + [(S(W), S(W)), (0, S(W))], fill=col)

PALETA = {
    "dia": dict(sky=((72, 156, 230), (255, 226, 190)), far=(132, 164, 204), mid=(102, 164, 140),
                near=(108, 182, 96), g=((122, 196, 88), (38, 112, 58)), path=(226, 194, 140),
                leaf=((30, 92, 56), (52, 134, 64), (96, 172, 74), (164, 212, 92)), trunk=(112, 76, 50),
                wall=(252, 240, 218), roof=(196, 90, 62), win=(170, 214, 240)),
    "noite": dict(sky=((8, 12, 40), (66, 62, 112)), far=(44, 52, 96), mid=(30, 58, 80),
                  near=(28, 70, 62), g=((34, 82, 62), (10, 34, 36)), path=(96, 88, 92),
                  leaf=((10, 38, 40), (18, 58, 52), (30, 82, 62), (60, 116, 82)), trunk=(62, 46, 42),
                  wall=(132, 122, 132), roof=(112, 56, 60), win=(255, 214, 120)),
    "chuva": dict(sky=((82, 98, 118), (166, 176, 184)), far=(114, 132, 150), mid=(86, 122, 112),
                  near=(78, 134, 86), g=((86, 144, 78), (32, 80, 52)), path=(164, 146, 118),
                  leaf=((26, 70, 48), (40, 100, 58), (66, 130, 68), (112, 166, 86)), trunk=(84, 62, 46),
                  wall=(206, 196, 184), roof=(136, 70, 58), win=(255, 214, 130)),
}

def pomar_base(variant, ceu=None):
    """Pomar com serras em camadas; variant: dia | noite | chuva. Sem HUD."""
    random.seed(42)
    p = PALETA[variant]
    img = Image.new("RGBA", (S(W), S(W)), (0, 0, 0, 255))
    vgrad(img, *(ceu or p["sky"]), 0, 140)
    d = ImageDraw.Draw(img)
    # sol, lua e nuvens sao do renderer (jq_sky.h), pra andarem com a hora
    if variant == "noite":
        estrelas = random.Random(43)
        for _ in range(110):
            x, y = estrelas.uniform(4, W - 4), estrelas.uniform(4, 110)
            r = estrelas.choice((.45, .6, .6, 1.1))
            blob(d, x, y, r, r, (255, 248, 214))
    random.seed(42)  # mesma geometria nas tres: a mistura nao duplica folha
    ridge(d, [(0, 108), (44, 88), (88, 112), (132, 84), (178, 110), (210, 94), (233, 104)], p["far"])
    ridge(d, [(0, 124), (52, 112), (104, 130), (160, 106), (233, 126)], p["mid"])
    ridge(d, [(0, 142), (60, 132), (120, 144), (188, 130), (233, 140)], p["near"])
    vgrad(img, p["g"][0], p["g"][1], 148, W); d = ImageDraw.Draw(img)
    # caminho sinuoso ate a casa
    left, right = [], []
    for i in range(41):
        t = i / 40
        x = 190 - 74 * t + 16 * math.sin(t * math.pi * 1.6)
        y = 146 + 90 * t; w = 2.5 + 25 * t * t
        left.append((S(x - w), S(y))); right.append((S(x + w), S(y)))
    d.polygon(left + right[::-1], fill=p["path"])
    # casinha com chamine (a fumaca e animada no renderer)
    d.rectangle(box(201, 101, 208, 118), fill=p["roof"])
    d.rectangle(box(199, 99, 210, 103), fill=(96, 56, 44))
    d.rectangle(box(172, 118, 214, 148), fill=p["wall"], outline=(104, 74, 52), width=int(S(1)))
    d.polygon([(S(165), S(121)), (S(193), S(97)), (S(221), S(121))], fill=p["roof"], outline=(96, 48, 36))
    d.rounded_rectangle(box(187, 129, 199, 148), radius=S(5), fill=(132, 84, 52))
    blob(d, 196.5, 140, 1, 1, (250, 210, 110))
    if variant != "dia":
        glow(img, 179, 133, 11, (255, 200, 100), 130); glow(img, 207, 133, 11, (255, 200, 100), 130)
        d = ImageDraw.Draw(img)
    for x in (175, 203):
        d.rectangle(box(x, 128, x + 8, 138), fill=p["win"], outline=(104, 74, 52), width=int(S(.9)))
        d.line([(S(x + 4), S(128)), (S(x + 4), S(138))], fill=(104, 74, 52), width=int(S(.7)))
    # jabuticabeira: copa em 4 tons (luz vinda da direita)
    tr = p["trunk"]
    d.polygon([(S(24), S(184)), (S(36), S(150)), (S(38), S(92)), (S(50), S(92)), (S(52), S(150)), (S(68), S(184))], fill=tr)
    for x1, y1, w in ((10, 66, 6), (30, 36, 5), (70, 42, 5), (86, 68, 4)):
        d.line([(S(44), S(112)), (S(x1), S(y1))], fill=tr, width=int(S(w)))
    lobes = ((42, 52, 38), (16, 70, 27), (72, 64, 27), (52, 30, 28), (22, 40, 26), (60, 82, 20))
    for layer, (dx, dy, k, n) in enumerate(((-2, 5, 1.04, 30), (0, 0, .92, 34), (4, -5, .66, 30), (8, -10, .36, 14))):
        for cx, cy, r in lobes:
            blob(d, cx + dx, cy + dy, r * k * .74, r * k * .62, p["leaf"][layer])
            for _ in range(n):
                a = random.uniform(0, 6.283); q = random.uniform(.55, 1.0) * r * k
                x = cx + dx + math.cos(a) * q; y = cy + dy + math.sin(a) * q * .82
                blob(d, x, y, random.uniform(2.4, 4.4), random.uniform(1.8, 3.2), p["leaf"][layer])
    # jabuticaba nasce grudada no tronco e nos galhos
    frutas = [(random.uniform(37, 51), random.uniform(96, 176)) for _ in range(30)]
    for x1, y1 in ((10, 66), (70, 42), (86, 68)):
        frutas += [(44 + (x1 - 44) * t + random.uniform(-2, 2), 112 + (y1 - 112) * t + random.uniform(-2, 2))
                   for t in (.16, .24, .33, .43)]
    for x, y in frutas:
        r = random.uniform(2.2, 3.3)
        blob(d, x, y, r, r, (44, 24, 68))
        blob(d, x - r * .3, y - r * .35, r * .3, r * .3, (190, 170, 232))
    # tufos, flores nas bordas (centro livre pro Juquinha e atalhos)
    for _ in range(260):
        x, y = random.uniform(0, W), random.uniform(154, W)
        h = 2 + (y - 150) / 22
        d.line([(S(x), S(y)), (S(x + random.uniform(-2, 2)), S(y - h))],
               fill=p["leaf"][2 if random.random() < .5 else 1], width=int(S(.9)))
    cores = [(248, 130, 170), (252, 210, 90), (255, 255, 255), (196, 150, 240)]
    for cx, cy in ((24, 162), (64, 188), (212, 166), (176, 186), (56, 214), (182, 214)):
        col = random.choice(cores)
        if variant == "noite":
            col = tuple(int(c * .55) for c in col)
        for _ in range(5):
            x, y = random.gauss(cx, 9), random.gauss(cy, 5)
            for k in range(5):
                a = k * 1.2566
                blob(d, x + 2.1 * math.cos(a), y + 2.1 * math.sin(a), 1.5, 1.5, col)
            blob(d, x, y, 1.1, 1.1, (250, 176, 56))
    if variant == "chuva":
        for x, y, r in ((62, 202, 19), (170, 210, 23), (104, 180, 11)):
            blob(d, x, y, r, r * .26, (138, 168, 190))
            blob(d, x - r * .2, y - r * .05, r * .5, r * .09, (196, 218, 232))
    return img

def scene_clima():
    img = pomar_base("dia")
    d = ImageDraw.Draw(img)
    d.rounded_rectangle(box(70, 20, 164, 46), radius=S(13), fill=(236, 247, 255),
                        outline=(120, 175, 210), width=int(S(1.2)))
    glow(img, 91, 33, 12, (255, 214, 90), 130); d = ImageDraw.Draw(img)
    d.ellipse(box(84, 26, 98, 40), fill=(255, 204, 76))
    cloud(d, 94, 38, .34)
    d.text((S(110), S(25)), "Clima", font=font(13), fill=(74, 48, 32))
    for x in (126, 188):  # pes da placa
        d.rectangle(box(x, 176, x + 8, 208), fill=(100, 62, 34))
    wood_sign(d, 106, 94, 216, 182, [])
    d = ImageDraw.Draw(img)
    d.rounded_rectangle(box(120, 106, 132, 148), radius=S(6), fill=(255, 248, 238),
                        outline=(150, 90, 60), width=int(S(1.4)))
    d.ellipse(box(118, 138, 134, 154), fill=(232, 76, 60), outline=(150, 90, 60), width=int(S(1.2)))
    return img

def scene_agenda():
    random.seed(7)
    img = v2.office_base(); d = ImageDraw.Draw(img)
    # folha do calendario; mes, dias e "hoje" sao desenhados pelo renderer
    d.rounded_rectangle(box(48, 31, 190, 165), radius=S(9), fill=(70, 44, 28))
    d.rounded_rectangle(box(46, 28, 186, 160), radius=S(9), fill=(255, 250, 240),
                        outline=(120, 84, 54), width=int(S(1.6)))
    d.rounded_rectangle(box(46, 28, 186, 58), radius=S(9), fill=(214, 92, 84))
    d.rectangle(box(46, 48, 186, 58), fill=(214, 92, 84))
    for x in (68, 164):
        d.rounded_rectangle(box(x - 3, 20, x + 3, 36), radius=S(3), fill=(90, 90, 100))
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

def mascara_ceu():
    """1 bit por pixel: onde o ceu aparece (o astro passa atras da serra)."""
    a, b = (v2.finalize(pomar_base("dia", ceu=(c, c)), W).convert("RGB")
            for c in ((255, 0, 255), (0, 255, 255)))
    pa, pb = a.load(), b.load()
    bits = bytearray((W * W + 7) // 8)
    for y in range(W):
        for x in range(W):
            if sum(abs(i - j) for i, j in zip(pa[x, y], pb[x, y])) > 200:
                k = y * W + x
                bits[k >> 3] |= 1 << (k & 7)
    return bits

def main():
    here = os.path.dirname(os.path.abspath(__file__))
    scenes = {"home_dia": pomar_base("dia"), "home_noite": pomar_base("noite"),
              "home_chuva": pomar_base("chuva"), "clima": scene_clima(),
              "agenda": scene_agenda(), "luzes": scene_luzes()}
    dogs = {e: v2.draw_dog(e) for e in ("neutro",)}
    place = {"home_dia": ("neutro", 59, 80, .82), "home_noite": ("neutro", 59, 80, .82),
             "home_chuva": ("neutro", 59, 80, .82), "clima": ("neutro", 8, 96, .8),
             "agenda": ("neutro", 82, 160, .5), "luzes": ("neutro", 92, 96, .8)}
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
        bits = mascara_ceu()
        f.write("static const uint8_t jq_sky_mask[%d] = {\n" % len(bits))
        for i in range(0, len(bits), 24):
            f.write("    " + "".join("%d," % v for v in bits[i:i + 24]) + "\n")
        f.write("};\n")
    print("ok: previews v3 + juquinha_art_v3.h")

if __name__ == "__main__":
    main()
