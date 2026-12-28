from pathlib import Path
import re
from py65.devices.mpu6502 import MPU as m
src=Path('..')
rom=Path('initial.bin').read_bytes()[4392:135464]
def ins(b,pc):
 off=b*8192+(pc&8191)
 op,mode=m.disassemble[rom[off]]
 n=1 if mode in ('acc','imp') else 3 if mode in ('abs','abx','aby','ind') else 2
 v=int.from_bytes(rom[off+1:off+n],'little')
 return op,mode,v,pc+n
def emit(b,pc):
 op,mode,v,e=ins(b,pc)
 a=dict(zpg=str(v),zpx=f'({v}+X)&255',zpy=f'({v}+Y)&255',abs=str(v),abx=f'{v}+X',aby=f'{v}+Y',iny=f'Word({v})+Y',inx=f'Word(({v}+X)&255)').get(mode)
 src=str(v) if mode=='imm' else 'A' if mode=='acc' else f'Read({a})'
 def write(x):return f'A={x};' if mode=='acc' else f'Write({a},{x});'
 if op in ('LDA','LDX','LDY'):return op[-1]+'=NZ('+src+');'
 if op in ('STA','STX','STY'):return write(op[-1])
 if op in ('CMP','CPX','CPY'):return 'Compare('+dict(CMP='A',CPX='X',CPY='Y')[op]+','+src+');'
 if op in ('ORA','EOR','AND'):return 'A=NZ(A'+dict(ORA='|',EOR='^',AND='&')[op]+src+');'
 if op in ('ADC','SBC'):return 'Add('+src+('^255' if op=='SBC' else '')+');'
 if op in ('ASL','ROL','LSR','ROR'):return write(op+'('+src+')')
 if op in ('INC','DEC'):return write('NZ('+src+(' +1' if op=='INC' else ' -1')+');'.rstrip(';'))
 if op in ('INX','DEX','INY','DEY'):return op[-1]+'=NZ('+op[-1]+(' +1);' if op[0]=='I' else ' -1);')
 if mode=='rel':
  cond=dict(BEQ='Z',BNE='!Z',BPL='!N',BMI='N',BVS='V',BVC='!V',BCS='C',BCC='!C')[op]
  return f'return {cond}?{e+(v if v<128 else v-256)}:{e};'
 if op=='JSR':return f'Push({(e-1)>>8});Push({(e-1)&255});return {v};'
 if op=='JMP':return 'return '+(str(v) if mode=='abs' else f'Word({v})')+';'
 if op in ('TAX','TXA','TAY','TYA','TSX'):return op[2]+'=NZ('+op[1]+');'
 return dict(TXS='S=X;',RTS='return 1+Pop()+256*Pop();',RTI='Restore(Pop());return Pop()+256*Pop();',SEI='I=true;',CLI='I=false;',CLC='C=false;',SEC='C=true;',PHA='Push(A);',PLA='A=NZ(Pop());',BIT='Bit('+src+');',PHP='Push(Flags()|16);',PLP='Restore(Pop());',NOP='').get(op,'throw new Exception("Stop %X");'%pc)

# Block boundaries only. Read each instruction and operand from the local cartridge.
out=[(src/'runtime.inc').read_text()]
links=[]
for line in (src/'addresses.txt').read_text().splitlines():
 bank,x,count=line.split()
 b=int(bank);p=int(x,16)
 name='B'+bank+'_'+x
 links.append('blocks[%d]=%s;'%(8192*b+(p&8191),name))
 out.append('int '+name+'(){'+('recordActor();' if name=='B14_CB5B' else ''))
 for _ in range(int(count)):
  op,mode,v,e=ins(b,p)
  code=emit(b,p).replace('Pop()+256*Pop()','PopWord()')
  if code.startswith('throw new'):code='throw -1;'
  if p==0xdddb and b==14:out.append('if(previousWeapon){int t=r[166]&240;X=t==0?96:t==96?192:t==192?80:0;}')
  out.append(code+' // %04X %s'%(p,op))
  p=e
 if mode!='rel' and op not in ('JSR','JMP','RTS','RTI','BRK','???'):out.append('return %d;'%p)
 out.append('}')
