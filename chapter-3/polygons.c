#include "../include/core.h"

int main(){
	initialize_2();
	
	float ax[] = {0.5, 1.0, 0.0};
	float ay[] = {1.0, 0.0, 0.0};
	
	polygon_set_fill(1);
	polygon_abs_2(ax, ay, 3);


	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}
	return 0;
}
