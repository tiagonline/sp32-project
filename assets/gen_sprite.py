#!/usr/bin/env python3
"""Gera sprite pixel art 64x64 do Juquinha caramelo + cenario Home pomar.
Saidas: PNGs por frame, sheet, e juquinha_frames.h (RGB565) p/ firmware."""
from PIL import Image, ImageDraw
import os
OUT=os.path.dirname(os.path.abspath(__file__))
W=H=64
# paleta
SKY=(135,206,250); SKY2=(176,226,255); SUN=(255,214,64); CLOUD=(255,255,255)
GRASS=(86,176,72); GRASSD=(58,140,52); LEAF=(44,128,56); LEAFD=(30,96,42)
TRUNK=(110,72,40); JABU=(58,32,86); JABUH=(110,70,150)
HOUSE=(250,238,210); ROOF=(190,74,52); DOOR=(120,76,44); WIN=(255,224,130)
WOOD=(150,104,58); WOODD=(110,72,38)
FUR=(216,150,74); FURD=(178,112,48); FURL=(240,190,120); CREAM=(252,238,214)
OUTL=(74,44,24); NOSE=(40,26,20); TONGUE=(240,120,140); COLLAR=(200,48,48)
TEAR=(90,170,255); HEART=(255,79,139); NIGHT=(24,28,64); LAMP=(255,196,80)
DESK=(140,96,56); WALL=(246,222,188); WAVE=(64,200,255)

def bg_orchard(d, night=False):
    for y in range(H):
        c = NIGHT if night else (SKY if y<34 else SKY2)
        d.line([(0,y),(W,y)], fill=c)
    if night:
        d.ellipse([50,4,59,13], fill=(245,240,210)); d.ellipse([47,3,55,11], fill=NIGHT)
        for x,y in [(8,6),(20,10),(36,5),(14,16),(44,14)]: d.point((x,y),fill=(255,255,200))
    else:
        d.ellipse([52,3,61,12], fill=SUN)
        for cx,cy in [(10,8),(34,6)]:
            d.ellipse([cx-6,cy-2,cx+6,cy+2], fill=CLOUD); d.ellipse([cx-3,cy-4,cx+3,cy+1], fill=CLOUD)
    # casinha esquerda
    d.rectangle([4,26,20,42], fill=HOUSE, outline=OUTL)
    d.polygon([(2,27),(12,18),(22,27)], fill=ROOF, outline=OUTL)
    d.rectangle([10,33,15,42], fill=DOOR); d.rectangle([5,29,8,32], fill=WIN, outline=OUTL)
    d.rectangle([16,29,19,32], fill=WIN, outline=OUTL)
    # jabuticabeira direita
    d.rectangle([50,30,54,46], fill=TRUNK)
    d.polygon([(52,32),(44,24),(46,22),(52,28)], fill=TRUNK)
    for cx,cy,r in [(52,18,12),(42,22,8),(60,24,8),(52,10,8)]:
        d.ellipse([cx-r,cy-r,cx+r,cy+r], fill=LEAF)
    for cx,cy,r in [(48,14,6),(58,20,5),(44,24,4)]:
        d.ellipse([cx-r,cy-r,cx+r,cy+r], fill=LEAFD)
    for x,y in [(44,18),(50,12),(56,16),(60,24),(47,24),(53,22),(58,10),(42,26)]:
        d.ellipse([x-1,y-1,x+1,y+1], fill=JABU); d.point((x,y-1),fill=JABUH)
    # grama
    d.rectangle([0,43,W,H], fill=GRASSD if night else GRASS)
    for x in range(0,W,3):
        d.line([(x,63),(x+1,58-((x*7)%4))], fill=GRASSD)
    for x,y in [(6,52),(24,57),(58,54),(14,60)]:
        d.point((x,y),fill=(255,255,255)); d.point((x,y-1),fill=(255,180,200))
    # plaquinha relogio
    d.rectangle([50,52,52,60], fill=WOODD)
    d.rectangle([43,45,59,53], fill=WOOD, outline=OUTL)
    # "9:41" pixel
    font={'9':["111","101","111","001","111"],':':["0","1","0","1","0"],
          '4':["101","101","111","001","001"],'1':["010","110","010","010","111"]}
    x=45
    for ch in "9:41":
        for ry,row in enumerate(font[ch]):
            for rx,v in enumerate(row):
                if v=='1': d.point((x+rx,47+ry),fill=CREAM)
        x+=len(font[ch][0])+1

