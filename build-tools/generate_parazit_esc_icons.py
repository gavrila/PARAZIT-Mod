#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Original, small raster pictograms for the PARAZIT dossier. No external icon art."""
from pathlib import Path
import math
import random
from PIL import Image, ImageDraw

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT/"pak/gfx/parazit/menu"
OUT.mkdir(parents=True,exist_ok=True)
CREAM=(245,223,174,255)
N=96
def icon(name,draw):
    im=Image.new("RGBA",(N,N))
    d=ImageDraw.Draw(im)
    draw(d)
    im.resize((32,32),Image.Resampling.LANCZOS).save(OUT/(name+".tga"))
def line(d,pts,w=7): d.line(pts,fill=CREAM,width=w,joint="curve")
def box(d,b,w=6): d.rounded_rectangle(b,radius=4,outline=CREAM,width=w)
def oval(d,b,w=6): d.ellipse(b,outline=CREAM,width=w)
def helmet(d):
    d.pieslice((13,14,83,83),181,359,fill=CREAM)
    d.rounded_rectangle((8,47,88,59),radius=4,fill=CREAM)
    line(d,[(69,61),(77,74),(57,82)],5)
def map_icon(d):
    line(d,[(9,23),(34,14),(60,24),(85,15),(85,71),(61,81),(35,71),(9,81),(9,23)],5)
    line(d,[(34,14),(35,71)],4); line(d,[(60,24),(61,81)],4)
    d.ellipse((48,20,78,50),fill=CREAM)
    d.polygon([(49,39),(77,39),(63,62)],fill=CREAM)
    d.ellipse((57,28,69,40),fill=(45,45,28,255))
def vote(d):
    box(d,(14,43,82,80)); line(d,[(25,43),(30,28),(67,28),(72,43)])
    box(d,(31,12,65,41),4); line(d,[(37,26),(45,33),(59,18)],5)
def gear(d):
    pts=[]
    for i in range(32):
        a=i*math.pi/16
        r=40 if i%4 in (0,1) else 31
        pts.append((48+math.cos(a)*r,48+math.sin(a)*r))
    d.polygon(pts,fill=CREAM);d.ellipse((32,32,64,64),fill=(0,0,0,0))
def profile(d):
    box(d,(10,20,86,76));d.ellipse((20,29,39,48),fill=CREAM)
    d.pieslice((14,49,46,74),180,360,fill=CREAM)
    for y in (35,46,57): line(d,[(52,y),(77,y)],4)
def screen(d):
    box(d,(12,17,84,66),7);line(d,[(48,66),(48,80),(29,80),(68,80)],6)
def exit_icon(d):
    line(d,[(53,18),(20,18),(20,78),(53,78)],7)
    line(d,[(40,48),(83,48),(66,31)],8);line(d,[(83,48),(66,65)],8)
def speaker(d):
    d.polygon([(9,37),(25,37),(47,19),(47,77),(25,59),(9,59)],fill=CREAM)
    for b in [(36,25,73,71),(26,12,88,84)]: d.arc(b,-65,65,fill=CREAM,width=6)
def keyboard(d):
    box(d,(9,25,87,72),6)
    for y in (35,46):
        for x in range(18,77,12): d.rounded_rectangle((x,y,x+7,y+6),radius=1,fill=CREAM)
    line(d,[(24,60),(70,60)],6)
def crosshair(d):
    oval(d,(16,16,80,80),6)
    for a,b in [((48,4),(48,32)),((48,64),(48,92)),((4,48),(32,48)),((64,48),(92,48))]: line(d,[a,b],5)
    d.ellipse((44,44,52,52),fill=CREAM)
def network(d):
    d.ellipse((42,18,54,30),fill=CREAM)
    line(d,[(48,32),(25,86),(48,64),(71,86),(48,32)],5)
    for b in [(25,1,71,47),(8,-15,88,64)]:
        d.arc(b,145,215,fill=CREAM,width=5);d.arc(b,-35,35,fill=CREAM,width=5)
for name,draw in [("helmet",helmet),("map",map_icon),("vote",vote),("gear",gear),("profile",profile),("screen",screen),("exit",exit_icon),("speaker",speaker),("keyboard",keyboard),("crosshair",crosshair),("network",network)]:
    icon(name,draw)
# Neutral grain on a new texture, tinted by the native UI for selected/hover states.
rng=random.Random(422)
im=Image.new("RGB",(64,32))
for y in range(32):
    for x in range(64):
        v=max(0,min(255,230+rng.randint(-12,10)-((x+y)%3)*4-abs(y-15)//3))
        im.putpixel((x,y),(v,v,v))
im.save(OUT/"button_grain.tga")
