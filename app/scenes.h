/* SPDX-License-Identifier: MPL-2.0
 * Stillwave original animated scenes. Half-resolution pixel artwork, rendered live.
 * 120 x 72 art coordinates, doubled to the FM-1 display. No external media. */
#define PIX(x,y,w,h,c) cv_rect((x)*2,(y)*2,(w)*2,(h)*2,(c))
#define PC(r,g,b) RGB(r,g,b)
static uint32_t swrand(uint32_t a) {
    a ^= a >> 16; a *= 0x7feb352du; a ^= a >> 15; a *= 0x846ca68bu; return a ^ (a >> 16);
}
static void swline(int x,int y,int x2,int y2,uint16_t c) {
    cv_line(x*2,y*2,x2*2,y2*2,c);
    cv_line(x*2+1,y*2,x2*2+1,y2*2,c);
}
static void swdisk(int x,int y,int r,uint16_t c) {
    int i,j; for(j=-r;j<=r;j++) { for(i=-r;i<=r;i++) if(i*i+j*j<=r*r) break; PIX(x+i,y+j,1-2*i,1,c); }
}
static void swsky(uint16_t a,uint16_t b,int h) {
    int y; for(y=0;y<h;y++) PIX(0,y,120,1,mix(a,b,y*16/h));
}
static void swstars(uint32_t f,uint16_t c) {
    int i; for(i=0;i<34;i++){uint32_t r=swrand(719u+i*17u);int x=r%120,y=(r>>8)%42;
        PIX(x,y,1,1,mix(c,K_BG,((i+f/5)%8==0)?1:8));
        if(i%13==0&&((f/4+i)%4==0)){PIX(x-1,y,3,1,c);PIX(x,y-1,1,3,c);}
    }
}
static void swridge(int base,int height,uint32_t seed,uint16_t color) {
    int x,px=0,py=base;
    for(x=0;x<144;x+=12) {
        int y=base-(int)(swrand(seed+(uint32_t)x)%((uint32_t)height+1u)),j;
        if(x) for(j=0;j<12;j++){int yy=py+(y-py)*j/12;PIX(px+j,yy,1,72-yy,color);}
        px=x;py=y;
    }
}
static void swpine(int x,int y,int h,uint16_t c) {
    int j; for(j=0;j<h;j++) {int w=1+j/3;PIX(x-w/2,y-h+j,w,1,c);}
    PIX(x-1,y,2,4,c);
}
static void swwater(uint32_t f,int y,uint16_t dark,uint16_t light) {
    int i; PIX(0,y,120,72-y,dark);
    for(i=0;i<42;i++){uint32_t r=swrand(991u+i*37u);int yy=y+(r%((uint32_t)(72-y)));int xx=((r>>8)+f/(1+((r>>20)%4)))%132-12;
        PIX(xx,yy,2+(int)((r>>18)%12),1,mix(dark,light,4+(int)((r>>25)%12)));
    }
}
static void swcity(uint32_t f,int theme) {
    int i,j,x=0;
    uint16_t sky=theme==1?PC(30,18,56):theme==2?PC(62,49,78):PC(10,24,48);
    uint16_t horizon=theme==1?PC(137,64,117):theme==2?PC(230,121,110):PC(44,73,102);
    swsky(sky,horizon,57); swstars(f,PC(245,183,174));
    swdisk(92,17,10,theme==2?PC(255,174,111):PC(240,212,173));
    for(i=0;i<14;i++){uint32_t r=swrand(20u+i*31u); int w=6+(r%9),h=12+(r>>12)%28;
        uint16_t c=mix(PC(15,18,33),sky,5+(i%4)*2);PIX(x,57-h,w,h,c);
        for(j=0;j<h-4;j+=4){int k;for(k=2;k<w-1;k+=3) if((swrand(r+j*17+k)+(f/22))%5<2)PIX(x+k,59-h+j,1,2,theme==1?PC(248,131,194):PC(216,167,120));}
        if(i%5==0){PIX(x+w/2,53-h,1,4,c);PIX(x+w/2,52-h,1,1,PC(253,106,104));}
        x+=w+1;
    }
    PIX(0,57,120,15,PC(12,20,31));
    if(theme==1){PIX(0,59,120,2,PC(49,37,79));for(i=0;i<14;i++) PIX((i*11+f*2)%140-20,66+i%3,4,1,PC(190,79,151));}
    else {PIX(0,60,120,2,PC(48,52,67)); for(i=0;i<7;i++)PIX((i*22+f)%140-20,66,5,1,PC(185,124,85));}
}
static void swrain(uint32_t f,int snow) {
    int i;for(i=0;i<55;i++){uint32_t r=swrand(571u+i*59u);int x=((r>>7)+(snow?f/4:f/2))%126-3,y=(r+f*(snow?1:3))%77-5;
        if(snow)PIX(x,y,1+(i%7==0),1+(i%7==0),PC(213,234,247));
        else swline(x,y,x-2,y+5,mix(PC(96,156,196),PC(28,45,67),i%9));
    }
}
static void swwindow(uint32_t f,int rainy,int bus) {
    int x,y;
    if(bus){swcity(f,0);}
    else if(rainy){swsky(PC(26,43,69),PC(81,119,145),72);swridge(60,25,9,PC(44,73,90));swridge(67,17,22,PC(30,54,68));swrain(f,0);}
    else {swcity(f,2);}
    /* warm interior frame, reflection lines, ledge */
    uint16_t wall=bus?PC(37,39,53):PC(45,36,49),edge=bus?PC(81,79,95):PC(118,81,66);
    PIX(0,0,120,4,wall);PIX(0,0,4,72,wall);PIX(116,0,4,72,wall);PIX(58,3,4,55,wall);PIX(4,51,112,4,wall);
    PIX(4,4,1,47,edge);PIX(62,4,1,47,edge);PIX(0,55,120,17,wall);PIX(0,56,120,2,edge);
    if(bus){PIX(6,61,108,11,PC(58,40,62));PIX(16,61,2,11,PC(102,70,84));PIX(102,61,2,11,PC(102,70,84));}
    else {for(x=8;x<110;x+=19) {y=59+(x%3);PIX(x,y,9,1,mix(edge,wall,7));}
      PIX(17,47,13,9,PC(200,143,109));PIX(19,43,9,4,PC(92,62,66));PIX(30,49,3,4,PC(200,143,109));
      for(x=0;x<3;x++) {y=(int)((f+x*7)%15);PIX(21+x%2+(y/5)%2,40-y,2,2,mix(PC(232,218,201),wall,y));}
    }
}
static void swdesk(uint32_t f,int cafe) {
    int i;uint16_t wall=cafe?PC(67,42,46):PC(35,33,54),wood=PC(126,77,61);
    swsky(wall,PC(92,63,66),72);
    /* wall window and warm lamp */
    PIX(7,5,59,41,PC(37,28,39));PIX(9,7,55,37,PC(35,59,81));swdisk(49,17,8,PC(251,199,133));
    for(i=0;i<8;i++){int h=8+swrand(i+3)%15;PIX(9+i*7,44-h,6,h,PC(24,43,60));}
    PIX(36,7,2,37,PC(54,36,42));PIX(9,27,55,2,PC(54,36,42));
    swdisk(91,34,23,mix(PC(199,127,69),wall,7));swdisk(91,34,15,mix(PC(235,169,84),wall,7));
    PIX(0,49,120,23,wood);PIX(0,49,120,2,PC(197,128,81));PIX(90,20,2,30,PC(61,43,45));PIX(83,47,16,2,PC(66,45,48));
    for(i=0;i<10;i++)PIX(81-i/2,13+i,20+i,1,PC(244,175,98));
    if(cafe){PIX(21,53,26,12,PC(72,46,46));PIX(25,55,18,8,PC(212,158,115));PIX(48,55,7,6,PC(196,137,99));PIX(50,56,3,3,wood);}
    else{PIX(14,51,40,15,PC(61,46,49));PIX(16,51,18,12,PC(242,211,167));PIX(35,51,17,12,PC(229,188,148));PIX(34,52,1,12,PC(142,101,82));for(i=54;i<62;i+=2){PIX(19,i,12,1,PC(183,143,115));PIX(38,i,11,1,PC(180,136,109));}}
    PIX(63,54,11,9,PC(231,184,133));PIX(74,55,3,5,PC(231,184,133));
    for(i=0;i<3;i++){int y=(f+i*6)%19;PIX(67+(y/5)%3,52-y,2,2,mix(PC(236,219,190),wall,y*16/19));}
}
static void swmount(uint32_t f,int snow) {
    uint16_t a=snow?PC(47,70,115):PC(104,152,156),b=snow?PC(196,188,218):PC(245,206,143);
    swsky(a,b,72);swdisk(89,18,9,snow?PC(237,225,213):PC(255,235,155));
    swridge(50,30,17,snow?PC(100,116,156):PC(113,148,136));swridge(59,25,29,snow?PC(148,167,188):PC(71,119,107));
    swridge(66,15,17,snow?PC(212,229,233):PC(51,99,79));PIX(0,68,120,4,snow?PC(174,204,218):PC(43,84,67));
    {int i;for(i=0;i<11;i++){uint32_t r=swrand(i+73);swpine(r%120,66+(r>>11)%6,8+(r>>18)%18,snow?PC(55,81,107):PC(32,75,63));}}
    if(snow)swrain(f,1);
    else {int i;for(i=0;i<12;i++){int x=(swrand(90u+i*33)+f/2)%120,y=50+(int)(swrand(i+1)%19);PIX(x,y,1,1,PC(247,214,111));}}
}
static void swlibrary(uint32_t f) {
    int r,i,x;swsky(PC(52,37,48),PC(115,73,58),72);
    for(r=0;r<3;r++){x=6;for(i=0;i<20&&x<113;i++){uint32_t a=swrand(r*71u+i*17u);int w=3+a%7,h=7+(a>>8)%10;
        if(x+w>115)break;
        PIX(x,22+r*22-h,w,h,mix(PC(178,104,79),PC(71,111,111),(a>>16)%16));PIX(x,24+r*22-h,w,1,PC(220,163,106));x+=w+1;}
        PIX(3,22+r*22,114,3,PC(80,47,45));PIX(3,22+r*22,114,1,PC(171,104,63));}
    PIX(0,0,4,72,PC(67,42,44));PIX(116,0,4,72,PC(67,42,44));
    for(i=0;i<9;i++){int x=(swrand(i+108)+f/5)%120,y=(swrand(i+14)>>7)%72;PIX(x,y,1,1,PC(246,211,138));}
}
static void swtape(uint32_t f,int vinyl) {
    int i;uint16_t bg=PC(49,39,46);
    swsky(bg,PC(117,70,66),72);PIX(5,6,110,60,PC(119,81,76));PIX(7,8,106,56,PC(66,48,58));PIX(9,10,102,2,PC(189,136,106));
    if(vinyl){swdisk(51,36,25,PC(24,24,35));swdisk(51,36,21,PC(40,36,47));swdisk(51,36,19,PC(24,24,35));swdisk(51,36,13,PC(39,37,44));swdisk(51,36,8,PC(223,144,98));swdisk(51,36,2,PC(243,213,167));
        {static const int8_t X[12]={0,3,5,6,5,3,0,-3,-5,-6,-5,-3},Y[12]={-6,-5,-3,0,3,5,6,5,3,0,-3,-5};PIX(51+X[f%12],36+Y[f%12],2,1,PC(82,54,58));}
        swdisk(94,16,5,PC(187,168,153));swline(94,16,89,41,PC(210,189,169));swline(89,41,77,48,PC(210,189,169));PIX(75,48,5,3,PC(232,162,110));}
    else {PIX(14,14,92,44,PC(203,163,126));PIX(20,20,80,27,PC(102,61,61));PIX(29,25,62,16,PC(43,36,49));for(i=0;i<2;i++){int x=41+i*38;swdisk(x,33,7,PC(212,170,128));swdisk(x,33,4,PC(49,39,46));swline(x,33,x+((f%4<2)?3:-3),33+((f%4==0||f%4==3)?3:-3),PC(212,170,128));}PIX(45,49,30,4,PC(90,60,59));}
    for(i=0;i<4;i++)PIX(16+i*29,62,1,1,PC(227,178,134));
}
static void swtea(uint32_t f,int cat) {
    int i;swsky(PC(29,29,51),PC(105,62,79),72);swdisk(96,18,10,PC(238,199,159));swdisk(100,15,9,PC(47,37,61));swstars(f,PC(243,189,162));swridge(53,15,43,PC(52,43,67));PIX(0,55,120,17,PC(101,63,65));PIX(0,55,120,2,PC(170,105,77));
    if(cat){swdisk(65,50,20,PC(185,122,97));swdisk(43,48,12,PC(211,149,108));swline(33,45,34,32,PC(211,149,108));swline(34,32,42,42,PC(211,149,108));swline(47,40,54,33,PC(211,149,108));swline(54,33,55,46,PC(211,149,108));PIX(38,49,4,1,PC(67,43,55));PIX(46,49,4,1,PC(67,43,55));PIX(43,53,1,1,PC(125,64,76));swdisk(78,54,10,PC(164,93,85));PIX(69,57,20,3,PC(164,93,85));PIX(72,62,16,2,PC(121,72,71));if(f%32<18){PIX(27,36,5,1,PC(240,198,155));PIX(31,32,1,4,PC(240,198,155));}}
    else{PIX(31,57,58,4,PC(190,137,120));PIX(37,36,44,20,PC(222,171,143));PIX(40,56,38,3,PC(222,171,143));PIX(81,40,11,12,PC(222,171,143));PIX(83,43,6,6,PC(105,62,79));PIX(39,36,40,3,PC(106,61,57));for(i=0;i<4;i++){int y=(f+i*6)%25;PIX(55+i%2*5+(y/4)%3,33-y,2,3,mix(PC(247,220,199),PC(61,44,67),y*16/25));}}
}
static void swgold(uint32_t f) {
    int i;swsky(PC(64,64,112),PC(237,144,107),44);swdisk(61,32,15,PC(255,208,131));PIX(0,45,120,1,PC(254,182,120));swwater(f,46,PC(54,78,103),PC(213,135,115));
    for(i=0;i<14;i++){int w=4+(i*3)%25;PIX(60-w/2+(int)((f+i)%3)-1,46+i, w,1,mix(PC(245,178,115),PC(54,78,103),i));}
    for(i=0;i<4;i++){int x=(i*29+f/3)%130-5,y=15+i*3;swline(x-3,y,x,y+2,PC(62,52,79));swline(x,y+2,x+3,y,PC(62,52,79));}
    swridge(72,10,91,PC(32,43,62));
}
static void still_scene(int s,uint32_t f) {
    switch(s){
      case 0: swdesk(f,0); break;
      case 1: swwindow(f,1,0); break;
      case 2: swdesk(f,1); break;
      case 3: swwindow(f,0,1); break;
      case 4: swmount(f,0); break;
      case 5: swtape(f,1); break;
      case 6: swcity(f,1); break;
      case 7: swmount(f,1); break;
      case 8: swlibrary(f); break;
      case 9: swtea(f,0); break;
      case 10: swtape(f,0); break;
      case 11: swtea(f,1); break;
      case 12: swgold(f); break;
      default: swcity(f,2); PIX(0,65,120,2,PC(93,77,104));PIX(8,64,2,8,PC(93,77,104));PIX(110,64,2,8,PC(93,77,104));break;
    }
}
#undef PIX
#undef PC