def bg_office(d):
    d.rectangle([0,0,W,H], fill=WALL)
    d.rectangle([0,46,W,H], fill=DESK)
    d.rectangle([4,6,22,26], fill=SKY2, outline=OUTL)  # janela
    d.line([(13,6),(13,26)],fill=OUTL); d.line([(4,16),(22,16)],fill=OUTL)
    d.ellipse([8,9,13,14],fill=SUN)
    # luminaria
    d.line([(54,46),(50,30)],fill=OUTL,width=2); d.polygon([(44,30),(56,30),(52,22),(48,22)],fill=LAMP,outline=OUTL)
    d.ellipse([46,28,54,34],fill=(255,230,160))
    # prateleira livros
    d.rectangle([26,10,44,12],fill=WOODD)
    for i,c in enumerate([(200,70,70),(70,120,200),(80,180,90),(230,180,60)]):
        d.rectangle([28+i*4,4,31+i*4,10],fill=c)

def dog(d, emo, mouth=0, bob=0):
    cx,cy=32,40+bob
    # rabo
    wag = 3 if emo in('feliz','falando') else 0
    d.line([(cx-13,cy+12),(cx-19,cy+6-wag)],fill=FURD,width=3)
    d.ellipse([cx-21,cy+3-wag,cx-17,cy+7-wag],fill=FURL)
    # corpo
    d.ellipse([cx-13,cy+4,cx+13,cy+20],fill=FUR,outline=OUTL)
    d.ellipse([cx-7,cy+9,cx+7,cy+19],fill=CREAM)
    # patas
    d.ellipse([cx-12,cy+17,cx-5,cy+21],fill=FURL,outline=OUTL)
    d.ellipse([cx+5,cy+17,cx+12,cy+21],fill=FURL,outline=OUTL)
    # orelhas
    if emo=='ouvindo':
        d.polygon([(cx-12,cy-8),(cx-15,cy-20),(cx-5,cy-13)],fill=FURD,outline=OUTL)
        d.polygon([(cx+12,cy-8),(cx+15,cy-20),(cx+5,cy-13)],fill=FURD,outline=OUTL)
    elif emo=='puto':
        d.polygon([(cx-11,cy-10),(cx-18,cy-4),(cx-8,cy-4)],fill=FURD,outline=OUTL)
        d.polygon([(cx+11,cy-10),(cx+18,cy-4),(cx+8,cy-4)],fill=FURD,outline=OUTL)
    else:
        d.ellipse([cx-16,cy-11,cx-8,cy+4],fill=FURD,outline=OUTL)
        d.ellipse([cx+8,cy-11,cx+16,cy+4],fill=FURD,outline=OUTL)
    # cabeca
    d.ellipse([cx-13,cy-14,cx+13,cy+8],fill=FUR,outline=OUTL)
    d.ellipse([cx-8,cy-2,cx+8,cy+8],fill=CREAM)  # focinho
    d.ellipse([cx-3,cy-1,cx+3,cy+3],fill=NOSE)   # nariz
    d.point((cx-1,cy),fill=(255,255,255))
    # coleira
    d.arc([cx-10,cy+2,cx+10,cy+12],20,160,fill=COLLAR,width=2)
    d.ellipse([cx-2,cy+8,cx+2,cy+12],fill=SUN,outline=OUTL)
    # olhos / sobrancelha
    ey=cy-7
    if emo in('feliz',):
        d.arc([cx-9,ey-2,cx-3,ey+3],180,360,fill=OUTL,width=2)
        d.arc([cx+3,ey-2,cx+9,ey+3],180,360,fill=OUTL,width=2)
    elif emo=='sono':
        d.line([(cx-9,ey),(cx-3,ey)],fill=OUTL,width=2); d.line([(cx+3,ey),(cx+9,ey)],fill=OUTL,width=2)
        for i in range(3):
            zx,zy=cx+13+i*5,cy-14-i*5
            d.line([(zx,zy),(zx+3,zy),(zx,zy+3),(zx+3,zy+3)],fill=(150,170,255),width=1)
    elif emo=='sarcastico':
        d.line([(cx-9,ey),(cx-3,ey)],fill=OUTL,width=2)
        d.ellipse([cx+4,ey-2,cx+8,ey+2],fill=NOSE); d.point((cx+5,ey-1),fill=(255,255,255))
        d.line([(cx-10,ey-5),(cx-2,ey-4)],fill=OUTL,width=2)
    elif emo=='puto':
        d.line([(cx-10,ey-5),(cx-2,ey-2)],fill=OUTL,width=2)
        d.line([(cx+10,ey-5),(cx+2,ey-2)],fill=OUTL,width=2)
        d.ellipse([cx-8,ey-1,cx-4,ey+3],fill=NOSE); d.ellipse([cx+4,ey-1,cx+8,ey+3],fill=NOSE)
    elif emo=='choro':
        d.arc([cx-9,ey-1,cx-3,ey+4],0,180,fill=OUTL,width=2)
        d.arc([cx+3,ey-1,cx+9,ey+4],0,180,fill=OUTL,width=2)
        for sx in (cx-7,cx+6):
            d.line([(sx,ey+4),(sx,ey+10)],fill=TEAR,width=2)
            d.ellipse([sx-1,ey+10,sx+1,ey+13],fill=TEAR)
    else:
        r=3 if emo=='ouvindo' else 2
        d.ellipse([cx-8,ey-r,cx-8+2*r,ey+r],fill=NOSE)
        d.ellipse([cx+8-2*r,ey-r,cx+8,ey+r],fill=NOSE)
        d.point((cx-7,ey-1),fill=(255,255,255)); d.point((cx+5,ey-1),fill=(255,255,255))
    # boca
    my=cy+5
    if emo=='falando':
        if mouth==0: d.line([(cx-3,my),(cx+3,my)],fill=OUTL,width=1)
        elif mouth==1: d.ellipse([cx-3,my-1,cx+3,my+2],fill=(120,50,50))
        elif mouth==2:
            d.ellipse([cx-4,my-2,cx+4,my+4],fill=(120,50,50))
            d.ellipse([cx-2,my+1,cx+2,my+4],fill=TONGUE)
        else: d.ellipse([cx-2,my-2,cx+2,my+3],fill=(120,50,50),outline=OUTL)
    elif emo=='feliz':
        d.arc([cx-5,my-3,cx+5,my+3],0,180,fill=OUTL,width=2)
        d.ellipse([cx-2,my+1,cx+2,my+5],fill=TONGUE)
    elif emo=='puto':
        d.line([(cx-4,my+2),(cx+4,my)],fill=OUTL,width=2)
    elif emo=='sarcastico':
        d.line([(cx-1,my+1),(cx+5,my-1)],fill=OUTL,width=2)
    elif emo=='choro':
        d.arc([cx-4,my,cx+4,my+6],180,360,fill=OUTL,width=2)
    elif emo=='sono':
        d.ellipse([cx-2,my-1,cx+2,my+3],fill=(120,50,50))
    else:
        d.arc([cx-4,my-2,cx+4,my+3],0,180,fill=OUTL,width=1)
    if emo=='feliz':
        for hx,hy in [(12,16),(52,12)]:
            d.polygon([(hx,hy+3),(hx-3,hy-1),(hx-1,hy-3),(hx,hy-1),(hx+1,hy-3),(hx+3,hy-1)],fill=HEART)

