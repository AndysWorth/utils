/********************************************************************

	printpoint - print the pixel value in an image 
		for the given point

*********************************************************************

required file args:

	-i  file	input file 
	-c  int	        column number
	-r  int	        row number
	-s  int	        slice number


********************************************************************/

#include "maineye.h"
#include <math.h>
#include <stdlib.h>

float	floatval();

/*--------------------------------------------------------
 * 
 * 	print_point
 *
 *--------------------------------------------------------*/
print_point(img1,c,r,s)
image_type *img1;
int	c,r,s;
{
int	colsize,rowsize;
float	theval;
int     thebyteval;

  colsize = img1->xsize;
  rowsize = img1->ysize;

  if((img1->type == IMAGE) || (img1->type == FILTER)) {
    theval = AREF3(img1->data,s,r,c,rowsize,colsize);
    printf("c %3d  r %3d  s %3d = %f\n",c,r,s,theval);
  }
  else if(img1->type == BYTE) {
    thebyteval = AREF3(img1->byte,s,r,c,rowsize,colsize);
    printf("c %3d  r %3d  s %3d = %d\n",c,r,s,thebyteval);
  }
  else if(img1->type == BRAIN) {
    thebyteval = AREF3((unsigned short*)(img1->byte),s,r,c,rowsize,colsize);
    printf("c %3d  r %3d  s %3d = %d\n",c,r,s,thebyteval);
  }


} /* print_point */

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
int	c,r,s;

  /* read input image */
  in_img = read_img(stringval("-i",argc,argv));
  if(in_img->type == BYTE) convert_img(in_img,IMAGE,1/*scale*/);

  if(is_arg("-c",argc,argv)) 
    c = intval("-c",argc,argv);
  else 
    c = 0;
  if(is_arg("-r",argc,argv)) 
    r = intval("-r",argc,argv);
  else 
    r = 0;
  if(is_arg("-s",argc,argv)) 
    s = intval("-s",argc,argv);
  else 
    s = 0;

  print_point(in_img,c,r,s);

  exit(0);

} /* printpoint */
