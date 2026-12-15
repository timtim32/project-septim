// Internal hooks between the SDL platform files.
#ifndef PORT_SDL_PORTSDL_H
#define PORT_SDL_PORTSDL_H

union SDL_Event;

namespace port
{
    // PumpEvents passes every event here before handling window events.
    void InputEvent(const SDL_Event& akEvent);
    // VIBLIVION_BACKGROUND=1 (vibctl runs): the game starts behind the user's apps and takes neither the focus nor
    // the mouse; the mouse is captured only once the user clicks into the window.
    bool BackgroundStart();
    // InputSDL: the relative mouse was wanted while the window had no focus; PlatformSDL turns it on at focus.
    extern bool g_bRelativeMousePending;
    // Audio internals shared by the OpenAL device and the music stream.
    bool AudioCheck(const char* apWhere);   // counts and logs an OpenAL error; false if there was one
    int AudioResampler();                   // AL_SOURCE_RESAMPLER_SOFT index of the linear resampler, or -1
    void MusicInit();                       // after the context exists
    void MusicShutdown();                   // before it is destroyed
}

#endif