FRAMES=[]
def frame(name, bg, emo, mouth=0, bob=0, extra=None):
    im=Image.new('RGB',(W,H),(0,0,0)); d=ImageDraw.Draw(im)
    bg(d); dog(d,emo,mouth,bob)
    if extra: extra(d)
    im.save(os.path.join(OUT,f'frame_{name}.png')); FRAMES.append((name,im))

def wave(d):
    for i,r in enumerate((6,10,14)):
        d.arc([32-r,18-r,32+r,18+r],200,340,fill=WAVE,width=2)
    d.rectangle([14,6,50,13],fill=(255,255,255),outline=OUTL)
    for x in range(18,48,5): d.point((x,9),fill=OUTL); d.point((x+1,9),fill=OUTL)

frame('neutro', lambda d:bg_orchard(d), 'neutro')
frame('feliz', lambda d:bg_orchard(d), 'feliz', bob=-1)
frame('ouvindo', bg_office, 'ouvindo', extra=wave)
for m,n in enumerate(['fechada','entreaberta','aberta','redonda']):
    frame(f'falando_{n}', bg_office, 'falando', mouth=m)
frame('sono', lambda d:bg_orchard(d,night=True), 'sono')
frame('puto', lambda d:bg_orchard(d), 'puto')
frame('sarcastico', lambda d:bg_orchard(d), 'sarcastico')
frame('choro', lambda d:bg_orchard(d), 'choro')

# sheet 4x
sheet=Image.new('RGB',(W*4*3, H*3*3),(255,255,255))
for i,(n,im) in enumerate(FRAMES):
    sheet.paste(im.resize((W*3,H*3),Image.NEAREST),((i%4)*W*3,(i//4)*H*3))
sheet.save(os.path.join(OUT,'juquinha_sheet.png'))

def rgb565(p): return ((p[0]>>3)<<11)|((p[1]>>2)<<5)|(p[2]>>3)
with open(os.path.join(OUT,'juquinha_frames.h'),'w') as f:
    f.write('/* Gerado por assets/gen_sprite.py — frames 64x64 RGB565 do Juquinha. */\n#pragma once\n#include <stdint.h>\n')
    f.write('enum { JQ_F_NEUTRO=0, JQ_F_FELIZ, JQ_F_OUVINDO, JQ_F_FALA0, JQ_F_FALA1, JQ_F_FALA2, JQ_F_FALA3, JQ_F_SONO, JQ_F_PUTO, JQ_F_SARCASTICO, JQ_F_CHORO, JQ_F_COUNT };\n')
    f.write('static const uint16_t jq_frames[JQ_F_COUNT][64*64] = {\n')
    for n,im in FRAMES:
        px=list(im.getdata())
        f.write('/* %s */ {'%n + ','.join('0x%04x'%rgb565(p) for p in px) + '},\n')
    f.write('};\n')
print('frames:', [n for n,_ in FRAMES])
