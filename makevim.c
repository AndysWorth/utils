/*********************************************************/
/**	makevim						**/
/** generates a blank image of a certain value		**/
/**							**/
/**	-o file		output image file 		**/
/**	-v value	value 				**/
/**	-x size		image x size			**/
/**	-y size		image y size			**/	
/**	-z size		image z size			**/	
/**	-d		display also			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/

#include "maineye.h"
#include <stdlib.h>


main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int arg,intval();
  char *stringval();
  float floatval();
  int xsize,ysize,zsize;

  /**** initialize dimensions ****/
  if(is_arg("-x",argc,argv)) xsize = intval("-x",argc,argv); else xsize=128;
  if(is_arg("-y",argc,argv)) ysize = intval("-y",argc,argv); else ysize=128;
  if(is_arg("-z",argc,argv)) zsize = intval("-z",argc,argv); else zsize=1;

  /**** create image ****/
  img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		 IMAGE,xsize,ysize,zsize);

  /**** color image ****/
  color_img(img,floatval("-v",argc,argv));

  /**** ramp image ****/
  if(is_arg("-ramp",argc,argv)) ramp_img(img);

  /**** randomize image ****/
  if(is_arg("-rand",argc,argv)) rand_img(img);

  /**** process image ****/
  process_img(img,argc,argv);

  //if(is_arg("-d",argc,argv)) display_img( img);
  if(is_arg("-o",argc,argv)) write_img(   img);
}

/*********************************************************/
/**	color image					**/
/** generates a featureless image of value color	**/
/*********************************************************/
color_img(img,color)
image_type *img;
float color;
{
  register int x,y,z,xsize,ysize,zsize;
  int i,x1,x2,y1,y2;

  /**** initialize ****/
  if(img==NULL){fprintf(stderr,"ERROR color_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** color background ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) = color;
      }
    }
  }
}

/*********************************************************/
/**	rand image					**/
/** adds rand() noise to image				**/
/*********************************************************/
rand_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  int i,x1,x2,y1,y2;
  double drand48();
  void srand48();

  /**** initialize ****/
  if(img==NULL){fprintf(stderr,"ERROR rand_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** rand background ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) *= drand48();
      }
    }
  }
}

/*********************************************************/
/**	ramp image					**/
/** generates a ramp image 				**/
/*********************************************************/
ramp_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  int i,x1,x2,y1,y2;

  /**** initialize ****/
  if(img==NULL){fprintf(stderr,"ERROR ramp_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** ramp ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) = x;
      }
    }
  }
}

