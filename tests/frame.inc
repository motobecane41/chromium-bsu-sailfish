if (++step==35) {
    SDL_GL_GetDrawableSize(window,&w,&h); fprintf(stderr,"TEST %dx%d\n",w,h);
    ratio = float(w>h?w:h)/(w>h?h:w);
    capture("menu.bmp");
    int skill=config->intSkill();
    tap(.5f-.075f/ratio,.721f);
    if(config->intSkill()!=skill+1) std::abort();
    tap(.5f-.605f/ratio,.721f);
    if(config->intSkill()!=skill) std::abort();
    tap(.5f,.426f);
    if(game->gameMode!=Global::Game) std::abort();
}
if (step==50) {
    TouchUI::recordPickup(2);
    Haptics::pulse(Haptics::Pickup);
}
if (step==58) {
    capture("game.bmp");
    tap(1-.078f/ratio,.078f);
    if (!game->game_pause) std::abort();
    frozen=game->gameFrame;
}
if (step==65) {
    capture("pause.bmp");
    tap(.5f,.518f);
    if (resumeDigit()!=3) std::abort();
}
if (step==70) {
    SDL_Event e={};
    e.type=SDL_WINDOWEVENT;
    e.window.event=SDL_WINDOWEVENT_FOCUS_LOST;
    process(&e);
    if(resumeDigit() || !game->game_pause) std::abort();
    e.window.event=SDL_WINDOWEVENT_FOCUS_GAINED;
    process(&e);
    started=SDL_GetTicks();
    tap(.5f,.518f);
}
if(step>70) {
    if(game->game_pause && game->gameFrame!=frozen) std::abort();
    if(!game->game_pause) {
        if(SDL_GetTicks()-started<3000 || game->gameFrame<=frozen) std::abort();
        fprintf(stderr,"TEST OK %dx%d resume=%u ms\n",w,h,SDL_GetTicks()-started);
        tap(1-.078f/ratio,.078f);
        tap(.5f,.686f);
        if(game->gameMode!=Global::Menu || game->game_pause) std::abort();
        fprintf(stderr,"TEST menu OK\n");
        done=1;
    } else if(SDL_GetTicks()-started>5000) std::abort();
}
