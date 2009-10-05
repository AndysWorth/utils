/********************************************************************

	printimg - print the pixel values in an image if they are
		not equal to the background value.

*********************************************************************

required file args:

	-i  file	input file 

optional parameter arg:

	-z int		use this z-plane of the image
	-background val	if the image = this, don't print it 
			(defaults to 0)

********************************************************************/

#include "maineye.h"
#include <math.h>
float	floatval();

/*--------------------------------------------------------
 * 
 * 	print_img
 *
 *--------------------------------------------------------*/
print_img(img1,background,z)
image_type *img1;
float	background;
int	z;
{
int	x,y,xsize,ysize;
float	theval;

  xsize = img1->xsize;
  ysize = img1->ysize;

  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      theval = AREF3(img1->data,z,y,x,ysize,xsize);
      if(theval!=background) printf("(%3d,%3d) = %g\n",x,y,theval);
      } /* for y */
    } /* for y */

} /* make_hist */

/*****************************
 * 
 *  Main program
 *
 *****************************/
main(argc,argv)
int argc;
char **argv;
{
image_type *in_img;
float	background;
int	z;

  /* read input image */
  in_img = read_img(stringval("-i",argc,argv));
  if(in_img->type == BYTE) convert_img(in_img,IMAGE,1/*scale*/);

  if(is_arg("-background",argc,argv)) 
	background = floatval("-background",argc,argv);
  else background = 0.0;

  if(is_arg("-z",argc,argv)) z = intval("-z",argc,argv);
  else z = 0;

  print_img(in_img,background,z);

} /* printimg */
