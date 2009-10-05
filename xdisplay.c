/*********************************************************/
/**	xdisplay					**/
/** displays image on the required display 		**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-d string	display name			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
/**	-t  val		threshold image at val		**/
/**	-Z  value	zoom image value x		**/
/**	-b		convert output to byte image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();
  char *disp_name;
  int xorg,yorg;

  /**** check for display name ****/
  disp_name = stringval("-d", argc, argv);

  img = read_img(stringval("-i",argc,argv));

  /**** process image ****/
  process_img(img,argc,argv);

  /**** display image ****/
  if(is_arg("-xo",argc,argv) || (is_arg("-yo",argc,argv)))
    xdisplayat_img(img, disp_name, intval("-xo",argc,argv),
		   intval("-yo",argc,argv));
  else xdisplay_img(img, disp_name);
}


