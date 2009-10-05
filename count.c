/*
	count - counts the number of pixels with a given value
		in an image

required file args:

	-i file		input image files

required parameter args:

	-value <int>	value to look for
	-notequal 	count pixels != value 
*/


#include "maineye.h"

/*****************************
 * 
 *  Main program
 *
 *****************************/
main(argc,argv)
int argc;
char **argv;
{
  int intval();
  char *stringval();
  float floatval();

image_type *img;
int	value;
int	notequal=0;
char	val_str[30];

  /**** read input images ****/
  if(is_arg("-i",argc,argv)) {
    img = read_img(stringval("-i",argc,argv));
    if(img->type!=BYTE) convert_img(img,BYTE,1/*scale*/);
    } /* if */
  else {
    printf("ERROR: input file (-i) required\n");
    exit(1);
    } /* else */

  if(is_arg("-value",argc,argv)) {
    value = intval("-value",argc,argv);
    } /* if */
  else {
    printf("ERROR: -value required\n");
    exit(1);
    } /* else */

  if(is_arg("-notequal",argc,argv)) {
    notequal = -1;
    } /* if */
  else {
    notequal = 0;
    } /* else */

  /**** pick the max pixels in each image ****/
  count(img,value,notequal);

}

/*********************************************************/
/**	count pixels with given value			**/
/*********************************************************/

count(img,value,notequal)
image_type *img;
int	value,notequal;
{
int x,y,z;
int xsize,ysize,zsize;
int sum;

  /**** initialize ****/
  if(img==NULL){printf("ERROR overlap: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  sum = 0;

  /**** doit ****/
  if(notequal) {
    /**** != ****/
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          if(AREF3(img->byte,z,y,x,ysize,xsize)!=value)
	    sum++;
          } /* for x */
        } /* for y */
      } /* for z */
    } /* if notequal */

  else {
    /**** == ****/
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          if(AREF3(img->byte,z,y,x,ysize,xsize)==value)
	    sum++;
          } /* for x */
        } /* for y */
      } /* for z */
    } /* else equal */

  if(notequal) 
    printf("count: (value != %d) %d\n",value,sum);
  else
    printf("count: (value == %d) %d\n",value,sum);
}
