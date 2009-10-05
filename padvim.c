/*********************************************************/
/**	padvim						**/
/** pads an image with blank space of value -v <arg>	**/
/** 							**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-x value	x dimension of output image	**/
/**	-y value	y dimension of output image	**/
/**	-z value	z dimension of output image	**/
/**	+x value	add value to current x dim	**/
/**	+y value	add value to current x dim	**/
/**	+z value	add value to current x dim	**/
/**	-xo value	x origin of old in new image	**/
/**	-yo value	y origin of old in new image	**/
/**	-zo value	z origin of old in new image	**/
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
/**	-k  value	add constant			**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-f		convert output to float image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int intval(),xsize,ysize,zsize,xorg,yorg,zorg;
  char *stringval();
  float floatval();
  int is_vector=0;

  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type != IMAGE && img1->type != FILTER && img1->type != BYTE){
    printf("ERROR padvim: image must be of type IMAGE, FILTER, or BYTE\n");
    exit(1);
  }

  /**** set size of padded image ****/
  if(is_arg("-x",argc,argv)) xsize = intval("-x",argc,argv);
  else xsize = img1->xsize;
  if(is_arg("-y",argc,argv)) ysize = intval("-y",argc,argv);
  else ysize = img1->ysize;
  if(is_arg("-z",argc,argv)) zsize = intval("-z",argc,argv);
  else zsize = img1->zsize;
  if(is_arg("+x",argc,argv)) 
    xsize = intval("+x",argc,argv) + img1->xsize;
  if(is_arg("+y",argc,argv)) 
    ysize = intval("+y",argc,argv) + img1->ysize;
  if(is_arg("+z",argc,argv)) 
    zsize = intval("+z",argc,argv) + img1->zsize;

  /**** make necessary conversions ****/
  if(is_arg("-f",argc,argv)) convert_img(img1,IMAGE,1/*scale*/);
  if(img1->type == VECTOR){
    convert_img(img1,VECTOR,1/*scale*/);
    is_vector = 1;
  }

  /**** create padded image ****/
  img2 = make_img(stringval("-o",argc,argv), img1->comment, img1->type,
		  xsize,ysize,zsize);

  /**** set origin in padded image ****/
  if(is_arg("-xo",argc,argv)) xorg = intval("-xo",argc,argv);
  else xorg = (img2->xsize - img1->xsize)/2;
  if(is_arg("-yo",argc,argv)) yorg = intval("-yo",argc,argv);
  else yorg = (img2->ysize - img1->ysize)/2;
  if(is_arg("-zo",argc,argv)) zorg = intval("-zo",argc,argv);
  else zorg = 0;

  /**** pad image ****/
  if(img1->type == IMAGE || img1->type == FILTER)
    pad_fimg(img1,img2,floatval("-v",argc,argv),xorg,yorg,zorg);
  else if(img1->type == BYTE)
    pad_bimg(img1,img2,intval("-v",argc,argv),xorg,yorg,zorg);

  /**** process as required ****/
  process_img(img1,argc,argv);

  /**** display ****/
  if(is_arg("-d",argc,argv)) xdisplay_img(img1,stringval("-d",argc,argv));

  /**** write output ****/
  if(is_arg("-o",argc,argv)) write_img(   img2);
}

/*************************************************************************/
/**	pad_fimg - pad float image					**/
/**									**/
/*************************************************************************/
pad_fimg(img1,img2,val,xorg,yorg,zorg)
image_type *img1,*img2;
float val;
int xorg,yorg,zorg;
{
  register int x,y,z;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR pad_fimg: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR pad_fimg: img2=NULL\n"); exit(1);}

  for(z=0;z<img2->zsize;z++){
    for(y=0;y<img2->ysize;y++){
      for(x=0;x<img2->xsize;x++){
	
	/**** if in img1 and in img2 then copy ****/
	if(z>=zorg && z<zorg+img1->zsize &&
	   y>=yorg && y<yorg+img1->ysize &&
	   x>=xorg && x<xorg+img1->xsize ){
	  AREF3(img2->data,z,y,x,img2->ysize,img2->xsize) =
	    AREF3(img1->data,z-zorg,y-yorg,x-xorg,img1->ysize,img1->xsize);
	  
	  /**** if off img1 but in img2 then pad ****/
	}else{
	  AREF3(img2->data,z,y,x,img2->ysize,img2->xsize) = val;
	}
      }
    }
  }
}

/*************************************************************************/
/**	pad_bimg - pad byte image					**/
/**									**/
/*************************************************************************/
pad_bimg(img1,img2,val,xorg,yorg,zorg)
image_type *img1,*img2;
unsigned char val;
int xorg,yorg,zorg;
{
  register int x,y,z;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR pad_bimg: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR pad_bimg: img2=NULL\n"); exit(1);}

  for(z=0;z<img2->zsize;z++){
    for(y=0;y<img2->ysize;y++){
      for(x=0;x<img2->xsize;x++){
	
	/**** if in img1 and in img2 then copy ****/
	if(z>=zorg && z<zorg+img1->zsize &&
	   y>=yorg && y<yorg+img1->ysize &&
	   x>=xorg && x<xorg+img1->xsize ){
	  AREF3(img2->byte,z,y,x,img2->ysize,img2->xsize) =
	    AREF3(img1->byte,z-zorg,y-yorg,x-xorg,img1->ysize,img1->xsize);
	  
	  /**** if off img1 but in img2 then pad ****/
	}else{
	  AREF3(img2->byte,z,y,x,img2->ysize,img2->xsize) = val;
	}
      }
    }
  }
}
