/*********************************************************

	trsimg - Translate Rotate and Scale image.

   This routine translates rotates, and scales
   the input image.

........................................................................

Required Arguments:

-i file		: input image
-o file		: output image
-oldx num	: current location of image center (x)
-oldy num	: current location of image center (y)
-newx num	: desired location of image center (x)
-newy num	: desired location of image center (y)
-theta num	: desired rotation (in degrees)
-sx num		: desired scale change (x)
-sy num		: desired scale change (x)

Optional Arguments: (none)

*********************************************************/

#include "maineye.h"

/*****************************
 * 
 *  Global Constants
 *
 *****************************/

/*****************************
 * 
 *  Global variables
 *
 *****************************/

image_type 	*i_img, *o_img;
int 		xsize, ysize;
float 		oldx, oldy, newx, newy, theta, sx, sy;

/*--------------------------------------------------------
 * 
 * main - reads arguments and initializes
 *
 *--------------------------------------------------------*/
main(argc,argv)
{
  int intval();
  char *stringval();
  float floatval();

  /**** read the input files ****/

  if(is_arg("-i",argc,argv)) {
    i_img = read_img(stringval("-i",argc,argv));
    if(i_img->type == BYTE) convert_img(i_img,IMAGE,1/*scale*/);
    } /* if -i */
  else fprintf(stderr,
    "trsimg: ERROR: missing input filename: -i\n");

  if(is_arg("-o",argc,argv)) {
    o_img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
	IMAGE,i_img->xsize,i_img->ysize,i_img->zsize);
    } /* if -o */
  else fprintf(stderr,
    "trsimg: ERROR: missing input filename: -o\n");

  /* read other required arguments */
  if(is_arg("-oldx",argc,argv)) oldx = floatval("-oldx",argc,argv);
  else printf("ERROR (trsimg.c): -oldx required\n");
  if(is_arg("-oldy",argc,argv)) oldy = floatval("-oldy",argc,argv);
  else printf("ERROR (trsimg.c): -newy required\n");
  if(is_arg("-newx",argc,argv)) newx = floatval("-newx",argc,argv);
  else printf("ERROR (trsimg.c): -newx required\n");
  if(is_arg("-newy",argc,argv)) newy = floatval("-newy",argc,argv);
  else printf("ERROR (trsimg.c): -newy required\n");
  if(is_arg("-theta",argc,argv)) theta = floatval("-theta",argc,argv);
  else printf("ERROR (trsimg.c): -theta required\n");
  if(is_arg("-sx",argc,argv)) 	 sx =    floatval("-sx",argc,argv);
  else { 
    printf("ERROR (trsimg.c): -sx required\n");
    printf("ignore that error\n");
    sx = 1.0;
    }
  if(is_arg("-sy",argc,argv)) 	 sy =    floatval("-sy",argc,argv);
  else { 
    printf("ERROR (trsimg.c): -sy required\n");
    printf("ignore that error\n");
    sy = 1.0;
    }

  if(is_arg("-defaults",argc,argv)) {
    i_img = read_img("results/pwtest.vim");
    o_img = make_img("results/tr.vim","",
	IMAGE,i_img->xsize,i_img->ysize,i_img->zsize);
    oldx = 32;
    oldy = 32;
    newx = 28;
    newy = 28;
    theta = 5.0;
    sx = 1.0;
    sy = 1.0;
    }

  /* initialize */
  xsize = i_img->xsize;
  ysize = i_img->ysize;

  do_it();

  /**** process image ****/
  process_img(o_img,argc,argv);

  /**** write out result ****/
  if(is_arg("-o",argc,argv)) write_img(o_img);
  if(is_arg("-defaults",argc,argv)) write_img(o_img);

} /* main */

/*--------------------------------------------------------
 * 
 * do_it - trsimg
 *
 *--------------------------------------------------------*/

do_it()
{
int	x,y,xl,xh,yl,yh;
double	xp,yp,z1,z2,z3,z4,za,zb,zp;
double	cosT, sinT, cosTsq, sinTsq, rtheta;

  /* convert theta to radians (code stolen from Khoros) */
    rtheta = (double)theta * 3.141592654 / 180.0;
    cosT = cos(rtheta);
    sinT = sin(rtheta);
    if (theta == 90.0) {
      cosT = 0.0; sinT = 1.0; } /* if */
    else if (theta == -90.0) {
      cosT = 0.0; sinT = -1.0; } /* if */
    else if (theta == 180.0 || theta == -180.0) {
      cosT = -1.0; sinT = 0.0; } /* if */
    else if (theta == 360.0 || theta == -360.0) {
      cosT = 1.0; sinT = 0.0; } /* if */
    cosTsq = cosT*cosT;
    sinTsq = sinT*sinT;

  /* for each pixel in this output image */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){

      /* calculate where this point is in the input image */
      /* see below for the derivation of these equations */
      xp = cosT*(double)x/((cosTsq + sinTsq)*(double)sx) + (double)oldx - 
        cosT*(double)newx/((cosTsq + sinTsq)*(double)sx) + 
        sinT*(double)y/((cosTsq + sinTsq)*(double)sx) - 
        sinT*(double)newy/((cosTsq + sinTsq)*(double)sx);

      yp = -(sinT*(double)x/((cosTsq + sinTsq)*(double)sy)) + 
         sinT*(double)newx/((cosTsq + sinTsq)*(double)sy) + 
         cosT*(double)y/((cosTsq + sinTsq)*(double)sy) + (double)oldy - 
         cosT*(double)newy/((cosTsq + sinTsq)*(double)sy);

      /* interpolate between the nearest 4 points in the input image */
      /* the following bilinear interpolation stolen from Khoros */
      yl = floor(yp);
      yh = yl+1;
      xl = floor(xp);
      xh = xl+1;
      if (xp >= 0 && xp < xsize &&
          yp >= 0 && yp < ysize &&
          yl >= 0 && yl < ysize &&
          yh >= 0 && yh < ysize &&
          xl >= 0 && xl < xsize &&
          xh >= 0 && xh < xsize) {
        z1 = (double)AREF(i_img->data,yl,xl,xsize);
        z2 = (double)AREF(i_img->data,yh,xl,xsize);
        z3 = (double)AREF(i_img->data,yh,xh,xsize);
        z4 = (double)AREF(i_img->data,yl,xh,xsize);
        za = z1*((double)xh-xp)+z4*(xp-(double)xl);
        zb = z2*((double)xh-xp)+z3*(xp-(double)xl);
        zp = za*(yh-yp)+zb*(yp-yl);
        AREF(o_img->data,y,x,xsize) = zp;
	} /* if in range */

      } /* for x */
    } /* for y */

} /* do_it */

/*
.....................................................................

Mathematica was used to derive the equations:

Tr = {{1,0,0},{0,1,0},{Dx,Dy,1}}
Sc = {{Sx,0,0},{0,Sy,0},{0,0,1}}
Ro = {{cosT,sinT,0},{-sinT,cosT,0},{0,0,1}}
Tr1 = {{1,0,0},{0,1,0},{-x1,-y1,1}}
Tr2 = {{1,0,0},{0,1,0},{x2,y2,1}}
Tr1 . Sc . Ro . Tr2 
{x,y,1} . % 
 
{xp == cosT Sx x - cosT Sx x1 + x2 - sinT Sy y + sinT Sy y1,
yp == sinT Sx x - sinT Sx x1 + cosT Sy y - cosT Sy y1 + y2} 
 
Solve[%,x,y]
%[[1]]
CForm[%] 
Solve[%,y,x]
%[[1]]    
CForm[%]
.....................................................................
*/
