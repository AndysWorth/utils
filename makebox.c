/*********************************************************/
/**	makebox						**/
/**  fills in a box of given two points 		**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-xsize		x size of image 		**/
/**	-ysize		y size of image 		**/
/**	-x1 loc		x location of top left point	**/
/**	-y1 loc		y location of top left point	**/
/**	-x2 loc		x location of bot right point	**/
/**	-y2 loc		y location of bot right point	**/
/**	-value		value to put in circle		**/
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

  int x1,y1,x2,y2;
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
      printf("ERROR: makebox: unknown file type: %s\n",ftypeptr);
      exit(-1);
      } /* else unknown file type */
    } /* else create image file */
  else {
    printf("Come on, either give me an image (-i) or tell me how big\n");
    printf("  it should be (-xsize -ysize).\n");
    exit(-1);
  } /* else */

  /**** read parameter arguments ****/
  if(is_arg("-value",argc,argv)) value = floatval("-value",argc,argv);
  else value = 255.0;
  if(is_arg("-x1",argc,argv)) x1 = intval("-x1",argc,argv);
  else x1 = 128;
  if(is_arg("-y1",argc,argv)) y1 = intval("-y1",argc,argv);
  else y1 = 128;
  if(is_arg("-x2",argc,argv)) x2 = intval("-x2",argc,argv);
  else x2 = 128;
  if(is_arg("-y2",argc,argv)) y2 = intval("-y2",argc,argv);
  else y2 = 128;

  /**** subtract ****/
  box_img(img1,x1,y1,x2,y2,value);

  set_maxmin(img1);

  /**** process as required ****/
  process_img(img1,argc,argv);

  if(is_arg("-o",argc,argv)){
    strcpy(img1->filename,stringval("-o",argc,argv));
    write_img(img1);
  }
}

/*********************************************************/
/**	box_img					**/
/*********************************************************/
box_img(img1,x1,y1,x2,y2,value)
image_type *img1;
int	x1,y1,x2,y2;
float	value;
{

  int x,y,xsize,ysize,ivalue;

  ysize = img1->ysize;
  xsize = img1->xsize;

  ivalue = (int)value;

  /**** subtract ****/
  for(y=y1;y<=y2;y++){
    for(x=x1;x<=x2;x++){
      if(img1->type==IMAGE)
	AREF(img1->data,y,x,xsize) = value; 
      else
	AREF(img1->byte,y,x,xsize) = ivalue; 
      } /* for x */
    } /* for y */
} /* box _img */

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
