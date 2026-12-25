// Device-only smoke test. Run in an isolated HOME with a writable working directory.
int w,h;
SDL_GL_GetDrawableSize(window,&w,&h);
float ratio = float(w>h?w:h)/(w>h?h:w);
auto tap = [&](float x,float y) {
    SDL_Event e = {};
    e.tfinger.x=h>w ? 1-y : x;
    e.tfinger.y=h>w ? x : y;
    e.type=SDL_FINGERDOWN;
    process(&e);
    e.type=SDL_FINGERUP;
    process(&e);
};
auto capture = [&](const char *name) {
    SDL_GL_GetDrawableSize(window,&w,&h);
    SDL_Surface *s=SDL_CreateRGBSurfaceWithFormat(0,w,h,32,SDL_PIXELFORMAT_ABGR8888);
    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,s->pixels);
    SDL_SaveBMP(s,name);
    SDL_FreeSurface(s);
};
int step=0;
Uint32 started=0;
int frozen=0;
