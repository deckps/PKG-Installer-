// SPDX-License-Identifier: GPL-3.0-or-later
// Deck's experimental dashboard using the Orbit rendering kit.
static int deck_tab = 0;
if (input.nav == Direction::left) deck_tab = (deck_tab + 3) % 4;
if (input.nav == Direction::right) deck_tab = (deck_tab + 1) % 4;
auto &d = frame.scene;
using C = hui::gfx::Color;
using R = hui::gfx::Rect;
auto txt = [&](const char *s,float x,float y,float size,C c) {
    orbit::ui::text(d,type.semibold,s,x,y,size,c);
};
d.gradient_rect({0,0,1920,1080},0,C::rgb(0x170b25),C::rgb(0x090510));
d.glow({850,420,720,390},180,230,C::rgb(0x6900c9,0.24f));
d.line(40,108,1880,108,2,C::rgb(0x9a39e8));
d.line(40,978,1880,978,2,C::rgb(0x9a39e8));
txt("PKG Installer",105,72,43,C::rgb(0xffffff));
d.bordered_rect({455,30,100,49},10,C::rgb(0x170b25),2,C::rgb(0x69527c));
txt("v1.0",473,64,27,C::rgb(0xffffff));
const char *tabs[]={"Inicio","Conexao","Configuracoes","Sobre"};
const float xs[]={680,910,1180,1570};
const float ws[]={210,240,345,200};
for(int i=0;i<4;++i){
 R r{xs[i],20,ws[i],72};
 if(i==deck_tab){d.glow(r,36,20,C::rgb(0xa000ff,0.55f));d.gradient_rect(r,36,C::rgb(0x5900a5),C::rgb(0xa719e9));}
 orbit::ui::text(d,type.semibold,tabs[i],r.cx(),66,35,C::rgb(0xffffff),orbit::ui::Align::center);
}
if(deck_tab==0){
 R status{140,400,840,140};
 d.glow(status,44,30,C::rgb(0x9e22ee,0.5f));
 d.bordered_rect(status,44,C::rgb(0x211035),3,C::rgb(0xa83df1));
 d.circle(220,470,19,C::rgb(0xf4b34b));
 txt("Servidor Inativo",270,490,60,C::rgb(0xf4b34b));
 txt("Integracao com o Deck's pendente",175,610,37,C::rgb(0xc9bcd8));
 const float top[]={1130,320,1510,225,1740,340,1370,435};
 const float left[]={1130,320,1370,435,1370,790,1130,665};
 const float front[]={1370,435,1740,340,1740,690,1370,790};
 d.polygon(top,4,C::rgb(0x9e35e9));d.polygon(left,4,C::rgb(0x50118c));d.polygon(front,4,C::rgb(0x7214b9));
 d.line(1540,470,1540,625,38,C::rgb(0xffffff));
 d.line(1470,570,1540,635,32,C::rgb(0xffffff));
 d.line(1610,550,1540,635,32,C::rgb(0xffffff));
 d.line(1460,690,1640,645,24,C::rgb(0xffffff));
}else{
 txt(tabs[deck_tab],145,270,60,C::rgb(0xffffff));
 txt(deck_tab==1?"Servidor ainda nao integrado":deck_tab==2?"Configuracoes indisponiveis nesta previa":"Deck's - previa visual v1.0",145,370,36,C::rgb(0xc9bcd8));
}
txt("D-pad: navegar entre menus",75,1040,28,C::rgb(0xffffff));
