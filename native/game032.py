import ctypes as C,os,sys,json,time,struct
from pathlib import Path
base=Path(__file__).resolve().parent
managed='--rl' in sys.argv
runtime=Path(os.environ['RECOMPLAUNCHER_DATA'])/'runtime' if managed else base
os.chdir(runtime)
sys.path.insert(0,str(base/'deps'))
import pygame as pg
g=C.CDLL(str(base/'batman.so'))
g.screenbuf.restype=g.filmframe.restype=C.c_void_p
if not g.loadcart():raise RuntimeError('ROM')
g.initgame()
buf=(C.c_short*800)()
labels,dialogs=json.loads(Path('strings.json').read_text())
names="1-1 1-2 1-3 2-1 2-2 2-3 2-4 3-1 3-2 3-3 3-4 4-1 4-2 4-3 4-4 5-1 5-2 5-3".split()
cuts={0:1,3:2,7:3,11:4,15:5,17:6,18:7}
pg.mixer.pre_init(48000,-16,1,512)
pg.init()
pg.display.set_caption('Batman NES v0.2.12 | Linux')
window=pg.display.set_mode((960,540),pg.RESIZABLE)
clock=pg.time.Clock()
audio=pg.mixer.Channel(0) if pg.mixer.get_init() else None
def image(ptr,w,h):
 if not ptr:raise RuntimeError('Image manquante')
 pic=pg.image.frombuffer(C.string_at(ptr,w*h*4),(w,h),'BGRA');pic.set_alpha(None);return pic
def gameFrame(wide):
 return image(g.screenbuf(wide),432,243) if wide else image(g.screenbuf(0),256,240)
if '--test' in sys.argv:
 for j in range(18):
  g.room(j,0)
  for t in range(480):
   result=g.tick((1 if t%240<168 else 2)+(64 if t%14<3 else 0)+(128 if t%58<23 else 0),0,9,buf)
   if result<-1:raise RuntimeError((j,t,result))
   if result>=0:break
  window.blit(gameFrame(1),(0,0));pg.display.flip()
  print(names[j],t,result)
 for i in range(8):
  n=g.filmstart(i)
  assert g.filmframe(n-1)
 print('OK',pg.display.get_driver(),pg.mixer.get_init())
 pg.quit();sys.exit()
lang=0;crt=0;wide=True;ammo=lives=god=False;stable=True;fps=False;sound=True
if managed:
 wide='--nes' not in sys.argv
 fps='--fps' in sys.argv
 sound='--mute' not in sys.argv
 crt=int('--crt' in sys.argv and '--no-crt' not in sys.argv)
