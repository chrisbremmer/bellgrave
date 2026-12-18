#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

typedef uint8_t U;
typedef int8_t I;
#define D RGB(2,2,6)
#define W RGB(31,31,28)
#define G RGB(31,22,7)
#define T RGB(7,29,24)
#define R RGB(31,7,10)
const uint16_t bg[]={
 D,RGB(5,5,10),RGB(9,9,16),W,
 D,RGB(10,7,15),RGB(18,12,19),G,
 D,RGB(4,8,13),RGB(6,14,18),T,
 D,RGB(12,3,9),RGB(22,6,11),R,
 D,RGB(12,9,18),RGB(21,16,23),RGB(31,27,21)
};
const uint16_t obj[]={
 D,D,T,W,D,D,RGB(24,11,3),G,D,D,R,RGB(31,23,19),D,D,RGB(19,10,31),W,
 D,W,W,W,D,D,RGB(31,10,3),W,D,D,RGB(6,16,31),T
};
const U font[][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
{15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
{17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},
{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
{14,17,17,15,1,2,12}
};
const char * const tiles[]={
"1111111011111110111111101111111011111110111111101111111000000000",
"1111111011211110111111101111111011111210111111101111111000000000",
"2222222011111110111111100000000022202222111011111110111100000000",
"0000000000033000003323000033230000222200123333210122221000111100",
"0000000001100110122112211222222101222210001221000001100000000000",
"0000000003300330333333333333333303333330003333000003300000000000",
"0001100000122100012332101230032112300321012332100012210000011000",
"0011110001222210123333211233332112333321123333210122221000111100",
"0000000000011000001221000123321001233210001221000001100000000000",
"0011110001333310111111111230032112333321012222100122221001100110",
"0110011012211221122222210133331001311310013333100122221011200211",
"1000000112100121122112211123321101233210012332100121121011000011",
"0122221012333321123333211313313113133131123333210122221011200211",
"1000000112100121122222211233332112311321013333100012210001000010",
"0001100000122100012332101233332112333321012332100012210000011000",
"0003000000030000003330003333333000333000000300000003000000000000",
"0000000000011000001331000013310000011000000000000000000000000000",
"0000111100012222001223330122332212222111122213311222133112221111",
"1111000022221000333221002222221011112221133122211331222111112221",
"1222222201223333001332220012222201223222012233331222211111111000",
"2222222133332210222331002222210022232210333322101112222100011111",
"0000011100001222000123310012333200123322012333220123322212332222",
"1110000022210000133210002223210022232100222322102222221022222221",
"1233222212322222122222221333333312222222111111110000000100000001",
"2222222122222221222222213333333122222221111111111000000010000000",
"1100000012100111122112221232233312233322112233110122331101223333",
"0000001111100121222112213332232122333221113322111133221033332210",
"0122233300122222001221110122212212200111120000121000012200001111",
"3332221022222100111221002212221011100221210000212210000111110000"
};
U data[16];
void art(void){
 U i,j,k,a,b,c;
 for(i=0;i<29;i++){
  for(j=0;j<8;j++){
   a=b=0;
   for(k=0;k<8;k++){
    c=tiles[i][j*8+k]-48;
    a=a*2+(c&1); b=b*2+(c>>1);
   }
   data[j*2]=a;data[j*2+1]=b;
  }
  set_sprite_data(i,1,data); set_bkg_data(i+64,1,data);
 }
 for(i=0;i<36;i++){
  for(j=0;j<8;j++) data[j*2]=data[j*2+1]=j<7?font[i][j]<<2:0;
  set_bkg_data(i+1,1,data);
 }
 fill_bkg_rect(0,0,20,18,0);
}
void cell(U x,U y,U t,U p){
 set_bkg_tile_xy(x,y,t);
 VBK_REG=1;set_bkg_tile_xy(x,y,p);VBK_REG=0;
}
void say(U x,U y,const char *s,U p){
 while(*s){
  U c=*s++;
  cell(x++,y,c==32?0:c>=65?c-64:c-21,p);
 }
}
void num(U x,U y,uint16_t v,U p){
 cell(x,y,27+v/100,p); cell(x+1,y,27+v/10%10,p); cell(x+2,y,27+v%10,p);
}
U hard,room,life,state,age,last,key,tap,tick,wave,seed,style;
uint16_t score,best;
U rnd(void){seed=seed*13+17;return seed;}
void frame(void){
 vsync(); key=joypad();tap=key&~last;last=key;tick++;if(age<250)age++;
}
void tone(U freq,U env){
 NR21_REG=0x80;NR22_REG=env;NR23_REG=freq;NR24_REG=0x87;
}
void crash(U pitch){
 NR41_REG=0;NR42_REG=0xd3;NR43_REG=pitch;NR44_REG=128;
}
void ding(U lo){
 NR10_REG=0;NR11_REG=128;NR12_REG=0xb5;NR13_REG=lo;NR14_REG=0x86;
}
void crypt(void){
 U x,y;
 DISPLAY_OFF;
 HIDE_SPRITES;
 fill_bkg_rect(0,0,20,18,0);
 for(y=1;y<=16;y++) for(x=0;x<20;x++){
  if(y==1||y==16||!x||x==19)
   cell(x,y,(x==2||x==17||y==8||y==9)?67:66,1);
  else cell(x,y,64+((x*7+y*3)%11==0),style);
 }
 DISPLAY_ON;
}
U id;
void spr(I x,I y,U t,U p){
 if(id>=40)return;
 set_sprite_tile(id,t);set_sprite_prop(id,p);move_sprite(id++,x+4,y+12);
}
void big(U x,U y,U t,U p){
 spr(x-4,y-4,t,p);spr(x+4,y-4,t+1,p);
 spr(x-4,y+4,t+2,p);spr(x+4,y+4,t+3,p);
}
void finish(void){
 while(id<40)move_sprite(id++,0,0);
 SHOW_SPRITES;
}
typedef struct { U x,y,hp,kind,hurt,wait; I dx,dy; } Mob;
Mob m[6],shots[6];
U x,y,bx,by,angle,plant,cool,blast,inv,combo,streak,echo,reach,force,frost,vamp,swift;
U trap,tx,ty;
U cx[9],cy[9],fx,fy,spark,beat,alive;
I dir(int n){return n<0?-1:n>0;}
U gap(U a,U b){return a>b?a-b:b-a;}
U dist(U a,U b,U c,U d){
 U h=gap(a,c),v=gap(b,d);return h>v?h+v/2:v+h/2;
}
U clip(int a,U lo,U hi){return a<lo?lo:a>hi?hi:a;}
const I arc[]={24,23,22,20,17,13,9,5,0,-5,-9,-13,-17,-20,-22,-23,-24,-23,-22,-20,-17,-13,-9,-5,0,5,9,13,17,20,22,23};
void hud(void){
 U i;
 for(i=0;i<6;i++)cell(i,0,i<life?69:68,3);
 say(7,0,"CRYPT",4);cell(12,0,27+room,1);
 num(16,0,score,1);
}
void hint(void){
 if(plant)say(0,17,"SWEEP   B RING BURST",2);
 else if(cool)say(0,17,"RECHARGING          ",3);
 else say(0,17,"A SWING      B PLANT",1);
}
void spawn(void){
 U i,n=room==6?(wave?3:4):2+room/2+wave;
 for(i=0;i<6;i++){
  Mob *e=m+i;
  shots[i].hp=0;
  e->hp=0;
  if(i>=n)continue;
  e->x=(i&1)?143:17;e->y=24+(i/2)*45; if((seed&32)&&room>1)e->y=144-e->y;
  if(dist(x,y,e->x,e->y)<46)e->x=160-e->x;
  e->kind=0;
  if(room>1&&i==1)e->kind=1;
  if(room>=3&&i==2)e->kind=2;
  if(room>=4&&i>2)e->kind=(rnd()>>5)%3;
  if(room==6&&wave&&!i){e->kind=3;e->x=80;e->y=y>72?30:114;}
  e->hp=e->kind==3?36:e->kind==1?4:e->kind==2?3:2+(room>=4);
  e->hp+=hard;
  e->hurt=0;e->wait=45+(rnd()>>2);e->dx=e->dy=0;
 }
 inv=hard?24:42;beat=0;
 cell(13,0,70,wave?1:0);cell(14,0,70,wave?1:0);
 if(room==6&&wave)say(0,17,"BREAK THE BONE KING ",3);
}
void enter(void){
 style=room%3==1?0:room%3==2?2:1;
 crypt();x=80;y=72;angle=0;wave=plant=cool=blast=spark=combo=streak=0;
 trap=55;state=1;age=0; hud();hint();spawn();ding(70);
}
void restart(void){
 seed+=tick;score=0;room=1;life=6;
 echo=reach=force=frost=vamp=swift=0;
 enter();
}
void move(void){
 I dx=!!(key&J_RIGHT)-!!(key&J_LEFT),dy=!!(key&J_DOWN)-!!(key&J_UP);
 U speed=(key&J_A)&&!plant&&!swift?1:2;
 U u=clip(x+dx*speed,15,145),v=clip(y+dy*speed,23,121),i;
 if(!plant||dist(u,v,bx,by)<82){x=u;y=v;}
 else if(dist(u,y,bx,by)<82)x=u;
 else if(dist(x,v,bx,by)<82)y=v;
 if(blast&&!--blast){plant=0;cool=50;hint();}
 if(cool&&!--cool)hint();
 if(!plant){
  I a,b;
  if(key&J_A)angle=(angle+1+swift)&31;
  else if(dx||dy)angle=dx>0?dy>0?4:dy<0?28:0:dx<0?dy>0?12:dy<0?20:16:dy>0?8:24;
  a=arc[angle];b=arc[(angle+24)&31];
  if(reach){a+=a/2;b+=b/2;}
  bx=clip(x+a,9,151);by=clip(y+b,17,127);
 }
 if((tap&J_B)&&!cool&&!blast){
  if(plant){blast=6;crash(0x53);ding(240);inv=inv>12?inv:12;}
  else{plant=1;ding(20);hint();}
 }
 for(i=0;i<9;i++){
  cx[i]=x+(((int)bx-x)*i>>3);
  cy[i]=y+(((int)by-y)*i>>3);
 }
}
void damage(void){
 if(inv)return;
 inv=hard?45:80;life--;combo=streak=0;crash(0x65);hud();
}
void fire(Mob *e,I dx,I dy){
 U i;
 for(i=0;i<6;i++)if(!shots[i].hp){
  Mob *s=shots+i;
  s->x=e->x;s->y=e->y;s->dx=dx;s->dy=dy;s->hp=110;break;
 }
}
void update(Mob *e){
 U boss=e->kind==3,d=dist(x,y,e->x,e->y),i,hit=0;
 I a=dir((int)x-e->x),b=dir((int)y-e->y);
 if(e->hurt)e->hurt--;
 if(!e->hurt||blast==6){
  if(dist(bx,by,e->x,e->y)<(blast?41:boss?19:14))hit=blast?6:2;
  if(plant||(key&J_A))for(i=1;i<8&&!hit;i++)
    if(dist(cx[i],cy[i],e->x,e->y)<(blast?23:boss?13:8))hit=blast?5:1;
  if(echo&&!plant&&(key&J_A)&&dist(2*x-bx,2*y-by,e->x,e->y)<12)hit=2;
  if(hit){
   if(boss){say(0,17,"KING   ",3);num(7,17,e->hp>hit+force?e->hp-hit-force:0,1);say(10,17,"          ",1);}
   hit+=force;
   e->hurt=frost?23:14;
   fx=e->x;fy=e->y;spark=8;
   if(hit>=e->hp){
    e->hp=0;if(combo<5)combo++;streak=92;
    score+=combo*(plant?5:3); if(vamp&&combo==4&&life<6)life++;
    if(score>999)score=999;
    hud();tone(55+combo*32,0xc3);crash(0x23);return;
   }
   e->hp-=hit;
   if(!boss){e->x=clip(e->x-a*11,13,147);e->y=clip(e->y-b*11,21,123);}
   tone(68,0x92);
  }
 }
 alive++;
 if(e->hurt>(frost?6:10)&&!boss)return;
 if(e->wait)e->wait--;
 if(e->kind==1){
  if(e->wait==22){e->dx=a;e->dy=b;tone(190,0x61);}
  if(!e->wait)e->wait=104;
  if(e->wait<13){a=e->dx*3;b=e->dy*3;}
  else if(e->wait<=22||tick%3)a=b=0;
 }else if(e->kind>=2){
  if(!e->wait){
   if(boss){
    for(i=0;i<8;i+=2){
     U r=i*4+(beat&1?4:0);
     fire(e,dir(arc[r]),dir(arc[(r+24)&31]));
    }
    beat++;e->wait=e->hp<17?38:58;
   }else {
    fire(e,a*(gap(x,e->x)*2<gap(y,e->y)?0:gap(x,e->x)>gap(y,e->y)?2:1),
           b*(gap(y,e->y)*2<gap(x,e->x)?0:gap(y,e->y)>=gap(x,e->x)?2:1));
    e->wait=87;
   }
   tone(22,0x83);
  }
  if(boss){if(tick&1)a=b=0;}
  else if(tick%3||d<54)a=b=0;
 }else if((tick&1)&&room<5)a=b=0;
 e->x=clip(e->x+a,14,146);e->y=clip(e->y+b,22,122);
 if(!e->hurt&&d<(boss?13:9))damage();
}
// The executioner's mark fixes its position before it strikes.
void mark(void){
 U a,b;
 trap--;
 if(trap==28){
  tx=clip(x>>3,2,17);ty=clip(y>>3,3,14);
  tone(225,0x93);
 }
 if(trap>28)return;
 if(trap==28||trap==14||trap==6||!trap){
  for(a=tx-1;a<=tx+1;a++)for(b=ty-1;b<=ty+1;b++)
   cell(a,b,!trap?64:trap==6?79:70,!trap?style:trap==28?1:3);
 }
 if(trap==6){
  crash(0x43);
  if(gap(tx*8+4,x)<16&&gap(ty*8+4,y)<16)damage();
 }
 if(!trap)trap=98-room*7-hard*20;
}
void fight(void){
 U i;
 if(inv)inv--;
 if(spark)spark--;
 if(streak&&!--streak)combo=0;
 move();mark();alive=0;
 for(i=0;i<6;i++){
  Mob *s=shots+i;
  if(m[i].hp)update(m+i);
  if(!s->hp)continue;
  s->x+=s->dx;s->y+=s->dy;s->hp--;
  if(s->x<9||s->x>151||s->y<17||s->y>127||blast||dist(s->x,s->y,bx,by)<10)s->hp=0;
  else if(dist(x,y,s->x,s->y)<8){damage();s->hp=0;}
 }
 id=0;
 big(x,y,17,inv&&(tick&4)?4:0);
 for(i=0;i<6;i++){
  Mob *e=m+i;
  if(e->hp){
   U p=e->hurt>10?4:e->kind==2?3:e->kind==1?5:2;
   if(e->kind==3)big(e->x,e->y,25,p);
   else spr(e->x,e->y+(tick>>3&1),12-e->kind,p);
   if(e->kind&&e->wait<22&&id<18)spr(e->x,e->y-8,15,1);
  }
  if(shots[i].hp)spr(shots[i].x,shots[i].y,14,5);
 }
 big(bx,by,21,blast?4:plant?6:1);
 if(echo&&!plant&&(key&J_A))spr(2*x-bx,2*y-by,9,0);
 for(i=2;i<8;i+=plant?1:2)spr(cx[i],cy[i],blast?15:16,plant?0:1);
 if(spark&&id<38){spr(fx+8-spark,fy-8+spark,15,1);spr(fx-8+spark,fy+8-spark,15,0);}
 finish();
 if(inv>69)scroll_bkg(tick&1?1:-1,0);else move_bkg(0,0);
}
const char *const gifts[]={"TWIN MOON","LONG ARM","IRON CORE","COLD SNAP","BLOOD RITE","QUICKSTEP","MEND"};
const char *const lore[]={"SECOND ORBIT","WIDER SWING","PLUS 1 POWER","STUN FOES","HEAL ON 4 CHAIN","FASTER SPIN","HEAL 3"};
U used[7],left,right;
U roll(U ban){
 U v=(rnd()>>4)%7;
 while(v==ban||used[v])v=(v+1)%7;
 return v;
}
void choose(void){
 left=roll(9);right=roll(left);
 crypt();hud();
 say(3,3,"TAKE ONE RELIC",4);
 say(2,6,"A",1);say(4,6,gifts[left],1);say(4,7,lore[left],0);
 say(2,10,"B",2);say(4,10,gifts[right],2);say(4,11,lore[right],0);
 say(3,14,"PLUS 1 HEART",3);
 say(1,17,"CHAIN 5   SWING 3",1);
 state=2; age=0;ding(220);
}
void grant(U v){
 if(v<6)used[v]=1;
 switch(v){
 case 0:echo=1;break;
 case 1:reach=1;break;
 case 2:force=1;break;
 case 3:frost=1;break;
 case 4:vamp=1;break;
 case 5:swift=1;break;
 default:life+=3;
 }
 life=clip(life+1,1,6);room++;enter();
}
void over(void){
 crypt();state=3;age=0;
 if(score>best)best=score;
 if(life){say(3,5,"DAWN RETURNS",1);ding(250);}
 else{say(4,5,"BELL BROKEN",3);crash(0x71);}
 say(4,7,"CRYPT",4);cell(11,7,27+room,1);
 say(4,9,"SCORE",4);num(11,9,score,1);
 say(4,10,"BEST",4);num(11,10,best,2);
 say(3,14,"START TO RETRY",0);
 say(2,17,hard?"HARD MODE ACTIVE":"SELECT HARD MODE",hard?1:3);
}
void main(void){
 U i;
 DISPLAY_OFF;
 NR52_REG=128;NR50_REG=119;NR51_REG=255;
 set_bkg_palette(0,5,bg);set_sprite_palette(0,7,obj);
 art();SHOW_BKG;
 crypt();
 say(5,4,"BELLGRAVE",1);
 say(2,6,"CLEAR SIX CRYPTS",4);
 say(2,8,"HOLD A TO SWING",0);
 say(2,9,"B PLANT AND DRAG",2);
 say(2,10,"B AGAIN TO BURST",2);
 say(2,12,"DODGE RED MARKS",3);
 say(5,14,"PRESS START",1);
 say(2,17,"SELECT HARD MODE",3);
 while(1){
  frame();
  if(state==0||state==3){
   if(tap&J_SELECT){
    hard=!hard;tone(hard?190:65,0xa2);
    say(2,17,hard?"HARD MODE ACTIVE":"SELECT HARD MODE",hard?1:3);
   }
   if(!state){
    id=0;big(79,20+arc[(tick>>2)&31]/9,21,1);finish();
   }
   if((tap&(J_START|J_A))&&age>12){
    for(i=0;i<7;i++)used[i]=0;
    restart();
   }
  }else if(state==1){
   if(tap&J_START){
    state=4;HIDE_SPRITES;
    say(0,17,"PAUSED  CHAIN BONUS ",4);continue;
   }
   fight();
   if(!life)over();
   else if(!alive){
    if(!wave){wave=1;spawn();ding(145);}
    else if(room==6)over();
    else choose();
   }
  }else if(state==2){
   if(age>14&&(tap&(J_A|J_B)))grant(tap&J_A?left:right);
  }else if(tap&J_START){state=1;hint();}
 }
}
