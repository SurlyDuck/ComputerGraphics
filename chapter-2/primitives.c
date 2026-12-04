// Primitives - Exercises
// 2-1 a,b,c --> ../include/core.c

#include "../include/core.h"
#include <stdio.h>

// 2-2
void draw_house(){
	set_line_style(-1);
	line_rel_2(0.0f, 0.1f);
	set_line_style(-2);
	line_rel_2(0.1f, 0.1f);
	line_rel_2(0.1f, -0.1f);
	set_line_style(-1);
	line_rel_2(0.0f, -0.1f);
	line_rel_2(-0.2f, 0.0f);
	
	// Labels
	move_rel_2(0.0f, 0.15f);
	set_charup(-0.7f, 0.7f);
	text("roof");
	move_rel_2(0.06f, -0.12f);
	set_charup(0.0f, 1.0f);
	text("floor");
	set_charspace(0.8f);
	move_rel_2(-0.025f, -0.04f);
	text("house");
	move_rel_2(0.17f, 0.12f);
	set_charspace(0.0f);
	set_charup(1.0f, 0.0f);
	text("wall");
	
	move_rel_2(0.04f, -0.114f);
}

#define TRACE(value, type) printf(#value " = " type"\n", value)

int main(){
	initialize_2();
	
	float char_width, char_height, charup_x, charup_y, char_space;
	inquire_char_size(&char_width, &char_height); 
	inquire_charup(&charup_x, &charup_y);
	char_space = inquire_charspace();

	TRACE(inquire_line_style(), "%d");
	TRACE(char_width, "%.2f");
	TRACE(char_height, "%.2f");
	TRACE(charup_x, "%.2f");
	TRACE(charup_y, "%.2f");
	TRACE(char_space, "%.2f");

	move_abs_2(0.01f, 0.75f);
	draw_house();

	inquire_charup(&charup_x, &charup_y);
	
	move_abs_2(0.0f, 0.0f);
	//void polyline_rel_2(float *dx_array, float *dy_array, size_t count);
	float lines_abs_x[] = {0.1, 0.2, 0.3};
	float lines_abs_y[] = {0.1, 0.2, 0.3};
	float lines_rel_x[] = {0.1, 0.2, 0.3};
	float lines_rel_y[] = {0.0, 0.0, 0.0};

	polyline_abs_2(lines_abs_x, lines_abs_y, 3);
	polyline_rel_2(lines_rel_x, lines_rel_y, 3);

	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}

	return 0;
}

