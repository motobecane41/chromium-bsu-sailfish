/*
 * Copyright 2009 Paul Wise
 *
 * "Chromium B.S.U." is free software; you can redistribute
 * it and/or use it and/or modify it under the terms of the
 * "Clarified Artistic License"
 */

#ifdef HAVE_CONFIG_H
#include <chromium-bsu-config.h>
#endif

#include "Text.h"

//====================================================================
#include <GL/gl.h>
#include <fontconfig/fontconfig.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <vector>
#include <stdexcept>

namespace {
struct Glyph { int x,y,w,h,step; };
Glyph glyphs[128];
GLuint atlas;
int indexFor(const char *s, int &i, int len) {
    if ((unsigned char)s[i]==0xc3 && i+1!=len && (unsigned char)s[i+1]==0xa9) { ++i; return 127; }
    return (unsigned char)s[i]<127 ? s[i] : 63;
}
}

Text::Text()
{
    FcPattern *query = FcNameParse((const FcChar8*)"sans:bold");
    FcConfigSubstitute(nullptr, query, FcMatchPattern);
    FcDefaultSubstitute(query);
    FcResult result;
    FcPattern *match = FcFontMatch(nullptr, query, &result);
    FcPatternDestroy(query);
    FcChar8 *file;
    FT_Library library;
    FT_Face face;
    if (!match || FcPatternGetString(match, FC_FILE, 0, &file) != FcResultMatch ||
        FT_Init_FreeType(&library) || FT_New_Face(library, (char*)file, 0, &face))
        throw std::runtime_error("No system font");
    FcPatternDestroy(match);
    FT_Set_Pixel_Sizes(face, 0, 24);
    std::vector<unsigned char> pixels(512*256);
    for (int c=32; c<128; ++c) {
        if (FT_Load_Char(face, c == 127 ? 233 : c, FT_LOAD_RENDER)) continue;
        auto g = face->glyph;
        auto &b = g->bitmap;
        int w = std::min(30, int(b.width)), h = std::min(30, int(b.rows));
        glyphs[c] = {g->bitmap_left,g->bitmap_top,w,h,int(g->advance.x/64)};
        for (int y=0; y<h; ++y)
            for (int x=0; x<w; ++x)
                pixels[(c/16*32+y+1)*512+c%16*32+x+1] = b.buffer[y*b.pitch+x];
    }
    FT_Done_Face(face);
    FT_Done_FreeType(library);
    glGenTextures(1,&atlas);
    glBindTexture(GL_TEXTURE_2D,atlas);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D,0,GL_ALPHA,512,256,0,GL_ALPHA,GL_UNSIGNED_BYTE,pixels.data());
}
Text::~Text() { glDeleteTextures(1,&atlas); }

void Text::Render(const char *s, int len)
{
    glPushAttrib(GL_TEXTURE_BIT | GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,atlas);
    glBegin(GL_QUADS);
    float pen=0;
    for (int i=0; i!=len && s[i]; ++i) {
        int c=indexFor(s,i,len);
        auto g=glyphs[c];
        float x=pen+g.x, y=g.y;
        float u=(c%16*32+1)/512.f, v=(c/16*32+1)/256.f;
        float r=u+g.w/512.f, b=v+g.h/256.f;
        glTexCoord2f(u,v); glVertex2f(x,y);
        glTexCoord2f(u,b); glVertex2f(x,y-g.h);
        glTexCoord2f(r,b); glVertex2f(x+g.w,y-g.h);
        glTexCoord2f(r,v); glVertex2f(x+g.w,y);
        pen+=g.step;
    }
    glEnd();
    glPopAttrib();
}
float Text::Advance(const char *s,int len)
{
    float width=0;
    for (int i=0; i!=len && s[i]; ++i) width+=glyphs[indexFor(s,i,len)].step;
    return width;
}
float Text::LineHeight(const char*,int) { return 28; }
