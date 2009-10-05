/*********************************************************/
/**	checkimg					**/
/** checks the header information of an image		**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant			**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();

  /**** check the image ****/
  img = read_img(stringval("-i",argc,argv));

  /**** process image ****/
  process_img(o_img,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img);
  if(is_arg("-o",argc,argv)){ write_img(img); }
  check_img(img,"checkvim");
}
