#pragma once

struct SDL_Renderer;
struct SDL_Texture;

// Run native Metal on the existing game texture before SDL paints screen filters,
// menu, and FPS. A false result asks the caller to present the original colour.
bool ios_draw_game_colours(SDL_Renderer *renderer, SDL_Texture *picture, const float (&uniforms)[12]);
bool ios_game_colours_failed();
