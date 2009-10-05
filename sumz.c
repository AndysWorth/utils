/*********************************************************/
/**	sumz						**/
/** Sums up the zplanes of img1 & writes to img2	**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-d		display also			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-b		convert output to byte		**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
/**	-t  val		threshold image at val		**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int arg,intval();
  char *stringval();
  float floatval();

  /**** generate images ****/
  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type == BYTE) convert_img(img1,IMAGE,1/*scale*/);
  img2 = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  IMAGE,img1->xsize,img1->ysize,1);
  /**** sum zplanes ****/
  sumz(img1,img2);

  /**** process image ****/
  process_img(o_img,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img2);
  if(is_arg("-o",argc,argv)) write_img(   img2);
}

/*********************************************************/
/**	sum image z-planes	 			**/
/** sums up all the z-planes in img1 and writes to img2	**/
/*********************************************************/
sumz(img1,img2)
image_type *img1,*img2;
{
  register int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR sumz: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR sumz: img2=NULL\n"); exit(1);}
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  /**** check parameters ****/
  if(	img2->xsize != xsize ||
	img2->ysize != ysize ||
	img2->zsize != 1	){
    printf("ERROR sumz: image dimension mismatch\n");
    exit(1);
  }

  /**** zero-out img2 ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      AREF3(img2->data,0,y,x,ysize,xsize) = 0.0; 
    }
  }

  /**** sum image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img2->data,0,y,x,ysize,xsize) += 
          AREF3(img1->data,z,y,x,ysize,xsize); 
      }
    }
  }
}


