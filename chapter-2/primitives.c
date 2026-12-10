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

// For exercises 2-5 and 2-6
#define Y_AXIS_SIZE  0.36f
#define X_AXIS_SIZE  0.4f
#define Y_RESOLUTION 1000.0f
#define Y_PAD        0.02f
#define X_PAD        0.007f
#define LINE_GRAPH_ORIGIN 0.4f, 0.6f
uint16_t sales[12] = {2000, 4000, 7000, 6000, 4000, 8000, 8000, 7000, 5000, 6000, 8000, 9000};

// 2-5
void draw_line_graph(){
	move_abs_2(LINE_GRAPH_ORIGIN);
	// axis
	line_rel_2(X_AXIS_SIZE+X_PAD, 0.0);
	move_rel_2(-X_AXIS_SIZE-X_PAD, 0.0);
	line_rel_2(0.0, Y_AXIS_SIZE + Y_PAD);
	move_rel_2(0.0, -Y_AXIS_SIZE - Y_PAD);

	// y axis labels
	move_rel_2(-0.02f,0.0f);
	set_charup(0.0f, 1.0f);
	for(int i = 0; i < 9; ++i){
		move_rel_2(0.0f, Y_AXIS_SIZE/9.0f);
		move_rel_2(0.02f, 0.0f);
		line_rel_2(0.01f, 0.0f);
		move_rel_2(-0.03f, 0.0f);

		move_rel_2(0.0f, Y_PAD);
		text("%d", i+1);
		move_rel_2(0.0f, -Y_PAD);
	}
	
	move_abs_2(LINE_GRAPH_ORIGIN);
	move_rel_2(-0.060, 0.28);
	set_charup(1.0f, 0.0f);
	text("sales");
	set_charup(0.0f, 1.0f);

	// x axis labels
	const char months[12] = {'J', 'F', 'M', 'A', 'M', 'J', 'J', 'A', 'S', 'O', 'N', 'D'};
	move_abs_2(LINE_GRAPH_ORIGIN);
	for(int i = 0; i < 12; ++i){
		move_rel_2(X_AXIS_SIZE/12.0f, 0.0f);
		line_rel_2(0.0f, 0.02f);
		move_rel_2(0.0f, -0.02f);
		
		move_rel_2(-X_PAD, 0.00f);
		text("%c", months[i]);
		move_rel_2(X_PAD, 0.00f);
	}

	move_abs_2(LINE_GRAPH_ORIGIN);
	move_rel_2(X_AXIS_SIZE/2.0f-.02f, -0.04f);
	text("month");

	set_line_style(-3);
	for(int i = 0; i < 12; ++i){
		if(i == 0) continue;
		move_abs_2(LINE_GRAPH_ORIGIN);
		move_rel_2(X_AXIS_SIZE/12.0f, 0.00f);
		
		// Previous y point delta from the origin
		float y1 = (float)((sales[i-1] / Y_RESOLUTION)  * (Y_AXIS_SIZE / 9.0f));

		// Current x and y points delta from the origin
		float x2 = (float)(i * (X_AXIS_SIZE/12.0f));
		float y2 = (float)((sales[i] / Y_RESOLUTION)  * (Y_AXIS_SIZE / 9.0f));

		move_rel_2(x2, y2);
		line_rel_2(-X_AXIS_SIZE/12.0f, y1 - y2);
	}
}

// 2-6
#define BAR_GRAPH_ORIGIN  0.4f, 0.15f
void draw_bar_graph(){
	set_line_style(-1);
	move_abs_2(BAR_GRAPH_ORIGIN);
	// axis
	line_rel_2(X_AXIS_SIZE+X_PAD, 0.0);
	move_rel_2(-X_AXIS_SIZE-X_PAD, 0.0);
	line_rel_2(0.0, Y_AXIS_SIZE + Y_PAD);
	move_rel_2(0.0, -Y_AXIS_SIZE - Y_PAD);

	// y axis labels
	move_rel_2(-0.02f,0.0f);
	set_charup(0.0f, 1.0f);
	for(int i = 0; i < 9; ++i){
		move_rel_2(0.0f, Y_AXIS_SIZE/9.0f);
		move_rel_2(0.02f, 0.0f);
		line_rel_2(0.01f, 0.0f);
		move_rel_2(-0.03f, 0.0f);

		move_rel_2(0.0f, Y_PAD);
		text("%d", i+1);
		move_rel_2(0.0f, -Y_PAD);
	}
	
	move_abs_2(BAR_GRAPH_ORIGIN);
	move_rel_2(-0.060, 0.28);
	set_charup(1.0f, 0.0f);
	text("sales");
	set_charup(0.0f, 1.0f);

	// x axis labels
	const char months[12] = {'J', 'F', 'M', 'A', 'M', 'J', 'J', 'A', 'S', 'O', 'N', 'D'};
	move_abs_2(BAR_GRAPH_ORIGIN);
	for(int i = 0; i < 12; ++i){
		move_rel_2(X_AXIS_SIZE/12.0f, 0.0f);
		line_rel_2(0.0f, 0.02f);
		move_rel_2(0.0f, -0.02f);
		
		move_rel_2(-X_PAD, 0.00f);
		text("%c", months[i]);
		move_rel_2(X_PAD, 0.00f);
	}

	move_abs_2(BAR_GRAPH_ORIGIN);
	move_rel_2(X_AXIS_SIZE/2.0f-.02f, -0.04f);
	text("month");

	set_line_style(-3);
	for(int i = 0; i < 12; ++i){
		move_abs_2(BAR_GRAPH_ORIGIN);
		move_rel_2((X_AXIS_SIZE/12.0f) * (i+1), 0.00f);
		
		float y = (float)((sales[i] / Y_RESOLUTION)  * (Y_AXIS_SIZE / 9.0f));
		line_rel_2(0.0f, y);
		move_rel_2(0.0f, -y);

	}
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
	draw_line_graph();
	draw_bar_graph();

	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}

	return 0;
}

