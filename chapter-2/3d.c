#include "../include/core.h"
#include <stdio.h>

#define POINTS  25
#define COLUMNS 5

float w_array[POINTS] = {
	0.10, 0.10, 0.13, 0.15, 0.20,
	0.10, 0.12, 0.15, 0.20, 0.25,
	0.12, 0.15, 0.20, 0.25, 0.30,
	0.11, 0.15, 0.20, 0.25, 0.30,
	0.08, 0.11, 0.15, 0.18, 0.20 
};

int main(){
	initialize_2();
	
	float u = 0, v = 0;
	int uid, vid;
	for(vid = 0; vid < POINTS/COLUMNS; vid++){
		v += 0.1;
		for (uid = 0; uid < POINTS/COLUMNS; uid++){
			u += 0.1;
			float x = u + v/2.0f;
			float y = w_array[vid * COLUMNS + uid] + v/2.0f;

			move_abs_2(x, y);
			line_abs_2(x + 0.001, y + 0.001);
			make_picture_current();
		}

		u = 0.0;
	}
	
	

	while(DISPLAY_is_enabled()){
		DISPLAY_show();
	}

	return 0;
}
