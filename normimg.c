/*********************************************************
	normimg.c

  Makes sure the whole image adds up to 1.0

 -i file	: input image file
 -o file	: output image file

 *********************************************************/

#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int intval();
  char *stringval();
  float floatval();

  /**** open images and filter ****/
  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type == BYTE) convert_img(img1,IMAGE,1/*scale*/);
  img2 = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  IMAGE,img1->xsize,img1->ysize,img1->zsize);

  do_it(img1,img2);

  /**** process image ****/
  process_img(img2,argc,argv);

  /**** write image ****/
  if(is_arg("-o",argc,argv)) write_img(img2);
}

/*********************************************************

  do_it

 *********************************************************/
do_it(img1,img2)
image_type *img1,*img2;
{
  register int x,y,xx,yy,z,z2;
  register float sum,sum_after;
  int xsize,ysize,zsize;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR convolve_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR convolve_img: img2=NULL\n"); exit(1);}
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  /**** check parameters ****/
  if(img2->xsize != xsize ||
     img2->ysize != ysize ||
     img2->zsize != zsize ){
        printf("ERROR normimg: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  sum = 0.0;

  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        sum += AREF3(img1->data,z,y,x,ysize,xsize);
        } /* for x */
      } /* for y */
    } /* for z */

  printf("Sum before normimg: %g\n",sum);
  sum_after = 0.0;

  if(sum != 0.0) {
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          AREF3(img2->data,z,y,x,ysize,xsize) = 
             AREF3(img1->data,z,y,x,ysize,xsize) / sum;
          sum_after += AREF3(img2->data,z,y,x,ysize,xsize);
          } /* for x */
        } /* for y */
      } /* for z */
    } /* if */

  printf("Sum after normimg: %g\n",sum_after);

} /* do_it */