choice=stage=selected=0;fresh=menu=True;clip=-1;pending=None;running=True
fonts={}
def text(s,x,y,size,color=(240,240,240),center=False):
 key=(size,lang)
 if key not in fonts:fonts[key]=pg.font.SysFont('notosanscjk',size) if lang==2 else pg.font.Font(None,size)
 surf=fonts[key].render(s,True,color)
 window.blit(surf,(x-surf.get_width()//2 if center else x,y))
def play(i):
 global clip,start,count
 clip=i;count=g.filmstart(i);start=time.monotonic()
 if audio:
  audio.stop()
  if sound:
   with open('build/films.bin','rb') as f:
    f.seek(i*16);_,off,_,length=struct.unpack('<4I',f.read(16));f.seek(off)
    audio.play(pg.mixer.Sound(buffer=f.read(length*2)))
 start=time.monotonic()
def begin(j,carry=False,intro=False):
 global stage,menu,fresh,selected,pending,clip
 menu=False;fresh=False;selected=j if j<18 else 0
 if intro:pending=(j,carry);play(0)
 elif j in cuts:pending=(j,carry);play(cuts[j])
 else:stage=j;g.room(j,carry)
def finish():
 global stage,menu,fresh,clip,splash
 if audio:audio.stop()
 if clip==0:play(1);return
 clip=-1;stage,carry=pending
 if stage==18:stage=0;fresh=menu=splash=True
 else:g.room(stage,carry)
def toggle():
 global menu,choice,selected
 if menu and fresh:begin(selected,False,selected==0)
 else:menu=not menu;choice=0;selected=stage
def full():
 global window
 window=pg.display.set_mode((960,540),pg.RESIZABLE) if window.get_flags()&pg.FULLSCREEN else pg.display.set_mode((0,0),pg.FULLSCREEN)
pad=None
from pygame._sdl2 import controller
controller.init()
def connect():
 global pad
 pad=next((controller.Controller(i) for i in range(controller.get_count()) if controller.is_controller(i)),None)
connect()
extras=[('Vies infinies','Invincibilité'),('Infinite lives','Invincibility'),('残機無限','無敵'),('Unendlich Leben','Unverwundbar'),('Vidas infinitas','Invencibilidad'),('Vite infinite','Invincibilità'),('Vidas infinitas','Invencível'),('Oneindige levens','Onkwetsbaar')]
ui=[['Clavier', 'Manette', 'Retour au titre', 'Droite', 'Gauche', 'Bas', 'Haut', 'Attaque', 'Saut', 'Arme précédente', 'Arme suivante', 'Pause NES', 'Par défaut', 'Retour', 'Quitter la partie ?', 'Appuyez sur une touche', 'Appuyez sur un bouton'], ['Keyboard', 'Controller', 'Return to title', 'Right', 'Left', 'Down', 'Up', 'Attack', 'Jump', 'Previous weapon', 'Next weapon', 'NES pause', 'Defaults', 'Back', 'Leave game?', 'Press a key', 'Press a button'], ['キーボード', 'コントローラー', 'タイトルに戻る', '右', '左', '下', '上', '攻撃', 'ジャンプ', '前の武器', '次の武器', '一時停止', '初期設定', '戻る', 'ゲームを終了しますか？', 'キーを押す', 'ボタンを押す'], ['Tastatur', 'Controller', 'Zum Titel', 'Rechts', 'Links', 'Unten', 'Oben', 'Angriff', 'Sprung', 'Vorige Waffe', 'Nächste Waffe', 'NES-Pause', 'Standard', 'Zurück', 'Spiel verlassen?', 'Taste drücken', 'Knopf drücken'], ['Teclado', 'Mando', 'Volver al título', 'Derecha', 'Izquierda', 'Abajo', 'Arriba', 'Ataque', 'Salto', 'Arma anterior', 'Arma siguiente', 'Pausa NES', 'Restablecer', 'Volver', '¿Salir de la partida?', 'Pulsa una tecla', 'Pulsa un botón'], ['Tastiera', 'Controller', 'Torna al titolo', 'Destra', 'Sinistra', 'Giù', 'Su', 'Attacco', 'Salto', 'Arma precedente', 'Arma successiva', 'Pausa NES', 'Predefiniti', 'Indietro', 'Uscire dalla partita?', 'Premi un tasto', 'Premi un pulsante'], ['Teclado', 'Controle', 'Voltar ao título', 'Direita', 'Esquerda', 'Baixo', 'Cima', 'Ataque', 'Pulo', 'Arma anterior', 'Próxima arma', 'Pausa NES', 'Restaurar', 'Voltar', 'Sair da partida?', 'Pressione uma tecla', 'Pressione um botão'], ['Toetsenbord', 'Controller', 'Terug naar titel', 'Rechts', 'Links', 'Omlaag', 'Omhoog', 'Aanval', 'Springen', 'Vorig wapen', 'Volgend wapen', 'NES-pauze', 'Standaard', 'Terug', 'Spel verlaten?', 'Druk op een toets', 'Druk op een knop']]
page=0
capture=False
defaults=[[pg.K_RIGHT,pg.K_LEFT,pg.K_DOWN,pg.K_UP,pg.K_z,pg.K_x,pg.K_q,pg.K_e,pg.K_p],[14,13,12,11,2,0,9,10,4]]
padnames=['A','B','X','Y','Back','Guide','Start','LS','RS','LB','RB','D-pad up','D-pad down','D-pad left','D-pad right']
config=runtime/'controls.json'
def allowed(d,k):
 return (k in range(15) and k not in (5,6)) if d else (k not in (pg.K_ESCAPE,pg.K_RETURN) and not pg.K_F1<=k<=pg.K_F12 and k>0 and bool(pg.key.name(k)))
try:
 maps=json.loads(config.read_text())
 if len(maps)!=2 or not all(len(a)==len(set(a))==9 and all(allowed(d,k) for k in a) for d,a in enumerate(maps)):raise ValueError()
except (ValueError,TypeError,OSError,OverflowError):maps=[x[:] for x in defaults]
def savekeys():
 config.write_text(json.dumps(maps))
def handle(e,k):
 global choice,page,capture,stage,selected,fresh,menu,clip,pending,splash
 if capture:
  if (e.type==pg.KEYDOWN and k in (pg.K_ESCAPE,pg.K_F1)) or (e.type==pg.CONTROLLERBUTTONDOWN and e.button==6):capture=False;return
  d=page-1
  if e.type!=(pg.CONTROLLERBUTTONDOWN if d else pg.KEYDOWN):return
  v=e.button if d else k
  if not allowed(d,v):return
  a=maps[d]
  if v in a:a[a.index(v)]=a[choice]
  a[choice]=v;capture=False;savekeys();return
 n=2 if page==3 else 11
 if k in (pg.K_UP,pg.K_DOWN):choice=(choice+(1 if k==pg.K_DOWN else -1))%n
 if k in (pg.K_ESCAPE,pg.K_F1) or k==pg.K_RETURN and choice==(0 if page==3 else 10):
  choice=page+10;page=0;return
 if k!=pg.K_RETURN:return
 if page==3:
  if audio:audio.stop()
  stage=selected=choice=page=0;fresh=menu=splash=True;clip=-1;pending=None;g.room(0,0)
 elif choice==9:maps[page-1]=defaults[page-1][:];savekeys()
 else:capture=True

g.titleFrame.restype=C.c_void_p
splash=bool(g.titleFrame(0))
raw=Path('city.bgr').read_bytes();city=pg.image.fromstring(bytes(v for b,gc,r,_ in struct.iter_unpack('BBBB',raw) for v in (r,gc,b)),(864,486),'RGB')
rain=pg.mixer.Channel(1) if audio else None
weather=pg.mixer.Sound('storm.wav') if rain else None
playing=music=False
fade=None
def theme():
 global playing,music,fade
 if not rain:return
 if splash and sound and not playing:
  playing=True
  rain.set_volume(.70);rain.play(weather,-1)
  path=runtime.parent/'Music'/'intro.mp3'
  if path.is_file():
   try:
    pg.mixer.music.load(str(path));pg.mixer.music.set_volume(.47);pg.mixer.music.play(-1);music=True
   except (pg.error,OSError):pass
 if not playing:return
 now=pg.time.get_ticks()
 if splash:fade=None
 elif fade is None:fade=now
 v=0 if not sound else 1 if fade is None else max(0,1-(now-fade)/1500)**2
 rain.set_volume(.70*v)
 if music:pg.mixer.music.set_volume(.47*v)
 if not v:
  rain.stop()
  if music:pg.mixer.music.stop();pg.mixer.music.unload()
  playing=music=False;fade=None
logo=pg.image.frombytes(Path('studio.bgr').read_bytes(),(864,486),'BGRA').convert()
studio=True
boot=pg.time.get_ticks()
home=False
mainRows=[['Jouer', 'Charger', 'Options'], ['Play', 'Load', 'Options'], ['プレイ', 'ロード', 'オプション'], ['Spielen', 'Laden', 'Optionen'], ['Jugar', 'Cargar', 'Opciones'], ['Gioca', 'Carica', 'Opzioni'], ['Jogar', 'Carregar', 'Opções'], ['Spelen', 'Laden', 'Opties']]
progress=runtime.parent/'progress.sav'
saved=-1
try:
 data=progress.read_bytes()
 if len(data)==1 and data[0]<18:saved=data[0]
except OSError:pass
held=until=0
step=0
while running:
 if '--smoke' in sys.argv:
  if step in (0,2,3,6,9,12,20,25):pg.event.post(pg.event.Event(pg.KEYDOWN,key=pg.K_RETURN if step<20 else pg.K_ESCAPE))
  if step==45:
   assert stage==0 and not menu and not fresh and clip==-1
   print('Smoke OK');break
  step+=1
 W,H=window.get_size();window.fill((9,15,32));weapon=0
 for e in pg.event.get():
  if e.type==pg.QUIT:running=False;continue
  if e.type in (pg.CONTROLLERDEVICEADDED,pg.CONTROLLERDEVICEREMOVED):connect();continue
  if e.type==pg.KEYDOWN:k=e.key
  elif e.type==pg.CONTROLLERBUTTONDOWN:k={0:pg.K_RETURN,1:pg.K_ESCAPE,6:pg.K_F1,9:pg.K_q,10:pg.K_e,11:pg.K_UP,12:pg.K_DOWN,13:pg.K_LEFT,14:pg.K_RIGHT}.get(e.button,0)
  else:continue
  if studio and k in (pg.K_RETURN,pg.K_F1):studio=False;continue
  if splash:
   if k==pg.K_F11:full()
   elif (e.type==pg.KEYDOWN and k==pg.K_RETURN) or (e.type==pg.CONTROLLERBUTTONDOWN and e.button==6):splash=False;home=True;choice=0
   continue
  if menu and fresh and not page and k!=pg.K_F11:
   if e.type==pg.CONTROLLERBUTTONDOWN and e.button==6:k=pg.K_RETURN
   if home:
    if k in (pg.K_ESCAPE,pg.K_F1):home=False;splash=True;choice=0
    elif k in (pg.K_UP,pg.K_DOWN):choice=(choice+(1 if k==pg.K_DOWN else -1))%3
    elif k==pg.K_RETURN and (choice!=1 or saved>=0):
     action=choice;home=False;choice=selected=0
     if action==0:begin(0,False,True)
     elif action==1:
      stage=selected=saved;menu=fresh=False;g.room(stage,0)
    continue
   if k in (pg.K_ESCAPE,pg.K_F1):home=True;choice=2;continue
  if page:handle(e,k);continue
  if not menu and clip<0:
   d=int(e.type==pg.CONTROLLERBUTTONDOWN)
   code=e.button if d else k
   if code in maps[d][6:8]:
    weapon=-1 if code==maps[d][6] else 1
    continue
   if d and e.button!=6:continue
  if k==pg.K_F11:full();continue
  if clip>=0:
   if k in (pg.K_RETURN,pg.K_ESCAPE,pg.K_F1):finish()
   continue
  if k in (pg.K_ESCAPE,pg.K_F1) and not fresh:toggle();continue
  if k==pg.K_F2:wide=not wide
  if k==pg.K_F3:crt=1-crt
  if k==pg.K_F5:stable=not stable
  if k==pg.K_F6:fps=not fps
  if not menu:
   if k in (pg.K_LSHIFT,pg.K_RSHIFT) and maps[0]==defaults[0]:weapon=1
   continue
  if k in (pg.K_UP,pg.K_DOWN):choice=(choice+(1 if k==pg.K_DOWN else -1))%15
  if k not in (pg.K_LEFT,pg.K_RIGHT,pg.K_RETURN):continue
  d=-1 if k==pg.K_LEFT else 1
  if choice==0:
   if k!=pg.K_RETURN:selected=(selected+d)%18
   elif fresh or selected!=stage:begin(selected,False,selected==0)
   else:toggle()
  elif choice==1:lang=(lang+d)%8
  elif choice==2:sound=not sound
  elif choice==3:full()
  elif choice==4:crt=1-crt
  elif choice==5:wide=not wide
  elif choice==6:lives=not lives
  elif choice==7:god=not god
  elif choice==8:ammo=not ammo
  elif choice==9:fps=not fps
  elif choice==10 and k==pg.K_RETURN:g.room(stage,0);menu=False;fresh=False
  elif choice in (11,12,13) and k==pg.K_RETURN:
   if choice==13 and fresh:choice=selected=0;splash=True
   else:page=choice-10;choice=0
  elif choice==14 and k==pg.K_RETURN:running=False
 trig=sum(1<<i for i in range(2) if pad and pad.get_axis(4+i)>(7500 if held&(1<<i) else 20500))
 press=trig&~held;held=trig
 if not menu and clip<0 and not fresh and press and trig!=3:
  res=g.quickState(int(press==2))
  if press==2 and res>=0:
   selected=stage=res&31
   wide,lives,god,ammo=[bool(res&v) for v in (32,64,128,256)]
   if audio:audio.stop()
  note='R2   --' if res==-1 else 'ERROR' if res<0 else (('L2   SAVED' if lang else 'L2   SAUVEGARDE OK') if press==1 else ('R2   LOADED' if lang else 'R2   CHARGEMENT OK'))
  until=pg.time.get_ticks()+950
 if studio:
  ms=pg.time.get_ticks()-boot
  if ms<2800:
   window.fill((0,0,0));unit=max(1,min(W//16,H//9))
   frame=pg.transform.scale(logo,(16*unit,9*unit))
   frame.set_alpha(min(255,ms*255//700,(2800-ms)*255//700))
   window.blit(frame,((W-16*unit)//2,(H-9*unit)//2));pg.display.flip();clock.tick(60);continue
  studio=False
 theme()
 if splash:
  pic=image(g.titleFrame(pg.time.get_ticks()),864,486)
  unit=max(1,min(W//16,H//9))
  window.fill((0,0,0))
  window.blit(pg.transform.scale(pic,(16*unit,9*unit)),((W-16*unit)//2,(H-9*unit)//2))
 elif menu:
  l=labels[lang];u=max(14,min(H//19,W//24));x=W//2-9*u;y=H//2-9*u
  if fresh:
   pic=city.copy();t=pg.time.get_ticks()%3600000
   for i in range(430):
    z=i%4;f=int(t*(.22+.135*z));rx=(i*371-f//4)%864;ry=(i*197+i*i*31+f)%516-20
    pg.draw.line(pic,(47+z*9,69+z*10,95+z*10),(rx,ry),(rx-1-z,ry+4+z*3))
   unit=max(1,min(W//16,H//9))
   window.blit(pg.transform.scale(pic,(16*unit,9*unit)),((W-16*unit)//2,(H-9*unit)//2))
  else:
   window.fill((0,0,0))
   pic=gameFrame(wide);aspect=16/9 if wide else 256/240
   pw=int(min(W,H*aspect));ph=int(pw/aspect);px=(W-pw)//2;py=(H-ph)//2
   window.blit(pg.transform.scale(pic,(pw,ph)),(px,py))
   if crt and ph>=480:
    for row in range(pic.get_height()):pg.draw.line(window,(0,0,0),(px,py+row*ph//pic.get_height()),(px+pw-1,py+row*ph//pic.get_height()))
  if home:
   u=max(12,min(H//21,W//22));x=W//2-5*u;y=H//2-3*u
   pg.draw.rect(window,(9,15,32),(x,y,10*u,6*u))
   pg.draw.rect(window,(255,199,62),(x,y,10*u,3))
   for i,label in enumerate(mainRows[lang]):
    yy=y+u//2+i*5*u//3
    if i==1:label+=('    '+names[saved] if saved>=0 else '    --')
    if i==choice:pg.draw.rect(window,(255,199,62),(x+u//2,yy,9*u,3*u//2))
    text(label,W//2,yy+u//3,int(.86*u),(9,15,32) if choice==i else (145,158,180) if i==1 and saved<0 else (231,239,255),True)
   pg.display.flip();clock.tick(30);continue
  pg.draw.rect(window,(9,15,32),(x-14,y-6,18*u+28,18*u+12))
  text('BATMAN    /    '+names[selected],x,y,u,(255,196,45))
  rows=[("Select Stage",'< '+names[selected]+' >'),(l[2],l[0]),(l[3],sound),(l[4],bool(window.get_flags()&pg.FULLSCREEN)),('CRT',crt),('16:9',wide),(extras[lang][0],lives),(extras[lang][1],god),(['Munitions infinies','Infinite ammo','弾数無限','Unendliche Munition','Munición infinita','Munizioni infinite','Munição infinita','Onbeperkte munitie'][lang],ammo),('FPS',fps),(l[5],''),(l[6],'')]
  tx=ui[lang]
  rows[-1:-1]=[(v,'>') for v in tx[:3]]
  if page==3:rows=[(tx[13],''),(tx[2],'')]
  elif page:
   rows=[(tx[i+3],tx[14+page] if capture and choice==i else pg.key.name(code).upper() if page==1 else padnames[code]) for i,code in enumerate(maps[page-1])]+[(tx[12],''),(tx[13],'')]
  if page:text(tx[14 if page==3 else page-1],x,y+u,int(.75*u),(255,196,45))
  for i,(name,val) in enumerate(rows):
   yy=y+(i+2)*u;col=(245,245,245)
   if i==choice:pg.draw.rect(window,(255,196,45),(x-10,yy-3,18*u,u));col=(8,14,24)
   text(name,x,yy,int(.78*u),col);text(val if isinstance(val,str) else l[7 if val else 8],x+(9 if page else 13)*u,yy,int(.65*u if page else .78*u),col)
  text('ENTER / A     •     ESC / START     •     F11',W//2,y+17*u,int(.58*u),(155,185,225),True)
 else:
  if clip>=0:
   f=int((time.monotonic()-start)*60.0998265)
   if f>=count:finish();continue
   pic=image(g.filmframe(f),256,240);aspect=4/3
  else:
   if saved!=stage and 0<=stage<18 and '--smoke' not in sys.argv:
    saved=stage
    try:
     tmp=progress.with_suffix('.tmp');tmp.write_bytes(bytes([stage]));tmp.replace(progress)
    except OSError:pass
   keys=pg.key.get_pressed()
   def button(i):return pad and pad.get_button(i)
   ax=pad.get_axis(0) if pad else 0;ay=pad.get_axis(1) if pad else 0
   bits=0
   for i,mask in enumerate((1,2,4,8,64,128,0,0,32)):
    if keys[maps[0][i]] or button(maps[1][i]):bits|=mask
   if ax>15000:bits|=1
   if ax< -15000:bits|=2
   if ay>15000:bits|=4
   if ay< -15000:bits|=8
   if maps[0]==defaults[0]:
    if keys[pg.K_SPACE]:bits|=128
    if keys[pg.K_w]:bits|=64
   if keys[pg.K_RETURN]:bits|=16
   if weapon:bits|=16
   result=g.tick(bits,weapon<0,wide+2*lives+4*god+8*stable+16*ammo,buf)
   if result==99:fresh=menu=True;selected=stage;continue
   if result>=0:begin(result,True);continue
   if result<-1:raise RuntimeError(hex(-100000-result))
   if audio and sound and not audio.get_queue():audio.queue(pg.mixer.Sound(buffer=bytes(buf)))
   pic=gameFrame(wide);aspect=16/9 if wide else 256/240
  w=int(min(W,H*aspect));h=int(w/aspect);x=(W-w)//2;y=(H-h)//2
  window.blit(pg.transform.scale(pic,(w,h)),(x,y))
  if crt and h>=480:
   for row in range(pic.get_height()):pg.draw.line(window,(0,0,0),(x,y+row*h//pic.get_height()),(x+w-1,y+row*h//pic.get_height()))
  if pg.time.get_ticks()<until:text(note,15,H-35,25,(255,202,60))
  if fps:text(str(round(clock.get_fps(),1))+' FPS',10,8,24)
 pg.display.flip();clock.tick_busy_loop(60 if not menu else 30)
pg.quit()





