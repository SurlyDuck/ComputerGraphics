// Display control code.

#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 600
#define FONT_SIZE     20

#define STYLE_GREEN  { 0, 228, 48, 255    }   
#define STYLE_WHITE  { 255, 255, 255, 255 }
#define STYLE_RED    { 230, 41, 55, 255   }
#define STYLE_GOLD   { 255, 203, 0, 255   }

#include "core.h"
#include "../include/raylib.h"

Color styles[] = {
	[1] = STYLE_GREEN,
	[2] = STYLE_WHITE,
	[3] = STYLE_GOLD,
	[4] = STYLE_RED
};

static int16_t frame_pen_x = 0;
static int16_t frame_pen_y = 0;
static Color current_style = STYLE_RED;

void DISPLAY_init(){
	SetTraceLogLevel(LOG_ERROR);
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Display Device");
	SetTargetFPS(30);
	ClearBackground(BLACK);
}

void DISPLAY_show(){
	EndDrawing();
}

void DISPLAY_start(){
	BeginDrawing();
}

void DISPLAY_erase(){
	ClearBackground(BLACK);
}

int DISPLAY_is_enabled(){
	return !WindowShouldClose();
}

size_t DISPLAY_get_width(void){
	return WINDOW_WIDTH;
}

size_t DISPLAY_get_height(void){
	return WINDOW_HEIGHT;
}

void DISPLAY_dda(int16_t x1, int16_t y1, int16_t x2, int16_t y2){
	DrawLine(x1, y1, x2, y2, current_style);
}

void DISPLAY_set_frame_pen(int16_t x, int16_t y){
	frame_pen_x = x;
	frame_pen_y = y;
}

void DISPLAY_get_frame_pen(int16_t *x, int16_t *y){
	*x = frame_pen_x;
	*y = frame_pen_y;
}

void DISPLAY_get_chr_size(float *chr_width, float *chr_height){
	*chr_width  = (float)(FONT_SIZE/1.5f);
	*chr_height = (float)(FONT_SIZE);
}

void DISPLAY_generate_char(char chr, int16_t x, int16_t y){
	DrawText(TextFormat("%.1s", &chr), x, y, FONT_SIZE, current_style);
}

void DISPLAY_set_style(uint8_t style){
	current_style = styles[style];
}