out+=['void Link(){']+links+['}',(src/'picture.inc').read_text()]
Path('campaign.cpp').write_text(chr(10).join(out))
from pathlib import Path
s=Path('campaign.cpp').read_text()
s=s.replace('void Write(int a,int v){','''bool unlimited=false,invincible=false;
extern bool wide;
bool previousWide=false;
void Write(int a,int v){
 if(invincible&&a==183&&(v&255)<r[183]&&r[183]<=8)return;
''').replace('Write(190,NZ(Read(190) -1));','if(!unlimited)Write(190,NZ(Read(190) -1));')
s=s.replace('Write(31,A); // 8B5C STA','''Write(31,A); // 8B5C STA
 if(wide&&!(r[137]&128)){
 int camera=r[218]*256+r[219];
 int left=camera<88?0:camera>1704?1616:camera-88;
 int lo=left<64?0:(left-64)/32,hi=(left+496)/32;
 if(hi>63)hi=63;
 r[29]=(lo/8)*16+lo%8;r[31]=(hi/8)*16+hi%8;
 }''')
s=s.replace('Write(21,A); // 8C45 STA','''Write(21,A); // 8C45 STA
 if((wide||previousWide)&&!(r[137]&128)){
 int x=Read(Word(20)),y=Read(Word(20)+1);
 bool before=x>=r[161]&&x<=r[163]&&y>=r[160]&&y<=r[162];
 bool inside=x>=r[29]&&x<=r[31]&&y>=r[28]&&y<=r[30];
 if(inside&&!before){Push(140);Push(163);return 36009;}
 return 36004;
 }''').replace('int B7_8C17(){','int B7_8C17(){previousWide=wide;').replace('Reset();stage=j;', 'Reset();previousWide=false;stage=j;')
Path('widecore.cpp').write_text(s)
for addr in ['9420','9449','9ACB','9A07','9E29']:
 import re
 s=re.sub(r'return N\?([^;]+); // '+addr+' BMI',r'return (invincible||N)?\1; // '+addr+' BMI',s)
s=s.replace('return C?60301:60279; // EB75','return (invincible||C)?60301:60279; // EB75')
Path('widecore.cpp').write_text(s)

s=Path('widecore.cpp').read_text()
existing={int(n) for n in re.findall(r'blocks\[(\d+)\]=B',s)}
extra=[0x863a,0x89da,0x867c,0x873a,0x87fa,0x88a6,0x8a2d,0x8b01,0x8b34,0x8be5,0x8c92,0x8d45]
out=['''extern int A,X,Y,S,(*blocks[131072])();
extern bool C,N,Z,V,I;
int Read(int),Word(int),PopWord(),Pop(),NZ(int),ASL(int),LSR(int),ROL(int),ROR(int),Flags();
void Write(int,int),Push(int),Compare(int,int),Bit(int),Add(int),Restore(int);
''']
links=[]
while extra:
 pc=extra.pop()
 assert 32768<=pc<=65535,pc
 b=pc//8192+8;idx=pc+65536
 if idx in existing:continue
 existing.add(idx);op,mode,v,e=ins(b,pc)
 assert op not in ('BRK','???'),hex(pc)
 if op in ('JSR','JMP') and mode=='abs':extra.append(v)
 if mode=='rel':extra.append(e+(v if v<128 else v-256))
 if op not in ('JMP','RTS','RTI') and not(op=='JSR' and v==0xc588):extra.append(e)
 code=emit(b,pc).replace('Pop()+256*Pop()','PopWord()')
 if mode!='rel' and op not in ('JSR','JMP','RTS','RTI'):code+='return %d;'%e
 out.append('static int fix%04X(){%s}'%(pc,code))
 links.append('blocks[%d]=fix%04X;'%(idx,pc))
out.append('void installEnemies(){' + ''.join(links)+'}')
Path('enemies.cpp').write_text('\n'.join(out))
print(len(links))
