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
	
	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}

	return 0;
}

int main2(){
	initialize_2();
	set_line_style(-3);
	move_abs_2(.5, .5);
	set_charup(0.707, 0.707);
	set_charspace(0.5f);
	text("Ello");
	set_charup(0, 1.00f);
	set_charspace(0.0f);
	text("Ello");
	move_abs_2(0, 1);
	set_charup(0, 1.00f);
	set_charspace(0.0f);
	text("abcdefghijklmnopq");
	move_abs_2(0, 1.0f-0.05f);
	text("ABCDEFGHIJKLMNOPQ");
	set_charup(-0.5, 0.86);
	move_abs_2(0, 0.5f);
	text("roof");

	set_line_style(-1);
	move_abs_2(.5, .5);

	line_abs_2(.6, .6);
	move_abs_2(.5, .5);
	line_abs_2(.4, .6);
	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}
	
	return 0;
}
