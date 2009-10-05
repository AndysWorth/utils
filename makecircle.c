/*********************************************************/
/**	makecircle					**/
/**  fills in a circle of radius r with value v	at x,y	**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-xsize		x size of image 		**/
/**	-ysize		y size of image 		**/
/**	-radius		radius of image 		**/
/**	-xo loc		x location of circle		**/
/**	-yo loc		y location of circle		**/
/**	-value		value to put in circle		**/
/**	-square		make it a square instead 	**/
/**							**/
/*********************************************************/
#include <math.h>
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1;
  int arg,intval();
  char *stringval();
  float floatval();
  char *ftypeptr;
  char fname[80];

  int radius, xo,yo, square;
  float	value;

  /**** read images ****/
  if(is_arg("-i",argc,argv)) img1 = read_img(stringval("-i",argc,argv));
  else if(is_arg("-xsize",argc,argv)) { /* create image file */
    strcpy(fname,stringval("-o",argc,argv));
    ftypeptr = fname + strlen(fname) - 4;
    if(strcmp(ftypeptr,".vim") == 0) {
      img1 = make_img(fname,
		    stringval("-c",argc,argv),
		    IMAGE,
		    intval("-xsize",argc,argv),
		    intval("-ysize",argc,argv),
		    1);
      } /* if .vim */
    else if(strcmp(ftypeptr,".bim") == 0) { /* .bim */
      img1 = make_img(fname,
		    stringval("-c",argc,argv),
		    BYTE,
		    intval("-xsize",argc,argv),
		    intval("-ysize",argc,argv),
		    1);
      } /* .bim */
    else {
      printf("ERROR: makecircle: unknown file type: %s\n",ftypeptr);
      exit(-1);
      } /* else unknown file type */
    } /* else create image file */
  else {
    printf("Come on, either give me an image (-i) or tell me how big\n");
    printf("  it should be (-xsize -ysize).\n");
    exit(-1);
  } /* else */

  /**** read parameter arguments ****/
  if(is_arg("-radius",argc,argv)) radius = intval("-radius",argc,argv);
  else radius = 20;
  if(is_arg("-value",argc,argv)) value = floatval("-value",argc,argv);
  else value = 255.0;
  if(is_arg("-xo",argc,argv)) xo = intval("-xo",argc,argv);
  else xo = 128;
  if(is_arg("-yo",argc,argv)) yo = intval("-yo",argc,argv);
  else yo = 128;
  if(is_arg("-square",argc,argv)) square = -1;
  else square = 0;

  /**** subtract ****/
  circle_img(img1,radius,xo,yo,value,square);

  set_maxmin(img1);

  /**** process as required ****/
  process_img(img1,argc,argv);

  if(is_arg("-o",argc,argv)){
    strcpy(img1->filename,stringval("-o",argc,argv));
    write_img(img1);
  }
}

/*********************************************************/
/**	circle_img					**/
/*********************************************************/
circle_img(img1,radius,xo,yo,value,square)
image_type *img1;
int	radius,xo,yo;
float	value;
int	square;
{

  int xstart, ystart, xend, yend, x,y,z, xsize,ysize, ivalue;
  double dist;

  ysize = img1->ysize;
  xsize = img1->xsize;
  xstart = xo - radius;
  xend   = xo + radius;
  ystart = yo - radius;
  yend   = yo + radius;

  ivalue = (int)value;

  /**** subtract ****/
  for(y=ystart;y<=yend;y++){
    for(x=xstart;x<=xend;x++){
      /* if this pixel is within the radius of the circle, fill it */
      dist = sqrt((double)((x-xo)*(x-xo) + (y-yo)*(y-yo)));
      if((dist <= (double)radius) || square) {
	if(img1->type==IMAGE)
	  AREF(img1->data,y,x,xsize) = value; 
	else
	  AREF(img1->byte,y,x,xsize) = ivalue; 
	/* printf("%f   ",dist); */
	} /* if */
      } /* for x */
    } /* for y */
} /* circle _img */

/*********************************************************/
/**	set_maxmin					**/
/*********************************************************/
set_maxmin(img)
image_type *img;
{
float tmax,tmin;
int	x,y,z,xsize,ysize,zsize;
int	itemp;
float	temp;

  ysize = img->ysize;
  xsize = img->xsize;
  zsize = img->zsize;

  tmax = 0.0;
  tmin = 10000000.0;
  for(z=0;z<img->zsize;z++) {
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE) {
          itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
          temp = 1.0 * itemp;
          } /* if */
        else
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
        if (temp<tmin) tmin = temp;
        if (temp>tmax) tmax = temp;
        }
      }
    }

  img->maxval = tmax;
  img->minval = tmin;

} /* set_maxmin */
