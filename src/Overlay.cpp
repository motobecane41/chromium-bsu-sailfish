#include "MainSDL.h"
#include "Global.h"
#include "HeroAircraft.h"
#include "Config.h"
#include "HiScore.h"
#include "PowerUps.h"
#include "ExitButton.h"
#include "TouchUI.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <GL/gl.h>

namespace TouchUI {
static int pickup=-1;
static int pickupFrame;
void recordPickup(int type) {
    pickup=type;
    pickupFrame=Global::gameFrame;
}
}

namespace {
using namespace TouchUI;
using Color = unsigned;
constexpr Color ink=0x081625, panel=0x10263d, cyan=0x62e3ed, white=0xf5fbff,
                muted=0xabc8df, red=0xff634e, gold=0xffbf6b;
void tint(Color rgb, float alpha=1) {
    glColor4f((rgb>>16)/255.f, ((rgb>>8)&255)/255.f, (rgb&255)/255.f, alpha);
}
void rect(Box box, Color rgb, float alpha=1) {
    tint(rgb,alpha);
    float l=box.x-box.w/2, r=l+box.w, t=box.y-box.h/2, b=t+box.h;
    glBegin(GL_QUADS);
    glVertex2f(l,t); glVertex2f(l,b); glVertex2f(r,b); glVertex2f(r,t);
    glEnd();
}
void label(const char *s,float x,float y,float size,Color rgb,float width=1) {
    auto font=Global::text;
    float advance=font->Advance(s);
    if (!advance) return;
    float k=std::min(size/18.f,width/advance);
    tint(rgb);
    glPushMatrix();
    glTranslatef(x-advance*k*.5f,y+8*k,0);
    glScalef(k,-k,1);
    font->Render(s);
    glPopMatrix();
}
void disc(float radius, Color rgb) {
    tint(rgb);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0,0);
    for (int i=0;i<=48;++i) {
        float a=i*6.2831853f/48;
        glVertex2f(radius*std::cos(a),radius*std::sin(a));
    }
    glEnd();
}
void control(float x,float y,float radius,int icon,bool held) {
    glPushMatrix();
    glTranslatef(x,y,0);
    const Color accent=arcade_accent(icon);
    disc(radius,accent);
    disc(radius*.93f,held?accent:icon==ARC_CLOSE?0x992d47:0x151e36);
    const float unit=radius/6;
    const auto rows=arcade_icon(icon);
    for(int j=0;j<7;j++) for(int i=0;i<7;i++)
        if(rows[j] & (64>>i))
            rect({(i-3)*unit,(j-3)*unit,unit,unit},held?ink:icon==ARC_CLOSE?white:accent);
    glPopMatrix();
}
void action(int id, int held, const char *name) {
    auto b=button(id);
    bool secondary=id==Menu;
    rect(b,held==id ? white : secondary ? panel : cyan);
    label(name,b.x,b.y,.037f,secondary && held!=id ? white : ink,b.w-.05f);
}
void menu(int held) {
    auto c=Config::instance();
    const char *names[]={"Niveau","Difficulté","Graphismes","Effets sonores","Musique","Sensibilité"};
    const char *skills[]={"Initiation","Novice","Facile","Normal","Expert","Intense","Brutal","Impossible"};
    const char *graphics[]={"Bas","Moyens","Hauts"};
    char values[6][40];
    std::snprintf(values[0],40,"%d / %d",Global::gameLevel,c->maxLevel());
    std::snprintf(values[1],40,"%s",skills[std::max(0,std::min(7,c->intSkill()-2))]);
    std::snprintf(values[2],40,"%s",graphics[std::max(0,std::min(2,c->gfxLevel()))]);
    std::snprintf(values[3],40,"%.0f %%",100*c->volSound());
    std::snprintf(values[4],40,"%.0f %%",100*c->volMusic());
    std::snprintf(values[5],40,"%.1f",100*c->movementSpeed());
    const bool low[]={Global::gameLevel<=1,c->intSkill()<=2,c->gfxLevel()<=0,
        c->volSound()<.001f,c->volMusic()<.001f,c->movementSpeed()<=.0101f};
    const bool high[]={Global::gameLevel>=c->maxLevel(),c->intSkill()>=9,c->gfxLevel()>=2,
        c->volSound()>.999f,c->volMusic()>.999f,c->movementSpeed()>=.0999f};
    action(Play,held,"JOUER");
    for(int row=0;row<6;++row) {
        auto b=button(2*row);
        float x=b.x+.265f;
        rect({x,b.y,.635f,b.h},ink,.94f);
        label(names[row],x,b.y-.025f,.022f,muted);
        label(values[row],x,b.y+.019f,.031f,white,.395f);
        for(int i=0;i<2;++i) {
            int id=2*row+i;
            auto cell=button(id);
            bool disabled=i ? high[row] : low[row];
            Color color=disabled ? 0x526372 : held==id ? ink : cyan;
            rect(cell,held==id && !disabled ? cyan : panel);
            rect({cell.x,cell.y,.034f,.005f},color);
            if(i) rect({cell.x,cell.y,.005f,.034f},color);
        }
    }
    char scores[128];
    auto hi=HiScore::getInstance();
    int skill=c->intSkill();
    std::snprintf(scores,sizeof scores,"RECORDS    %07d    %07d    %07d    %07d    %07d",
        int(hi->getScore(skill,0)),int(hi->getScore(skill,1)),int(hi->getScore(skill,2)),
        int(hi->getScore(skill,3)),int(hi->getScore(skill,4)));
    rect({0,.958f,1.31f,.059f},ink,.9f);
    label(scores,0,.958f,.021f,gold,1.26f);
}
void gauge(float x,float y,float w,float fraction,Color rgb) {
    rect({x,y,w,.014f},0x243b51);
    float fill=w*std::max(0.f,std::min(1.f,fraction));
    if (fill>0) rect({x+(fill-w)/2,y,fill,.014f},rgb);
}
void instruments(float aspect) {
    auto hero=Global::hero;
    float margin=(aspect-Config::instance()->screenA())/2;
    if (margin>=.16f) {
        float x=(aspect-margin)/2, w=std::min(.21f,margin*.8f);
        for(int side : {-1,1}) {
            rect({side*x,.5f,margin,1},ink);
            rect({side*(aspect/2-margin+.001f),.5f,.002f,1},panel);
        }
        char value[24];
        label("VIES EN STOCK",-x,.239f,.018f,muted,w);
        std::snprintf(value,sizeof value,"%d",std::max(0,hero->getLives()));
        label(value,-x,.308f,.054f,white);
        label("BOUCLIER",-x,.428f,.018f,muted,w);
        gauge(-x,.475f,w,hero->getShields()/HERO_SHIELDS,cyan);
        if(hero->getShields()>HERO_SHIELDS)
            gauge(-x,.502f,w,hero->getShields()/HERO_SHIELDS-1,gold);
        label("COQUE",-x,.573f,.018f,muted,w);
        gauge(-x,.62f,w,hero->getDamage()/HERO_DAMAGE,hero->getDamage()>-120 ? red : 0x70e2ae);
        if (pickup>=0 && pickup<PowerUps::NumPowerUps &&
            Global::gameFrame>=pickupFrame && Global::gameFrame-pickupFrame<100) {
            const char *names[]={"Bouclier","Super bouclier","Réparation","Munitions 1","Munitions 2","Munitions 3"};
            label("BONUS",-x,.726f,.018f,gold,w);
            label(names[pickup],-x,.785f,.028f,white,w);
        }
        label("MUNITIONS",x,.239f,.018f,muted,w);
        const Color colors[]={gold,0x52e6a3,0xab93ff};
        for(int i=0;i<3;++i) {
            float stock=std::max(0.f,hero->getAmmoStock(i));
            std::snprintf(value,sizeof value,"%.0f",stock);
            label(value,x,.31f+.122f*i,.031f,colors[i]);
            gauge(x,.353f+.122f*i,w,stock/AMMO_REFILL,colors[i]);
        }
        label("NIVEAU",x,.726f,.018f,muted,w);
        std::snprintf(value,sizeof value,"%02d",Global::gameLevel);
        label(value,x,.786f,.04f,white);
    }
    if (hero->itemArmed()>0 && hero->currentItem()==0) {
        rect({0,.07f,.65f,.067f},0x761d19);
        label("AUTODESTRUCTION ARMEE",0,.07f,.024f,white);
    }
}
}
void MainSDL::drawOverlay()
{
    int w, h;
    SDL_GL_GetDrawableSize(window, &w, &h);
    if (w <= 0 || h <= 0) return;
    const float aspect = h > w ? float(h)/w : float(w)/h;
    glPushAttrib(GL_VIEWPORT_BIT | GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT |
                 GL_CURRENT_BIT | GL_TRANSFORM_BIT | GL_TEXTURE_BIT);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    if (h > w) glRotatef(-90, 0, 0, 1);
    glOrtho(0, aspect, 1, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTranslatef(aspect/2,0,0);
    const float edge=aspect/2-ExitButton::center();
    if (Global::gameMode==Global::Menu) {
        menu(selectedButton());
    }
    if (Global::gameMode!=Global::Game) pickup=-1;
    if (Global::gameMode==Global::Game) {
        instruments(aspect);
        bool paused=Global::getInstance()->game_pause;
        int n=resumeDigit();
        if (paused) {
            rect({0,.5f,aspect,1},ink,.78f);
            if (n) {
                char digit[]={char('0'+n),0};
                label(digit,0,.49f,.19f,cyan);
            } else {
                label("PAUSE",0,.32f,.065f,white);
                action(Resume,selectedButton(),"REPRENDRE");
                action(Menu,selectedButton(),"QUITTER LA PARTIE");
            }
        }
        if (!paused) {
            // The left zone controls flight by dragging. The right zone fires.
            const float r=.065f*arcade_size()/100.f;
            const float x=aspect/2-r-.035f;
            control(-x,.99f-r,r,ARC_MOVE,touchHeld(false));
            control(x,.99f-r,r,ARC_FIRE,touchHeld(true));
        }
        control(edge,ExitButton::center(),ExitButton::radius(),
                paused && !n ? ARC_RIGHT : ARC_PAUSE,pausePressed());
    }
    control(-edge,ExitButton::center(),ExitButton::radius(),ARC_CLOSE,exitPressed());
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}
