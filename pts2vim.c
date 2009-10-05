/*********************************************************/
/**	pts2vim.c					**/
/**							**/
/**	Opens a data file of points x y x y ... and	**/
/**	draws them on a vim image			**/
/**							**/
/**	-i file		input data file			**/
/**	-o file		output file			**/
/**	-x int		xsize				**/
/**	-y int		ysize				**/
/**	-xs float	scale x data points by this	**/
/**	-ys float	scale y data points by this	**/
/**	-v float	value to assign to each pixel	**/
/**			given in the data file		**/
/**							**/
/*********************************************************/

#include "maineye.h"

int intval();
char *stringval();
float floatval();

main(argc,argv)
int argc;
char **argv;
{
image_type *out_img;
float	the_value,xs,ys;
char	fname[80];
int	x,y,z;


  if(is_arg("-i",argc,argv)) strcpy(fname,stringval("-i",argc,argv));

  if(is_arg("-x",argc,argv)) x = intval("-x",argc,argv);
  else x = 256;
  if(is_arg("-y",argc,argv)) y = intval("-y",argc,argv);
  else y = 256;
  z = 1;

  if(is_arg("-o",argc,argv)) 
    out_img = make_img(stringval("-o",argc,argv),"",IMAGE,x,y,z);

  if(is_arg("-v",argc,argv)) the_value = floatval("-v",argc,argv);
  if(is_arg("-xs",argc,argv)) xs = floatval("-xs",argc,argv);
  else xs = 1.0;
  if(is_arg("-ys",argc,argv)) ys = floatval("-ys",argc,argv);
  else ys = 1.0;

  /**** print the image ****/
  points2vim(fname,the_value,xs,ys,out_img);

  /**** process as required ****/
  process_img(out_img,argc,argv);

  if(is_arg("-o",argc,argv)) write_img(out_img);

}

/*************************************************************************/
/**	points2vim							**/
/*************************************************************************/
points2vim(fname,the_value,xs,ys,out_img)
char	*fname;
float	the_value,xs,ys;
image_type *out_img;
{
FILE	*iptr;
int	x,y,ox,oy,xsize,ysize;
  
  xsize = out_img->xsize;
  ysize = out_img->ysize;

  iptr = fopen(fname,"r");

  while(fscanf(iptr,"%d%d",&x,&y)==2) {
    ox = x; oy = y;
    x = rint(x * xs);
    y = rint(y * ys);
    if(x<0 || x>=xsize || y<0 || y>=ysize) {
      fprintf(stderr,"ERROR: original data point (%d,%d) scaled to (%d,%d)\n",
				ox,oy,x,y);
      fprintf(stderr,"  is off the image (%d X %d)\n",xsize,ysize);
      } /* if error */
    else 
      AREF(out_img->data,y,x,xsize) = the_value;
    } /* while */

  fclose(iptr);

} /* points2vim */
