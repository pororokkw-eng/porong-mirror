#include "Porong/image.h"

int main(void){
	img_t img= mkimg(16,9,255);
	chimg(&img, 0,0, 0xff0000);
	chimg(&img, 1,0, 0x00ff00);
	chimg(&img, 2,0, 0x0000ff);
	exportimg("files/test.ppm", &img);
	rmimg(&img);
}
