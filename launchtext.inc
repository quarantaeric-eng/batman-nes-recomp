const wchar_t*lines[][8]={
{L"START · Passer",L"START · Skip",L"START スキップ",L"START · Weiter",L"START · Saltar",L"START · Salta",L"START · Pular",L"START · Verder"},
{L"Gotham City, sombre et déserte, est livrée au crime et à la violence. La ville prépare les festivités de son bicentenaire.",L"",L"犯罪と暴力が支配する暗く荒んだゴッサム・シティ。街では市制２００周年の祝祭の準備が進んでいた。",L"Gotham City ist dunkel und verlassen. Gewalt und Verbrechen regieren die Stadt, die sich auf ihre 200-Jahr-Feier vorbereitet.",L"Gotham, oscura y desierta, vive bajo el dominio del crimen y la violencia. La ciudad prepara la fiesta de su bicentenario.",L"Gotham City, buia e deserta, è in balia del crimine e della violenza. La città si prepara a festeggiare il bicentenario.",L"Sombria e deserta, Gotham vive sob o domínio do crime e da violência. A cidade prepara a festa do bicentenário.",L"Misdaad en geweld beheersen het donkere, verlaten Gotham. De stad bereidt zich voor op haar tweehonderdjarig bestaan."},
{L"Le Joker, chef de la pègre de Gotham, a répandu un gaz neurotoxique dans toute la ville. La population est terrifiée.",L"",L"街の悪党を束ねるジョーカーは、街中に神経ガスをまき散らし、市民を恐怖に陥れた。",L"Der Joker, Gothams Gangsterboss, hat in der ganzen Stadt Nervengas verbreitet. Die Menschen leben in Angst.",L"El Joker, jefe del crimen de Gotham, ha sembrado el terror al esparcir gas neurotóxico por toda la ciudad.",L"Joker, il re del crimine di Gotham, ha diffuso gas nervino per tutta la città, terrorizzando gli abitanti.",L"O Coringa, chefe do crime em Gotham, espalhou gás neurotóxico por toda a cidade e aterrorizou a população.",L"De Joker, de misdaadbaas van Gotham, heeft overal zenuwgas verspreid. De bevolking is doodsbang."},
{L"Vicki Vale, photoreporter, enquête sur le gaz. Chaque fois qu’elle est en danger, une silhouette noire la sauve. C’est…",L"",L"毒ガス事件を追う報道写真家ヴィッキー・ベール。幾度も危機に陥る彼女を救った謎の黒い影。その正体は…",L"Fotoreporterin Vicki Vale untersucht den Gasangriff. Immer wieder rettet sie eine schwarze Gestalt aus der Gefahr. Es ist …",L"Vicki Vale investiga el gas. Cada vez que la fotoperiodista corre peligro, una misteriosa figura negra la salva. Es…",L"La fotoreporter Vicki Vale indaga sul gas. Ogni volta che è in pericolo, una misteriosa figura nera la salva. È…",L"A fotógrafa Vicki Vale investiga o gás. Sempre que corre perigo, uma figura misteriosa de preto a salva. É…",L"Fotojournalist Vicki Vale onderzoekt het gas. Telkens als ze gevaar loopt, redt een zwarte schim haar. Het is…"},
{L"Batman reconnaît dans le Joker l’assassin de ses parents. Il livre un ultime combat pour les venger et mettre fin au règne du mal.",L"",L"戦いの中、バットマンは両親を殺した男がジョーカーだと思い出す。両親の仇を討ち、悪を滅ぼすため、全力で最後の戦いに挑む。",L"Batman erkennt im Joker den Mörder seiner Eltern. Im letzten Kampf will er sie rächen und das Böse besiegen.",L"Batman reconoce en el Joker al asesino de sus padres. Luchará con todas sus fuerzas para vengarlos y acabar con el mal.",L"Batman riconosce in Joker l’assassino dei suoi genitori. Nell’ultima battaglia darà tutto per vendicarli e sconfiggere il male.",L"Batman reconhece no Coringa o assassino de seus pais. Na batalha final, lutará com todas as forças para vingá-los e derrotar o mal.",L"Batman herkent in de Joker de moordenaar van zijn ouders. In zijn laatste strijd wil hij hen wreken en het kwaad verslaan."},
{L"As-tu déjà dansé avec le diable au clair de lune ? Ha ha ha…",L"",L"青白い月の下で悪魔と踊ったことはあるか？ ハハハ…",L"Hast du je im blassen Mondlicht mit dem Teufel getanzt? Ha ha ha…",L"¿Has bailado con el diablo a la luz de la luna? Ja, ja, ja…",L"Hai mai ballato col diavolo al chiaro di luna? Ah ah ah…",L"Já dançou com o diabo ao luar? Ha ha ha…",L"Heb je ooit met de duivel gedanst in het bleke maanlicht? Ha ha ha…"},
{L"Bienvenue, Batman ! Que dis-tu de ma dernière œuvre d’art ?",L"",L"ようこそ、バットマン！ 俺の最新作を見ていかないか？",L"Willkommen, Batman! Wie gefällt dir mein neuestes Kunstwerk?",L"¡Bienvenido, Batman! ¿Qué te parece mi última obra de arte?",L"Benvenuto, Batman! Che ne dici della mia ultima opera d’arte?",L"Bem-vindo, Batman! Que tal minha nova obra de arte?",L"Welkom, Batman! Wat vind je van mijn nieuwste kunstwerk?"},
{L"Salut, tête de chauve-souris ! Prêt à affronter ton destin ?",L"",L"よう、コウモリ野郎！ 運命を受け入れる覚悟はできたか？",L"Hallo, Fledermaushirn! Bereit für dein Schicksal?",L"¡Hola, cerebro de murciélago! ¿Listo para tu destino?",L"Salve, cervello di pipistrello! Pronto per il tuo destino?",L"Olá, cabeça de morcego! Pronto para encarar seu destino?",L"Dag, vleermuizenkop! Klaar voor je lot?"},
{L"Je sais que tu as tué mes parents. À ton tour de danser avec le diable au clair de lune !",L"",L"両親を殺したのはお前だ。今度はお前が青白い月の下で悪魔と踊る番だ！",L"Du hast meine Eltern ermordet. Jetzt tanzt du im blassen Mondlicht mit dem Teufel!",L"Sé que mataste a mis padres. ¡Ahora bailarás con el diablo a la luz de la luna!",L"So che hai ucciso i miei genitori. Ora ballerai col diavolo al chiaro di luna!",L"Sei que matou meus pais. Agora você vai dançar com o diabo ao luar!",L"Ik weet dat jij mijn ouders hebt vermoord. Nu dans jij met de duivel in het bleke maanlicht!"}};
int*translated(){
 int f=film.last,id=-1;
 if(lang==1&&!(clipId==0&&f>=560&&f<2025))return film.pixels;
 if(!clipId){
 if(f>=560&&f<2025)id=0;
 if(f>=2470&&f<2880)id=1;
 if(f>=2920&&f<3565)id=2;
 if(f>=3600&&f<4218)id=3;
 if(f>=4250&&f<4855)id=4;
 }
 if(f>=55&&clipId==3&&f<306)id=5;
 if(f>=55&&clipId==4&&f<541)id=6;
 if(f>=55&&clipId==6&&f<541)id=7;
 if(f>=60&&clipId==7&&f<485)id=8;
 if(id<0)return film.pixels;
 static int result[61440],cache[61440],last=-1;
 int top=id==0?99:id==1||id==4?61:id==8?154:141;
 int bottom=id==0?120:id==1?160:229,left=id==0?120:0;
 if(last!=id*8+lang){
 HDC dc=CreateCompatibleDC(NULL);BITMAPINFO bi={};bi.bmiHeader.biSize=40;bi.bmiHeader.biWidth=256;bi.bmiHeader.biHeight=-240;bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
 void*data;HBITMAP b=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&data,NULL,0);if(!b){DeleteDC(dc);return film.pixels;}
 HGDIOBJ old=SelectObject(dc,b);PatBlt(dc,0,0,256,240,BLACKNESS);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,id?RGB(253,242,219):RGB(170,187,255));
 for(int size=14;size>=8;--size){
 HFONT font=CreateFontW(-size,0,0,0,600,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,lang==2?L"Yu Gothic":L"Segoe UI");
 HGDIOBJ orig=SelectObject(dc,font);RECT r={left+8,top,248,bottom},t=r;
 int fl=DT_CENTER|DT_WORDBREAK|DT_NOPREFIX;
 int h=DrawTextW(dc,lines[id][lang],-1,&t,fl|DT_CALCRECT);
 bool fit=h<=bottom-top&&t.right-t.left<=r.right-r.left;
 if(fit){r.top+=(bottom-top-h)/2;DrawTextW(dc,lines[id][lang],-1,&r,fl);}
 SelectObject(dc,orig);DeleteObject(font);if(fit)break;
 }
 GdiFlush();memcpy(cache,data,sizeof cache);SelectObject(dc,old);DeleteObject(b);DeleteDC(dc);last=id*8+lang;
 }
 memcpy(result,film.pixels,sizeof result);
 for(int y=top;y<bottom;y++)memcpy(result+y*256+left,cache+y*256+left,4*(256-left));
 return result;
}
