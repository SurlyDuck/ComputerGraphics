#define MAX_OPCODES 1024*1024

#include "core.h"

typedef struct{
	int16_t opcode;
	float operand_x;
	float operand_y;
}instruction;

typedef struct {
	instruction *instructions;
	size_t count; /* FREE */
	size_t capacity;
}display_file;

static display_file df      = {0};
static int polygon_solid    = 0;
static int erase_frame      = 0;
static size_t width         = 0;
static size_t height        = 0;
static float df_pen_x       = 0.00f;
static float df_pen_y       = 0.00f;
static float chrsp_x        = 0.00f;
static float chrsp_y        = 0.00f;
static float chr_separation = 0.00f;
static float chr_width      = 0.00f; 
static float chr_height     = 0.00f;


//---------------------------------------------------------------------
// Subroutines for filling polygons
//---------------------------------------------------------------------
#define Y_SCAN_DECREMENT 1.00f

typedef struct {
	int edges;
	float y_max[32];
	float x_max[32];
	float y_min[32];
	float dx[32];
}polygon_info;

static polygon_info current_polygon = {0};

// 3.10
void poly_insert(float x1, float y1, float x2, float y2){
	int j = current_polygon.edges;
	float y_max = (y1 > y2) ? y1 : y2;

	while(j != 0){
		if(current_polygon.y_max[j-1] < y_max) break;

		current_polygon.y_max[j] = current_polygon.y_max[j-1];
		current_polygon.x_max[j] = current_polygon.x_max[j-1];
		current_polygon.y_min[j] = current_polygon.y_min[j-1];
		current_polygon.dx[j] = current_polygon.dx[j-1];
		j--;
	}

	current_polygon.y_max[j] = y_max;
	current_polygon.dx[j] = (x2-x1) / (y2-y1);

	if(y1 > y2){
		current_polygon.x_max[j] = x1;
		current_polygon.y_min[j] = y2;
	}else{
		current_polygon.x_max[j] = x2;
		current_polygon.y_min[j] = y1;
	}
}

// 3.9
void load_polygon(int16_t op, float x, float y, size_t index){
	void get_point(size_t nth, int16_t *op, float *x, float *y);
	float x1 = x * DISPLAY_get_width();
	float y1 = y * DISPLAY_get_height();
	float x2, y2;
	int16_t dummy;
	index++;
	for(int16_t i = 0; i < op; ++i){
		get_point(index+i, &dummy, &x2, &y2);

		x2 = x2 * DISPLAY_get_width();
		y2 = y2 * DISPLAY_get_height();
		
		float delta_y = (y2 > y1) ? y2-y1 : y1-y2;
		if(delta_y >= 0.0001) {
			poly_insert(x1, y1, x2, y2);
			current_polygon.edges++;
		}

		x1 = x2;
		y1 = y2;
	}
}

// 3.11
void include(int *end_edge, int y_scan){
	while(current_polygon.y_max[*end_edge] >= y_scan){
		if(*end_edge >= current_polygon.edges) break;
		current_polygon.x_max[*end_edge] += current_polygon.dx[*end_edge] * (Y_SCAN_DECREMENT + y_scan - current_polygon.y_max[*end_edge]);
		current_polygon.dx[*end_edge] = current_polygon.dx[*end_edge] * -Y_SCAN_DECREMENT;
		(*end_edge)++;
	}

}

// 3.13
void xsort(int start_edge, int k){

}

// 3.12
void update_x_value(int *end_edge, int *start_edge, int y_scan){
	int begin_edge = *start_edge;
	int stop_edge  = *end_edge - 1;

	for(int k = begin_edge; k < stop_edge; ++k){
		if(current_polygon.y_min[k] <= y_scan){
			// edge is taken in consideration
			// x_max now becomes the intersection point with the scanline
			current_polygon.x_max[k] += current_polygon.dx[k];
			xsort(*start_edge, k);
		}else{
			// edge is removed from consideration
			*start_edge += 1;
			if(*start_edge <= k){
				for(int i = k; i >= *start_edge; --i){
					current_polygon.y_min[i]= current_polygon.y_min[i-1];
					current_polygon.x_max[i]= current_polygon.y_min[i-1];
					current_polygon.dx[i]= current_polygon.dx[i-1];
				}
			}		
		}
	}
}

