#include "Screen.h"
#include <stdio.h>

Screen::Screen(const char *title, int width, int height, unsigned char render_scl)
{

    w = width;
    h = height;
    rdr_scl = render_scl;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    window = SDL_CreateWindow(title, w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_INPUT_FOCUS);
    renderer = SDL_CreateRenderer(window, NULL);

    if (!SDL_LoadWAV("./Audio Files/Pheonix Slowed Rare Hardstyle.wav", &spec, &wav_data, &wav_data_len))
    {
        SDL_Log("Couldn't load .wav file: %s", SDL_GetError());
    }
    audio_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    if (!audio_stream)
    {
        SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
    }

    SDL_ResumeAudioStreamDevice(audio_stream);

    surface = SDL_LoadBMP("./pixelTitle.bmp");

    if (surface == nullptr)
    {
        printf("Failed to load .bmp file.\n");
    }
}

Screen::~Screen()
{
    SDL_free(wav_data);
    SDL_Quit();
}

void Screen::main_menu()
{
}

void Screen::graph_screen()
{
}

void Screen::input()
{
}

void Screen::update()
{
}

void Screen::render()
{
    /* if (main_menu_on)
     {
         main_menu();
     }
     else if (fcn_graph_on)
     {
         graph_screen();
     }
     */
    surface = SDL_GetWindowSurface(window);
    SDL_SetRenderDrawColor(renderer, 0xda, 0xd3, 0xca, 0xFF);

    if (nullptr != window_surface)
    {
        SDL_BlitSurface(surface, NULL, window_surface, NULL);
        SDL_UpdateWindowSurface(window);
    }
    else
    {
        printf("windowSurface address invalid.");
    }

    if (SDL_GetAudioStreamQueued(audio_stream) < (int)wav_data_len)
    {
        /* feed more data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
        SDL_PutAudioStreamData(audio_stream, wav_data, wav_data_len);
    }

    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            scrn_on = false;
            SDL_Quit();
        }
    }

    SDL_SetRenderDrawColor(renderer, 0xda, 0xd3, 0xca, 0xFF);

    // SDL_RenderClear(renderer);
    // SDL_RenderPresent(renderer);
}

void Screen::main_loop()
{
    while (scrn_on)
    {
        render();
    }
}
