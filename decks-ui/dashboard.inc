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
 R status{140,400,760,140};
 d.glow(status,44,30,C::rgb(0x9e22ee,0.5f));
 d.bordered_rect(status,44,C::rgb(0x211035),3,C::rgb(0xa83df1));
 d.circle(220,470,19,C::rgb(0xf4b34b));
 txt("Servidor Inativo",270,490,60,C::rgb(0xf4b34b));
 txt("Integracao com o Deck's pendente",175,610,37,C::rgb(0xc9bcd8));
 // Load original artwork once, on the rendering thread.
 static std::uint32_t deck_art = 0;
 static bool deck_art_attempted = false;
 if (!deck_art_attempted) {
   deck_art_attempted = true;
   std::string bytes;
   orbit::image::Pixels pixels;
   if (hui::save::read_file(std::string(kAssets) + "/decks-background.webp", &bytes, 16 * 1024 * 1024) &&
       orbit::image::decode(bytes, 1920, 1080, &pixels))
       deck_art = textures.create(pixels);
 }
 if (deck_art) d.image(deck_art, R{940,165,980,780}, R{0.18f,0.0f,0.64f,1.0f}, C::rgb(0xffffff));
}else{
 txt(tabs[deck_tab],145,270,60,C::rgb(0xffffff));
 txt(deck_tab==1?"Servidor ainda nao integrado":deck_tab==2?"Configuracoes indisponiveis nesta previa":"Deck's - previa visual v1.0",145,370,36,C::rgb(0xc9bcd8));
}
txt("D-pad: navegar entre menus",75,1040,28,C::rgb(0xffffff));