// 3.8
void fill_polygon(int16_t op, float x, float y, size_t index){
	memset(&current_polygon, 0, sizeof(polygon_info));
	load_polygon(op, x, y, index);
	if(current_polygon.edges < 2) return;

	int y_scan = (int)current_polygon.y_max[0];
	int start_edge = 0, end_edge = 0;

	include(&end_edge, y_scan);

	update_x_value(&end_edge, &start_edge, y_scan);
	
}

//---------------------------------------------------------------------
// Subroutines for ENTERING/READING commands into/from the display file
//---------------------------------------------------------------------
// 2.1
void put_point(int16_t opcode, float x, float y){
	assert(df.count < MAX_OPCODES);
	
	if(df.count == 0){
		df.instructions = (instruction*) malloc(sizeof(instruction) * 32);
		df.capacity = sizeof(instruction) * 32;
	}else if(df.capacity < (df.count+1) * sizeof(instruction)){
		df.instructions = (instruction*) realloc(df.instructions, df.capacity + sizeof(instruction) * 32);
		df.capacity += sizeof(instruction) * 32;
	}
	
	instruction new_instruction = {opcode, x, y};
	df.instructions[df.count++] = new_instruction;
}


// 2.3
void display_file_enter(int16_t op){
	put_point(op, df_pen_x, df_pen_y);
}

// 2.4
void move_abs_2(float x, float y){
	df_pen_x = x;
	df_pen_y = y;

	display_file_enter(MOVE);
}

// 2.5
void line_abs_2(float x, float y){
	df_pen_x = x;
	df_pen_y = y;

	display_file_enter(LINE);
}


// 2.6
void move_rel_2(float dx, float dy){
	df_pen_x += dx;
	df_pen_y += dy;

	display_file_enter(MOVE);
}

// 2.7
void line_rel_2(float dx, float dy){
	df_pen_x += dx;
	df_pen_y += dy;

	display_file_enter(LINE);
}

// 2.20
void set_line_style(int8_t lstyle){
	display_file_enter(lstyle);
}

// 2.16
void text(const char *text, ...){
	float previous_df_pen_x = df_pen_x;
	float previous_df_pen_y = df_pen_y;
	
	char message[1024] = {0};
	va_list ap;
	va_start(ap, text);
	vsprintf(message, text, ap);
	va_end(ap);

	for(size_t i = 0; message[i]; ++i){
		display_file_enter((int16_t)message[i]);

		df_pen_x += chrsp_x;
		df_pen_y += chrsp_y;
	}

	move_abs_2(previous_df_pen_x, previous_df_pen_y);
}

// 2-4
void polyline_abs_2(float *x_array, float *y_array, size_t count){
	for(size_t i = 0; i < count; ++i){
		df_pen_x = *x_array++;
		df_pen_y = *y_array++;

		display_file_enter(LINE);
	}
}

// 2-4
void polyline_rel_2(float *dx_array, float *dy_array, size_t count){
	for(size_t i = 0; i < count; ++i){
		df_pen_x += *dx_array++;
		df_pen_y += *dy_array++;

		display_file_enter(LINE);
	}
}

// 3.1
void polygon_abs_2(float *ax, float *ay, size_t n){
	assert(n >= 3 && n <= 31 && "Invalid number of edges for polygon");
	
	df_pen_x = ax[n-1];
	df_pen_y = ay[n-1];
	display_file_enter(n);

	for(size_t i = 0; i < n; ++i){
		line_abs_2(ax[i], ay[i]);
	}
}

// 3.2
void polygon_rel_2(float *ax, float *ay, size_t n){
	// TODO: this is wrong
	assert(n >= 31 && n <= 3);
	
	df_pen_x += ax[0];
	df_pen_y += ay[0];
	
	float initial_df_pen_x = df_pen_x;
	float initial_df_pen_y = df_pen_y;

	display_file_enter(n);

	for(size_t i = 1; i < n; ++i){
		df_pen_x += ax[n];
		df_pen_y += ay[n];

		display_file_enter(LINE);
	}

	df_pen_x = initial_df_pen_x;
	df_pen_y = initial_df_pen_y;

	display_file_enter(LINE);
}

//---------------------------------------------------------------
// Subroutines for EXECUTING commands from the interpreter
//---------------------------------------------------------------
// 2.8
void do_move(float x, float y){
	DISPLAY_set_frame_pen(width * x, height - height * y);
}

