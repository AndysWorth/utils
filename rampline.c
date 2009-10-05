/********************************************************************

	rampline.c  -  Draws a line between x1,y1 and x2,y2 
		on an image with increasing brightness.

*********************************************************************

required file args:                                    

	-o file		output file

optional file args:

	-i file		input data file

required parameter args:

	-x1 int		starting x location
	-y1 int		starting y location
	-x2 int		ending x location
	-y2 int		ending y location
	-v1 float	starting value of intensity ramp along line
	-v2 float	ending value of intensity ramp along line

optional parameter args: 

	-z  int		z plane location
	-xsize int	xsize
	-ysize int	ysize
	-zsize int	zsize

optional misc. args:

	(none)

********************************************************************/

#include "maineye.h"

int intval();
char *stringval();
float floatval();

main(argc,argv)
int argc;
char **argv;
{
image_type *out_img;
float	v1,v2;
int	xsize,ysize,zsize,x1,y1,x2,y2,z;

  if(is_arg("-i",argc,argv)) 
    out_img = read_img(stringval("-i",argc,argv));

  if(is_arg("-x1",argc,argv)) x1 = intval("-x1",argc,argv);
  else {
    printf("missing argument: -x1\n");
    exit(-1);
    }
  if(is_arg("-y1",argc,argv)) y1 = intval("-y1",argc,argv);
  else {
    printf("missing argument: -y1\n");
    exit(-1);
    }
  if(is_arg("-x2",argc,argv)) x2 = intval("-x2",argc,argv);
  else {
    printf("missing argument: -x2\n");
    exit(-1);
    }
  if(is_arg("-y2",argc,argv)) y2 = intval("-y2",argc,argv);
  else {
    printf("missing argument: -y2\n");
    exit(-1);
    }
  if(is_arg("-z",argc,argv)) z = intval("-z",argc,argv);
  else z = 0;

  if(is_arg("-xsize",argc,argv)) xsize = intval("-xsize",argc,argv);
  else xsize = 256;
  if(is_arg("-ysize",argc,argv)) ysize = intval("-ysize",argc,argv);
  else ysize = 256;
  if(is_arg("-zsize",argc,argv)) zsize = intval("-zsize",argc,argv);
  else zsize = 1;

  if(is_arg("-o",argc,argv)) {
    if(is_arg("-i",argc,argv)) 
      strcpy(out_img->filename,stringval("-o",argc,argv));
    else   
      out_img = make_img(stringval("-o",argc,argv),"",IMAGE,
				xsize,ysize,zsize);
    }

  if(is_arg("-v1",argc,argv)) v1 = floatval("-v1",argc,argv);
  else { printf("missing argument: -v1\n"); exit(-1); }

  if(is_arg("-v2",argc,argv)) v2 = floatval("-v2",argc,argv);
  else { printf("missing argument: -v2\n"); exit(-1); }

  /**** draw on the image ****/
  rampline(x1,y1,x2,y2,z,v1,v2,out_img);

  /**** process as required ****/
  process_img(out_img,argc,argv);

  if(is_arg("-o",argc,argv)) write_img(out_img);

}

/*--------------------------------------------------------
 * 
 * rampline - draws line between two points (from JRW)
 *
 *--------------------------------------------------------*/
rampline(x1,y1,x2,y2,z,v1,v2,out_img)
int	x1,y1,x2,y2,z;
float	v1,v2;
image_type *out_img;
{
int	i,x,y,xsize,ysize;
int	dx,dy,distance;
float	rx,ry,xchange,ychange,rdistance;
float	ichange,the_value;
  
  xsize = out_img->xsize;
  ysize = out_img->ysize;

  dx = x2-x1;
  dy = y2-y1;
  distance = (int)(rdistance = sqrt((float) dx*dx+dy*dy));
  xchange = (float) dx/rdistance;
  ychange = (float) dy/rdistance;
  ichange = (float) (v2-v1)/rdistance;
  rx=(x=x1); 
  ry=(y=y1);
  the_value=v1;
  /** first coordinates **/
  AREF3(out_img->data,z,y,x,ysize,xsize) = the_value;
  for (i=1; i<=distance; i++) {     /** rest of coordinates **/
    x = (rx += xchange) + 0.5;
    y = (ry += ychange) + 0.5;
    AREF3(out_img->data,z,y,x,ysize,xsize) = the_value;
    the_value += ichange;
    }

} /* rampline */
