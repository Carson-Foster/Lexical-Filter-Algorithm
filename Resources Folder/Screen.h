#include "Function.h"

struct Screen
{

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    SDL_Texture *texture;
    SDL_Surface *surface;
    const char *png_path = "./Resources Folder/Title.png";
    SDL_FRect title_rect;
    const char *subtitle = "A function graphing application      -       v0.2";

    SDL_AudioStream *audio_stream;
    SDL_AudioSpec spec;
    Uint8 *wav_data = NULL;
    Uint32 wav_data_len = 0;

    Function fcn_obj;

    bool scrn_on = true;

    bool main_menu_on = true;

    bool fcn_graph_on = false;

    int w;
    int h;
    int rdr_scl;

    void input();
    void update();
    void render();

    Screen(const char *title, int width, int height, unsigned char render_scl);
    ~Screen();

    void main_menu();
    void graph_screen();
    void main_loop();
};