// 2.9
void do_line(float x, float y){
	int16_t x1, y1, x2, y2;

	DISPLAY_get_frame_pen(&x1, &y1);
	DISPLAY_set_frame_pen((int16_t)(x * width), (int16_t)(height - height * y));
	DISPLAY_get_frame_pen(&x2, &y2);

	DISPLAY_dda(x1, y1, x2, y2);
}

// 2.18 
void do_char(int16_t chr, float x, float y){
	float x1 = x * width;
	float y1 = height - y * height;
	
	DISPLAY_generate_char((char)chr, x1, y1);
}

// 2.21
void do_style(int16_t op){
	DISPLAY_set_style(op);
}

// 3.7
void do_polygon(int16_t op, float x, float y, size_t index){
	void fill_polygon(int16_t op, float x, float y, size_t index);

	if(polygon_solid) fill_polygon(op, x, y, index);
	do_move(x, y);
}

//---------------------------------------------------------------
// Subroutines for INTERPRETING commands from the display file
//---------------------------------------------------------------
// 2.10
void interpret(size_t start, size_t count){
	for(size_t i = start; i < count; ++i){
		switch(df.instructions[i].opcode){
			case MOVE: do_move(df.instructions[i].operand_x, df.instructions[i].operand_y); break;
			case LINE: do_line(df.instructions[i].operand_x, df.instructions[i].operand_y); break;
			default:{
				if(df.instructions[i].opcode > 31) do_char(df.instructions[i].opcode, df.instructions[i].operand_x, df.instructions[i].operand_y);
				else if(df.instructions[i].opcode < 0) do_style(-df.instructions[i].opcode);
				else if(df.instructions[i].opcode >= 3 && df.instructions[i].opcode <= 31) do_polygon(df.instructions[i].opcode, df.instructions[i].operand_x, df.instructions[i].operand_y, i);
				else assert(0 && "Unknown instruction");
			}break;
		}
	}
}

// 2.11
void new_frame(){
	erase_frame = 1;
}

// 3.3
void polygon_set_fill(int val){
	polygon_solid = val;
}

// 3.4
void polygon_set_fill_style(int val){
	// TODO
}

// 2.12
void make_picture_current(){
	DISPLAY_start();
	
	if(erase_frame) DISPLAY_erase();
	erase_frame = 0;
	
	if(df.count > 0){
		interpret(0, df.count);
	}
	
	DISPLAY_show();
}

// 2.13 initialization of line drawing
void initialize_2a(){
	DISPLAY_init();
}

// 2.19 Initialization of character drawing
void initialize_2b(){
	initialize_2a();
	width          = DISPLAY_get_width();
	height         = DISPLAY_get_height();
	chr_separation = 0;

	DISPLAY_get_chr_size(&chr_width, &chr_height);
	chr_width  /= (float)(width);
	chr_height /= (float)(height);
	
	set_charup(0.0f, 1.0f);
}

// 2.24
void initialize_2(){
	initialize_2b();
	set_line_style(-1);
}

// 2.14
void set_charup(float dx, float dy){
	float chrup_normalized_dem = dx*dx + dy*dy;
	assert(chrup_normalized_dem > 0.0000001f && "No charup direction");

	float default_space = fabs(dy*chr_width) + fabs(dx*chr_height);
	default_space = (default_space + default_space*chr_separation) / chrup_normalized_dem;

	chrsp_x = default_space * dy;
	chrsp_y = default_space * -dx;
}

// 2.15
void set_charspace(float space){
	chr_separation = space;
	set_charup(-chrsp_y, chrsp_x);
}


//---------------------------------------------------------------------
// Procedures for user inquiry
//---------------------------------------------------------------------
// 2.2
void get_point(size_t nth, int16_t *op, float *x, float *y){
	*op = df.instructions[nth].opcode;
	*x  = df.instructions[nth].operand_x;
	*y  = df.instructions[nth].operand_y;
}

// 2-3
void inquire_char_size(float *w, float *h){
	DISPLAY_get_chr_size(w, h);
}

// 2-3
void inquire_charup(float *dx, float *dy){
	*dx = -chrsp_y;
	*dy = chrsp_x;
}

int8_t inquire_line_style(){
	int8_t l = -1;
	
	for(size_t i = 0; i < df.count; ++i){
		if(df.instructions[i].opcode < 0) l = df.instructions[i].opcode;
	}
	
	return l;
}

float  inquire_charspace(){
	return chr_separation;
}


