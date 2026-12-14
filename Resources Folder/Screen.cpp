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

    surface = SDL_LoadPNG(png_path);
    if (surface == NULL)
    {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
    }

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL)
    {
        SDL_Log("Couldn't create texture from surface: %s", SDL_GetError());
    }

    title_rect.x = (int)(0.5 * width - 0.5 * texture->w);
    title_rect.y = (int)(0.1 * height);
    title_rect.w = (int)(texture->w);
    title_rect.h = (int)(texture->h);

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
}

Screen::~Screen()
{
    SDL_DestroyTexture(texture);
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
    SDL_SetRenderDrawColor(renderer, 0xda, 0xd3, 0xca, 0xFF);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0x8f, 0x80, 0x37, 0xFF);

    SDL_RenderTexture(renderer, texture, NULL, &title_rect);
    SDL_RenderDebugText(renderer, (int)title_rect.x, (int)(title_rect.y + 0.125 * h), subtitle);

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

    SDL_RenderPresent(renderer);
}

void Screen::main_loop()
{
    while (scrn_on)
    {
        render();
    }
}
