// SPDX-License-Identifier: GPL-3.0-or-later
static bool settings = false;
static int selected = 0;
if(input.nav == Direction::right) settings = true;
if(input.nav == Direction::left) settings = false;
if(settings && input.nav == Direction::up) selected = (selected+3)%4;
if(settings && input.nav == Direction::down) selected = (selected+1)%4;
auto &d = frame.scene;
using C = hui::gfx::Color;
using R = hui::gfx::Rect;
auto txt = [&](const char *s,float x,float y,float size,C c) {
 orbit::ui::text(d,type.semibold,s,x,y,size,c,orbit::ui::Align::center);
};
d.gradient_rect({0,0,1920,1080},0,C::rgb(0x08030e),C::rgb(0x000000));
d.glow({-600,-360,1400,480},240,120,C::rgb(0x8200d9,0.55f));
d.glow({1220,960,1400,480},240,120,C::rgb(0x8200d9,0.55f));
d.glow({650,340,620,90},45,110,C::rgb(0x8700d9,0.55f));
const auto white=C::rgb(0xffffff);
const auto purple=C::rgb(0xb52aff);
d.circle(942,1000,8,settings?C::rgb(0x55505e):purple);
d.circle(978,1000,8,settings?purple:C::rgb(0x55505e));
txt(settings?"< Inicio":"Configuracoes >",960,960,25,C::rgb(0xbcb4c8));
if(!settings){
 const float left[]={830,300,960,370,960,485,830,415};
 const float right[]={960,370,1090,300,1090,415,960,485};
 d.polygon(left,4,white); d.polygon(right,4,white);
 const float li[]={842,322,948,382,948,464,842,404};
 const float ri[]={972,382,1078,322,1078,404,972,464};
 d.polygon(li,4,C::rgb(0x08030e));d.polygon(ri,4,C::rgb(0x08030e));
 const float flap1[]={830,300,960,370,900,405,770,335};
 const float flap2[]={960,370,1090,300,1150,335,1020,405};
 d.polygon(flap1,4,white);d.polygon(flap2,4,white);
 d.line(960,185,960,300,55,purple);
 const float arrow[]={885,270,1035,270,960,350};
 d.polygon(arrow,3,purple);
 txt("PKG",780,605,100,white);
 txt("Installer",1090,605,100,purple);
 d.bordered_rect({480,665,960,100},25,C::rgb(0x08030e),3,purple);
 txt("IP: --",730,730,44,white);
 d.line(960,685,960,745,3,purple);
 txt("Porta: --",1190,730,44,white);
 d.circle(740,830,15,C::rgb(0xf4b34b));
 txt("Servidor inativo",1000,846,40,white);
}else{
 txt("Configurações",960,165,68,white);
 const char* labels[]={"Inicialização automática","Reiniciar servidor","Diagnóstico de conexão","Sobre"};
 const char* descriptions[]={"Iniciar ao abrir o PKG","Reiniciar em caso de falha","Verificar IP, porta e servidor","PKG Installer - v1.0"};
 for(int n=0;n<4;++n){
  float y=235+n*158;
  R panel{390,y,1140,138};
  d.bordered_rect(panel,22,C::rgb(0x160d21),n==selected?3:1,n==selected?purple:C::rgb(0x393044));
  orbit::ui::text(d,type.semibold,labels[n],440,y+51,38,white);
  orbit::ui::text(d,type.semibold,descriptions[n],440,y+98,27,C::rgb(0xbcb4c8));
  txt(n==3?"v1.0":"Pendente",1370,y+79,28,C::rgb(0xbcb4c8));
 }
 txt("Servidor ainda não integrado",960,900,26,C::rgb(0xbcb4c8));
}
