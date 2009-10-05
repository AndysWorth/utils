/********************************************************************

	sobel_hist - given the two Sobel output images (amplitude
		and direction), make an image that is a two dimensional
		histogram of the result (amplitude vs direction)

*********************************************************************

required file args:

	-i  file	input edge file (first zplane=magnitude,
					second=direction)
	-o  file	output histogram file 

optional parameter arg:

	-maxmag val	if a histogram bin will have any value greater
			than this, it will be set to maxmag+1
			(default=1000)

********************************************************************/

#include "maineye.h"
#include <math.h>
float	floatval();

/*--------------------------------------------------------
 * 
 * 	make_hist  -  increment (x=orientation,y=intensity) 
 *			where both are scaled to 0..255
 *
 *--------------------------------------------------------*/
make_hist(img1,img2,maxmag)
image_type *img1,*img2;
float	maxmag;
{
float   *magPtr,*dirPtr,*endPtr;
float	maxval,minval,mag_range,dir_range,temp;
int	x,y,xsize;

  xsize = img1->xsize;

  /* find range: maxval and minval */
  magPtr = img1->data;
  endPtr = magPtr + img1->xsize*img1->ysize;
  maxval = minval = *magPtr++;
  while (magPtr < endPtr) {
    if(*magPtr>maxval) maxval = *magPtr;
    if(*magPtr<minval) minval = *magPtr;
    magPtr++;
    } /* while */;

  mag_range = (maxval - minval)/255;
  dir_range = (PI - 0.0)/255;

  /* make histogram */
  magPtr = img1->data;
  endPtr = magPtr + img1->xsize*img1->ysize;
  dirPtr = endPtr;
  while (magPtr < endPtr) {
    y = (*magPtr - minval)/mag_range;
    x = (*dirPtr)/dir_range;
    temp = AREF(img2->data,y,x,256);
    if(temp<maxmag) AREF(img2->data,y,x,256) = temp+1;
    else AREF(img2->data,y,x,256) = maxmag+1;
    /*
    if(*magPtr!=0) 
      printf("mag=%g\tdir=%g\t(x,y)=(%d,%d)\tnewhist=%g\n",
        *magPtr,*dirPtr,x,y,AREF(img2->data,y,x,256));
    */
    magPtr++;
    dirPtr++;
    } /* while */;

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
image_type *in_img,*out_img;
float	maxmag;

  /* read input image */
  in_img = read_img(stringval("-i",argc,argv));
  if(in_img->type == BYTE) convert_img(in_img,IMAGE,1/*scale*/);

  /* create output image */
  out_img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  IMAGE,256,256,1);

  if(is_arg("-maxmag",argc,argv)) maxmag = floatval("-maxmag",argc,argv);
  else maxmag = 1000;

  make_hist(in_img,out_img,maxmag);

  /* process image */
  process_img(out_img,argc,argv);

  /* write image */
  if(is_arg("-o",argc,argv)) write_img(out_img);

} /* sobel_hist */
