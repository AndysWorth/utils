/*********************************************************/
/**	read_foreign					**/
/** reads in images with foreign data formats		**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-x val		number of cols of pixels	**/
/**	-y val		number of rows of pixels	**/
/**	-z val		number of image planes 		**/
/**	**/
/**	NOTE: this only works for -bpp	 		**/
/**	**/
/**	-skip val	number of bytes header to skip	**/
/**	-bpp  val	number of bytes per pixel	**/
/**	-sbpp2     	load signed 2 byte image 	**/
/**	-shr  val	number of bits to shift right  	**/
/**	-shl  val	number of bits to shift left	**/
/**	-and  val	number to AND each pixel with	**/
/**	-d		display also			**/
/**	-c  string	comment string			**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant			**/
/**	-t  val		threshold image at val		**/
/**	-f		convert output to float image	**/
/*********************************************************/
#include "maineye.h"
#include <stdlib.h>
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();
  int xsize, ysize, skip=0, bpp=1, sbpp2=0, shr=0, shl=0;
  int zsize;
  long and;

  /**** read command line arguments ****/
  xsize = intval("-x",argc,argv);
  ysize = intval("-y",argc,argv);
  zsize = intval("-z",argc,argv);
  if(is_arg("-skip",argc,argv)) skip = intval("-skip",argc,argv);
  if(is_arg("-bpp",argc,argv))  bpp  = intval("-bpp", argc,argv);
  if(is_arg("-sbpp2",argc,argv)) sbpp2  = 1;
  if(is_arg("-shr",argc,argv))  shr  = intval("-shr", argc,argv);
  if(is_arg("-shl",argc,argv))  shl  = intval("-shl", argc,argv);
  if(is_arg("-and",argc,argv))	and  = intval("-and", argc,argv);
  else and = -1;

  /**** create new image ****/
  img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		          BYTE, xsize, ysize, zsize);

  /**** read foreign image ****/
  read_foreign(img,stringval("-i",argc,argv),xsize,ysize,zsize,skip,bpp,sbpp2,shr,shl,and);

  /**** process the image ****/
  process_img(img,argc,argv);

  /**** write output ****/
  if(is_arg("-o",argc,argv)) write_img(img);
}

/*********************************************************/
/**	read foreign					**/
/** reads an image file in a foreign format		**/
/*********************************************************/
read_foreign(img, infile, xsize, ysize, zsize, skip, bpp, sbpp2, shr, shl, and)
image_type *img;
char infile[];
int xsize, ysize, zsize, bpp, sbpp2, shr, shl;
long and;
{
  register int x,y,z;
  FILE *fp;
  char *buff,*cbuff;
  short *usbuff;
  float *fbuff;
  unsigned short *sbuff;
  unsigned int *ibuff;
  int nitems;

  /**** allocate header space ****/
  buff = (char *)malloc((size_t)skip*sizeof(char));
  if(img==NULL)printf("ERROR in read_foreign: cannot allocate image\n");

  /**** open input file ****/
  fp = fopen(infile,"r");
  if(fp==NULL){
    fprintf(stderr,"ERROR read_foreign: can't open input file %s\n",infile);
    exit(1);
  }

  /**** skip header ****/
  if(skip>0){
    nitems = fread(buff,skip,1,fp);
    if(nitems != 1)
      printf("WARNING read_foreign: trouble skipping header\n");
  }

  /**** read signed short data and convert to float ****/
  if(sbpp2 == 1){
    usbuff = (short *)malloc(xsize*ysize*zsize*sizeof(short));
    fread(usbuff, sizeof(short), xsize*ysize*zsize, fp); /* read all images */
    fbuff = (float *)malloc(xsize*ysize*zsize*sizeof(float));
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          AREF3(fbuff,z,y,x,ysize,xsize) = 
	    (float)AREF3(usbuff,z,y,x,ysize,xsize);
        } /* for x */
      } /* for y */
    } /* for z */
    free(usbuff);
    free(img->byte);
    img->byte = 0;
    img->data = fbuff;
    img->type = IMAGE;
  } /* if */

  /**** read char data ****/
  else if(bpp == 1){
    for(z=0;z<zsize;z++){
      cbuff = (char *)malloc(xsize*ysize*sizeof(char));
      fread(cbuff, 1, xsize*ysize, fp); /* read one image at a time */
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          AREF3(img->byte,z,y,x,ysize,xsize) = 
	    ((unsigned char)AREF3(cbuff,0,y,x,ysize,xsize) >> shr << shl) & and;
      free(cbuff);
        } /* for x */
      } /* for y */
    } /* for z */
  } /* else if */

  /**** read short data ****/
  else if(bpp == 2){
    sbuff = (unsigned short *)malloc(xsize*ysize*sizeof(short));
    fread(sbuff, 2, xsize*ysize, fp);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF(img->byte,y,x,xsize) = 
	  ((unsigned short)AREF(sbuff,y,x,xsize) >> shr << shl) & and;
      }
    }
  }

  /**** read int data ****/
  else if(bpp == 4){
    ibuff = (unsigned int *)malloc(xsize*ysize*sizeof(int));
    fread(ibuff, xsize*ysize, 4, fp);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF(img->byte,y,x,xsize) = 
	  ((unsigned short)AREF(ibuff,y,x,xsize) >> shr << shl) & and;
      }
    }
  }

  /**** exit ****/
  fclose(fp);
}




