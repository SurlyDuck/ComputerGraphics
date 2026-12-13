// Challenges 2-8 and 2-9

#include "../include/core.h"


// 2-8
#define POINTS  25
#define COLUMNS 5
float w_array[POINTS] = {
	0.10, 0.10, 0.13, 0.15, 0.20,
	0.10, 0.12, 0.15, 0.20, 0.25,
	0.12, 0.15, 0.20, 0.25, 0.30,
	0.11, 0.15, 0.20, 0.25, 0.30,
	0.08, 0.11, 0.15, 0.18, 0.20 
};
void draw_plane(){
	float u = 0, v = 0, px = 0, py = 0;
	int uid, vid;
	for(vid = 0; vid < POINTS/COLUMNS; vid++){
		v += 0.1;
		for (uid = 0; uid < POINTS/COLUMNS; uid++){
			u += 0.1;
			float x = u + v/2.0f;
			float y = w_array[vid * COLUMNS + uid] + v/2.0f;
			
			// Connect points with the rows below
			if(vid){
				move_abs_2(x, y);
				int pvid = vid-1;
				float y_previous_row = w_array[pvid * COLUMNS + uid] + ((v-0.1)/2.0f);
				float x_previous_row = u + ((v-0.1)/2.0f);
				line_abs_2(x_previous_row, y_previous_row);
			}

			if(uid == 0){
				px = x;
				py = y;
				continue;
			}
			
			// Connect points at the same row to the left
			move_abs_2(x, y);
			line_abs_2(px, py);
			px = x;
			py = y;
			make_picture_current();
		}

		u = 0.0;
	}
}

// 2-9
#define MAX_CURVES 25
#define MAX(val1, val2) (val1 > val2 ? val1 : val2)
float max_height_by_row[1024] = {0};
void draw_curves(){
	float dv = 0.5/(MAX_CURVES - 1);
	float du = dv * 0.5;

	float v = 0;
	for(size_t t = 0; t < MAX_CURVES; ++t){
		float u  = 0;
		for(size_t k = 0; k < MAX_CURVES*2; ++k){
			float w = .5 * (sinf(8*M_PI*u)) * (sinf(4*M_PI*v));
			float x = u + v*.5;
			float y = w + v*.5;

			max_height_by_row[t + k] = MAX(max_height_by_row[t + k], y);

			if(k == 0){
				move_abs_2(x, y);
			}else{
				line_abs_2(x, max_height_by_row[t + k]);
				make_picture_current();
			}		
			
			u += du;
		}
		v += dv; 	
	}
}


int main(){
	initialize_2();
	
	//draw_plane();
	draw_curves();

	while(DISPLAY_is_enabled()){
		DISPLAY_show();
	}

	return 0;
}
