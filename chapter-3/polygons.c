#include "../include/core.h"

int main(){
	initialize_2();
	
	float ax[] = {1.0, 0.0, 0.5};
	float ay[] = {0.0, 0.0, 1.0};
	
	
	polygon_abs_2(ax, ay, 3);


	make_picture_current();

	while(DISPLAY_is_enabled()){
		// new_frame(); // optional
		DISPLAY_show();
	}
	return 0;
}
