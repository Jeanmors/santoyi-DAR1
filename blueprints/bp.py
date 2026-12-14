import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle, Circle
BG='#1f4e8c'; W='white'
def box(ax,x,y,w,h,t=None,fs=9,ls='-'):
    ax.add_patch(Rectangle((x,y),w,h,fill=False,ec=W,lw=1.2,ls=ls))
    if t: ax.text(x+w/2,y+h/2,t,color=W,ha='center',va='center',fontsize=fs,family='monospace')
def circ(ax,x,y,r,t=None):
    ax.add_patch(Circle((x,y),r,fill=False,ec=W,lw=1.2))
    if t: ax.text(x,y,t,color=W,ha='center',va='center',fontsize=7,family='monospace')
fig,axs=plt.subplots(1,3,figsize=(21,7.5),facecolor=BG)
for ax in axs:
    ax.set_facecolor(BG); ax.set_xlim(0,100); ax.set_ylim(0,100); ax.set_aspect('equal'); ax.axis('off')
    box(ax,1,1,98,98)
# 1 website
a=axs[0]; a.text(50,95,'1  santoyi.com  (Squarespace)',color=W,ha='center',fontsize=11,family='monospace')
box(a,4,6,20,84,ls='--'); a.text(14,86,'MENU',color=W,ha='center',fontsize=8,family='monospace')
for i,t in enumerate(['Home','DAR1','SF-1A','About']): box(a,6,72-i*10,16,7,t)
a.text(14,24,'DAR1 ->\ndar1.santoyi.com\n\nSF-1A ->\nsf-1a.santoyi.com',color=W,ha='center',va='center',fontsize=6.5,family='monospace')
box(a,28,74,68,14,'Tagline: "This is for the preservation of\nauthentically created music for tape\nenthusiasts and anyone else."',fs=7)
box(a,28,40,68,30,'Product area',fs=9)
box(a,28,22,32,14,'Log in\n(Auth.js)',fs=8); box(a,64,22,32,14,'Buy DAR1 $45\n(SF-1A $10 alone)',fs=8)
box(a,28,6,68,12,'About page: vision paragraph',fs=8)
# 2 DAR1
a=axs[1]; a.text(50,95,'2  DAR1 desktop app',color=W,ha='center',fontsize=11,family='monospace')
box(a,4,84,92,6)
for i,t in enumerate(['File','Edit','Degrade: on/off  (i)']): a.text(8+i*14 if i<2 else 40,87,t,color=W,va='center',fontsize=8,family='monospace')
circ(a,24,68,11,'reel'); circ(a,76,68,11,'reel')
a.plot([24,76],[57,57],color=W,lw=1.2); box(a,44,55,12,6,'head',fs=7)
box(a,4,46,92,6)
for i,t in enumerate(['<<','>>','play','stop','rec']): a.text(10+i*9,49,t,color=W,va='center',fontsize=8,family='monospace')
a.text(60,49,'tape size | pitch | lo-fi warp',color=W,va='center',fontsize=7,family='monospace')
for i in range(16):
    box(a,4+i*5.2,14,4.6,28)
    a.text(6.3+i*5.2,16,str(i+1),color=W,ha='center',fontsize=6,family='monospace')
a.text(50,44,'16-channel mixer (hand-drawn by Luis)',color=W,ha='center',fontsize=7,family='monospace')
box(a,4,4,30,7,'SF-1A (one compressor)',fs=7); box(a,36,4,28,7,'Edit: razor + splice',fs=7); box(a,66,4,30,7,'Wi-Fi / save status',fs=7)
# 3 SF-1A
a=axs[2]; a.text(50,95,'3  Santoyi SF-1A',color=W,ha='center',fontsize=11,family='monospace')
box(a,6,30,88,50)
box(a,10,68,30,8,'SANTOYI SF-1A',fs=8)
for i in range(4): circ(a,20+i*20,48,7)
a.text(50,36,'controls: not decided yet',color=W,ha='center',fontsize=7,family='monospace')
a.text(50,18,'face artwork: hand-drawn by Luis\nlook reference: ProCo RAT, black metal, white letters\nhybrid of dbx 165 + LA-2A',color=W,ha='center',va='center',fontsize=7.5,family='monospace')
plt.tight_layout(); plt.savefig('santoyi-blueprint-2026-12-02.png',dpi=110,facecolor=BG)
