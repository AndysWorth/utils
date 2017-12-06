void addk_img();
void addint_img();
void swap_bytes();
void flipLeftRight();
void convert_img();
void equalize_img();
void equalize1_img();
void normalize_img();
void normfilt();
void fabs_img();
void filterize_vec();
void grossmoid_img();
void cube_img();
void imagize_vec();
void logistic_img();
void log_img();
void saturate_img();
void scale_img();
void unbias_img();
void thresh_img();
void Thresh_img();
void Thresh_Max_img();
void vectorize_img();
void zoom_img();
void autocrop_img();
void mapOldToNew();
void set_img_box();
int vec_len();

/*****************************************************************/
/**		IMAGE MANIPULATION ROUTINES			**/
/** The following set of routines perform image manipulation	**/
/** functions common to the vision programs in this directory	**/
/*****************************************************************/

#include "maineye.h"
#include <sys/param.h>  /* for MAXPATHLEN */
#include <string.h>
#include <errno.h>
#include <stdlib.h>

unsigned short * readValueMap(char * fname);

/*****************************************************************/
/**	intval							**/
/** returns the int value of the argument indexed by index+1	**/
/*****************************************************************/
int intval(str,argc,argv)
char str[];
int argc;
char *argv[];
{
  int i,index=0;
  for(i=1;i<argc;i++){
    if(strcmp(argv[i],str)==0) index=i;
  }
  if(index>0) sscanf(argv[index+1],"%d",&i);
  else i=0;
  return(i);
}

/*****************************************************************/
/**	floatval						**/
/** returns the float value of the argument indexed by index+1	**/
/*****************************************************************/
float floatval(str,argc,argv)
char str[];
int argc;
char *argv[];
{
  float f;
  int i,index=0;
  for(i=1;i<argc;i++){
    if(strcmp(argv[i],str)==0) index=i;
  }
  if(index>0) sscanf(argv[index+1],"%f",&f);
  else f = 0.0;
  return(f);
}

/*****************************************************************/
/**     octval                                                  **/
/** returns the octal value of the argument indexed by index+1  **/
/*****************************************************************/
int octval(str,argc,argv)
char str[];
int argc;
char *argv[];
{
  int i,index=0;
  for(i=1;i<argc;i++){
    if(strcmp(argv[i],str)==0) index=i;
  }
  if(index>0) sscanf(argv[index+1],"%o",&i);
  else i=0;
  return(i);
}

/*****************************************************************/
/**	is_arg							**/
/** determines wether a command line argument exists in the	**/
/** form of str.						**/
/*****************************************************************/
int
is_arg(str,argc,argv)
char str[];
int argc;
char *argv[];
{
  int i,found=0;
  for(i=1;i<argc;i++){
    if(strcmp(argv[i],str)==0) found=i;
  }
  return(found);
}

/*****************************************************************/
/**	process_img						**/
/*****************************************************************/
void
process_img(img,argc,argv)
image_type *img;
int argc;
char *argv[];
{
  int intval();
  char *stringval();

  int background, xpad, ypad, zpad;
  int clear;

  /**** process image as required ****/
  if(img->type == IMAGE || img->type == FILTER){
    if(is_arg("-t",argc,argv)) thresh_img(  img,floatval("-t",argc,argv));
    if(is_arg("-T",argc,argv)) Thresh_img(  img,floatval("-T",argc,argv));
    if(is_arg("-TM",argc,argv)) Thresh_Max_img( img,floatval("-TM",argc,argv));
    if(is_arg("-m",argc,argv)) scale_img(   img,floatval("-m",argc,argv));
    if(is_arg("-k",argc,argv)) addk_img(    img,floatval("-k",argc,argv));
    if(is_arg("-int",argc,argv)) addint_img(img,intval("-int",argc,argv));
    if(is_arg("-a",argc,argv)) fabs_img(    img);
    if(is_arg("-s",argc,argv)) saturate_img(img,floatval("-s",argc,argv));
    if(is_arg("-u",argc,argv)) unbias_img(img,floatval("-u",argc,argv));
    if(is_arg("-l",argc,argv))
      logistic_img(img,floatval("-l",argc,argv),floatval("-v",argc,argv));
    if(is_arg("-log",argc,argv))
      log_img(img,floatval("-l",argc,argv),floatval("-v",argc,argv));
    if(is_arg("-gr",argc,argv))
      grossmoid_img(img,floatval("-gr",argc,argv));
    if(is_arg("-cube",argc,argv))
      cube_img(img);
    if(is_arg("-e",argc,argv)) equalize_img(img);
    if(is_arg("-n",argc,argv)) 
      normalize_img(img,floatval("-n",argc,argv));
    if(is_arg("-normfilt",argc,argv)) normfilt(img);
    if(is_arg("-elo",argc,argv) && !is_arg("-ehi",argc,argv))
      equalize1_img(img, floatval("-elo",argc,argv), HIVAL);
    if(is_arg("-ehi",argc,argv) && !(is_arg("-elo",argc,argv)))
      equalize1_img(img, LOVAL, floatval("-ehi",argc,argv));
    if(is_arg("-elo",argc,argv) && is_arg("-ehi",argc,argv))
      equalize1_img(img, floatval("-elo",argc,argv),
		         floatval("-ehi",argc,argv));
    if(is_arg("-fliplr",argc,argv))
      flipLeftRight(img);
  }

  if(is_arg("-autocrop",argc,argv)) {
    if(is_arg("-background",argc,argv))
      background = intval("-background",argc,argv);
    else
      background = 0;
    if(is_arg("-xpad",argc,argv)) xpad = intval("-xpad",argc,argv);
    else                          xpad = 0;
    if(is_arg("-ypad",argc,argv)) ypad = intval("-ypad",argc,argv);
    else                          ypad = 0;
    if(is_arg("-zpad",argc,argv)) zpad = intval("-zpad",argc,argv);
    else                          zpad = 0;
    autocrop_img(img,background,xpad,ypad,zpad);
    }

  if(is_arg("-Z",argc,argv)) zoom_img(img,floatval("-Z",argc,argv));
  if(is_arg("-b",argc,argv)) convert_img( img,BYTE,1/*scale*/);
  if(is_arg("-c",argc,argv)) strcpy(img->comment,stringval("-c",argc,argv));
  if(is_arg("-o",argc,argv)) strcpy(img->filename,stringval("-o",argc,argv));

  /**** convert ****/
  if(is_arg("-vec",argc,argv)) convert_img(img,VECTOR,1/*scale*/);
  if(is_arg("-bim",argc,argv))      convert_img(img,BYTE,1/*scale*/);
  if(is_arg("-ubim",argc,argv))     convert_img(img,BYTE,0/*don't scale*/);
  if(is_arg("-vim",argc,argv))      convert_img(img,IMAGE,1/*scale*/);
  if(is_arg("-img",argc,argv))      convert_img(img,BRAIN,1/*scale*/); 
		/* .img will be converted to 16-bit when it is written */

  if(is_arg("-swapbytes",argc,argv) || is_arg("-sb",argc,argv))
    swap_bytes(img);

  if(is_arg("-map",argc,argv)) {
    clear = 0;
    if(is_arg("-clear",argc,argv)) 
      clear = 1;
    mapOldToNew(img, readValueMap(stringval("-map",argc,argv)),clear);
  } // -map

  if(is_arg("-box",argc,argv)) {
    float value = 0.0;
    int xmin = 0; int xmax = 0; 
    int ymin = 0; int ymax = 0; 
    int zmin = 0; int zmax = 0;
    if(is_arg("-value",argc,argv)) value = intval("-value",argc,argv);
    if(is_arg("-xmin",argc,argv)) xmin = intval("-xmin",argc,argv);
    if(is_arg("-xmax",argc,argv)) xmax = intval("-xmax",argc,argv);
    if(is_arg("-ymin",argc,argv)) ymin = intval("-ymin",argc,argv);
    if(is_arg("-ymax",argc,argv)) ymax = intval("-ymax",argc,argv);
    if(is_arg("-zmin",argc,argv)) zmin = intval("-zmin",argc,argv);
    if(is_arg("-zmax",argc,argv)) zmax = intval("-zmax",argc,argv);
    set_img_box(img,value,xmin,xmax,ymin,ymax,zmin,zmax);
  }

} // process_img()

/*********************************************************/
/**	addk image					**/
/** adds a constant value to an image			**/
/*********************************************************/
void
addk_img(img,k)
image_type *img;
float k;
{
  register int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR addk_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** add constant ****/
  if(img->type == IMAGE || img->type == FILTER){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  AREF3(img->data,z,y,x,ysize,xsize) += k;
	}
      }
    }
  }else if(img->type == VECTOR){
    for(x=0;x<vec_len(img);x++){
      *(img->data + x) += k;
    }
  }
}

/*********************************************************/
/**	addint image					**/
/** adds a constant value to an image			**/
/*********************************************************/
void
addint_img(img,k)
image_type *img;
int k;
{
  register int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR addint_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** add constant ****/
  if(img->type == BRAIN ){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  AREF3(img->byte,z,y,x,ysize,xsize) += k;
	}
      }
    }
  }else if(img->type == VECTOR){
    for(x=0;x<vec_len(img);x++){
      *(img->data + x) += k;
    }
  }
}


/*********************************************************/
/**	check_img					**/
/** checks the image header file			**/
/*********************************************************/
void
check_img(img,str)
image_type *img;
char str[];
{

  /**** print the header information ****/
  printf("===== %s =====\n",str);
  printf("filename: %s\n",img->filename);
  printf("comment:  %s\n",img->comment);
  printf("type:     ");
  if(img->type == IMAGE)  printf("IMAGE\n");
  if(img->type == FILTER) printf("FILTER\n");
  if(img->type == BYTE)   printf("BYTE\n");
  if(img->type == VECTOR) printf("VECTOR length=%d\n",*img->byte);
  printf("xsize:    %d\n",img->xsize);
  printf("ysize:    %d\n",img->ysize);
  printf("zsize:    %d\n",img->zsize);
  printf("maxval:   %f\n",img->maxval);
  printf("minval:   %f\n",img->minval);
}

/*********************************************************/
/**	copy image					**/
/** copies data from img1 to img2. This routine		**/
/** assumes header information has been initialized.	**/
/*********************************************************/
void
copy_img(img1,img2)
image_type *img1,*img2;
{
  register int x,xsize,ysize,zsize;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR copy_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR copy_img: img2=NULL\n"); exit(1);}
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  /**** check parameters ****/
  if(	xsize != img2->xsize ||
	ysize != img2->ysize ||
	zsize != img2->zsize	){
    printf("ERROR copy_img: image dimension mismatch\n");
    exit(1);
  }

  /**** image to image ****/
  if(img1->type != BYTE && img2->type != BYTE) goto imgcopy;

  /**** byte to byte ****/
  if(img1->type == BYTE && img2->type == BYTE) goto bytcopy;

  /**** image to byte ****/
  if(img1->type != BYTE && img2->type == BYTE){
    convert_img(img2,IMAGE,1/*scale*/);
    goto imgcopy;
  }
  
  /**** byte to image ****/
  if(img1->type == BYTE && img2->type != BYTE){
    convert_img(img1,IMAGE,1/*scale*/);
    goto imgcopy;
  }

imgcopy:
  for(x=0;x<xsize*ysize*zsize;x++){
    *(img2->data+x) = *(img1->data+x);
  }
  return;

bytcopy:
  for(x=0;x<xsize*ysize*zsize;x++){
    *(img2->byte+x) = *(img1->byte+x);
  }
  return;

}

/*********************************************************/
/**	swap_bytes					**/
/** changes integer order from big <-> little endian	**/
/*********************************************************/
void
swap_bytes(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;

  char  *b_data;
  int   num_bytes;
  int   num_things;
  char  one_byte;
  char  *b_ptr;
  int   half_num_bytes, iindex, jindex;

/*
  register float *tmpFloatPtr;
  register unsigned char *tmpBytePtr;
  unsigned char 	*saveBytePtr;
  unsigned short	*tmpShortPtr, *endShortPtr;
  float *endFloatPtr;
  unsigned char *endBytePtr;
  int tmpInt;
  float scaleFact,temp,maxval,minval;
*/

  /**** initialize ****/
  if(img==NULL){printf("ERROR swap_bytes: img=NULL\n"); exit(1);}

  if(img->type == BYTE) {
    printf("WARNING swap_bytes: no need to swap single bytes\n"); 
    return;
    }

  if((img->type == IMAGE) || (img->type == FILTER)) {
    printf("ERROR swap_bytes: can't do floats yet\n"); exit(1);}

  if(img->type == VECTOR) {
    printf("ERROR swap_bytes: can't do vectors yet\n"); exit(1);}
  
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  num_things = xsize*ysize*zsize;

  if(img->type == BRAIN) {
    num_bytes = 2;
    b_data = (char*)img->byte;
    }

  if((num_bytes!=1) && (num_bytes%2 != 0))
    fprintf(stderr,"WARNING swap_bytes(): Why is num_bytes=%d not even?\n",
            num_bytes);

  // Do the actual swapping
  half_num_bytes = num_bytes/2;
  b_ptr = b_data;

  /* for each thing */
  for(jindex=0; jindex<num_things; jindex++) {

    /* swap one thing */
    for(iindex=0; iindex<half_num_bytes; iindex++) {
      one_byte = *(b_ptr+iindex);
      *(b_ptr+iindex) = *(b_ptr+num_bytes-iindex-1);
      *(b_ptr+num_bytes-iindex-1) = one_byte;
    } /* for iindex */

    b_ptr += num_bytes;
  } /* for jindex */

}

/*********************************************************/
/**	flipLeftRight					**/
/** copies left side to right side of image and r->l    **/
/*********************************************************/
void
flipLeftRight(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  float tempValue;
  int halfxsize, antix;

  printf("flippy!\n");

  /****    check   ****/
  if(img==NULL){printf("ERROR flipLeftRight: img=NULL\n"); exit(1);}
  if(img->type != IMAGE) {
    printf("ERROR flipLeftRight: I only understand floating point!\n"); 
    exit(1);
  }

  /**** initialize ****/
  xsize = img->xsize; // columns
  ysize = img->ysize; // rows
  zsize = img->zsize; // slices

  halfxsize = xsize / 2;  // integer division!

  /**** do the flippy flip left to right ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<halfxsize;x++){
	antix = xsize-1-x;
        tempValue = AREF3(img->data,z,y,x,ysize,xsize);
        AREF3(img->data,z,y,x,ysize,xsize) =
          AREF3(img->data,z,y,antix,ysize,xsize);
        AREF3(img->data,z,y,antix,ysize,xsize) = tempValue;
      }
    }
  }
}


/*********************************************************/
/**	convert_img					**/
/** converts images from one type to another		**/
/*********************************************************/
void
convert_img(img,type,do_scale)
image_type *img;
int type, do_scale;
{
  int x,y,z,xsize,ysize,zsize;
  register float *tmpFloatPtr;
  register unsigned char *tmpBytePtr;
  unsigned char 	*saveBytePtr;
  unsigned short	*tmpShortPtr, *endShortPtr;
  float *endFloatPtr;
  unsigned char *endBytePtr;
  int tmpInt;
  float scaleFact,temp,maxval,minval;

  /**** initialize ****/
  if(img==NULL){printf("ERROR convert_img: img=NULL\n"); exit(1);}
  if(type!=IMAGE && type!=FILTER && type!=BYTE && 
	type !=VECTOR && type !=BRAIN){
    printf("ERROR convert_img: illegal type %d\n",type); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** image to filter ****/
  if(img->type == IMAGE && type == FILTER){
    img->type = type;
    return;
  }

  /**** filter to image ****/
  if(img->type == FILTER && type == IMAGE){

    return;
  }

  /**** byte to byte ****/
  if(img->type == BYTE && type == BYTE) return;

  /**** image to byte ****/
  if(img->type == IMAGE && type == BYTE){
    img->byte = 	
      (unsigned char*)malloc(xsize*ysize*zsize*sizeof(unsigned char));

    /**** find data range ****/
    tmpFloatPtr = img->data;
    endFloatPtr = tmpFloatPtr + xsize*ysize*zsize;
    maxval = minval = *tmpFloatPtr++;
    while (tmpFloatPtr < endFloatPtr) {
      if(*tmpFloatPtr>maxval) maxval = *tmpFloatPtr;
      if(*tmpFloatPtr<minval) minval = *tmpFloatPtr;
      tmpFloatPtr++;
    }
    img->maxval = maxval;
    img->minval = minval;
    
    tmpFloatPtr = img->data;
    endFloatPtr = tmpFloatPtr + xsize*ysize*zsize;
    tmpBytePtr = img->byte;
    scaleFact = 256.0 / (maxval-minval);

    while (tmpFloatPtr < endFloatPtr) {
      if(do_scale)
        tmpInt = (*tmpFloatPtr++ - minval) * scaleFact;
      else { /* don't scale */
        if(*tmpFloatPtr<0)        tmpInt = 0;
	else if(*tmpFloatPtr>255) tmpInt = 255;
	else 			  tmpInt = (char)rint(*tmpFloatPtr);
        tmpFloatPtr++;	/* advance pointer */
	}  /* else */
      if (tmpInt == 256) tmpInt = 255;
      *tmpBytePtr++ = tmpInt;
    }
    img->type = type;
    free(img->data);
    return;
  }

  /**** filter to byte ****/
  if(img->type == FILTER && type == BYTE){
    img->byte = 
      (unsigned char*)malloc(xsize*ysize*zsize*sizeof(unsigned char));
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  temp = AREF3(img->data,z,y,x,ysize,xsize);
	  AREF3(img->byte,z,y,x,ysize,xsize) = 
	    (int)temp + MAPOFFSET;
        }
      }
    }
    img->type = type;
    free(img->data);
    return;
  }

  /**** byte to image ****/
  if(img->type == BYTE && type == IMAGE){
    img->data = (float *)malloc(xsize*ysize*zsize*sizeof(float));

    tmpFloatPtr = img->data;
    tmpBytePtr = img->byte;
    endBytePtr = tmpBytePtr + xsize*ysize*zsize;

    while (tmpBytePtr < endBytePtr) {
      *tmpFloatPtr++ = (float)*tmpBytePtr++;
    }
    img->type = type;
    free(img->byte);
    return;
  }

  /**** brain to image ****/
  if(img->type == BRAIN && type == IMAGE){
    img->data = (float *)malloc(xsize*ysize*zsize*sizeof(float));

    tmpFloatPtr = img->data;
    tmpShortPtr = (unsigned short *)img->byte;
    endShortPtr = tmpShortPtr + xsize*ysize*zsize;

    while (tmpShortPtr < endShortPtr) {
      *tmpFloatPtr++ = (float)*tmpShortPtr++;
    }
    img->type = type;
    free(img->byte);
    return;
  }

  /**** image to vector ****/
  if(img->type == IMAGE && type == VECTOR){
    vectorize_img(img);
  }

  /**** filter to vector ****/
  if(img->type == FILTER && type == VECTOR){
    vectorize_img(img);
  }

  /**** vector to image ****/
  if(img->type == VECTOR && type == IMAGE){
    imagize_vec(img);
  }
  
  /**** vector to filter ****/
  if(img->type == VECTOR && type == FILTER){
    filterize_vec(img);
  }

  if(type == BRAIN && ((img->type == VECTOR) || (img->type == FILTER))) {
    fprintf(stderr,"ERROR: convert_img: I don't know how to convert ");
    if(img->type == VECTOR) fprintf(stderr,"VECTOR");
    else if(img->type == FILTER) fprintf(stderr,"FILTER");
    fprintf(stderr," to BRAIN yet!\n");
    exit(1);
    }  /* if */

  /**** byte to brain ****/
  if(img->type == BYTE && type == BRAIN){

    tmpBytePtr = saveBytePtr = img->byte;
    endBytePtr = tmpBytePtr + xsize*ysize*zsize;

    img->byte = 	/* get space for shorts but put it in byte ptr */
      (unsigned char *)malloc(xsize*ysize*zsize*sizeof(short));
    tmpShortPtr = (unsigned short *)img->byte;

    while (tmpBytePtr < endBytePtr) {
      *tmpShortPtr++ = *tmpBytePtr++;
    }
    img->type = type;
    free(saveBytePtr);
    return;
    } /* byte to brain */

  /**** image to brain ****/
  if(img->type == IMAGE && type == BRAIN){
    img->byte = 	
      (unsigned char *)malloc(xsize*ysize*zsize*sizeof(short));

    /**** find data range ****/
    tmpFloatPtr = img->data;
    endFloatPtr = tmpFloatPtr + xsize*ysize*zsize;
    maxval = minval = *tmpFloatPtr++;
    while (tmpFloatPtr < endFloatPtr) {
      if(*tmpFloatPtr>maxval) maxval = *tmpFloatPtr;
      if(*tmpFloatPtr<minval) minval = *tmpFloatPtr;
      tmpFloatPtr++;
    }
    img->maxval = maxval;
    img->minval = minval;
    
    if((maxval > 65535) || (minval < -32767)) { /* then compress range */
      fprintf(stderr,"WARNING: convert_img: compressing range\n");
      fprintf(stderr,"old max: %g \t old min: %g\n",maxval,minval);
      scaleFact = 65535.0 / (maxval-minval);
      } /* if compressing range */
    else scaleFact = 1.0;

    tmpFloatPtr = img->data;
    endFloatPtr = tmpFloatPtr + xsize*ysize*zsize;
    tmpShortPtr = (unsigned short*)img->byte;

    while (tmpFloatPtr < endFloatPtr) {
      *tmpShortPtr++ = (unsigned short)rint(
				(*tmpFloatPtr++ - minval) * scaleFact);
      } /* while */

    img->type = type;
    free(img->data);
    return;
  }

}

/*********************************************************/
/**	equalize image					**/
/** equalizes the data in img to range[LOVAL - HIVAL]	**/
/*********************************************************/
void
equalize_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  float maxval,minval;
  register float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR equalize_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** find data range ****/
  maxval = minval = AREF3(img->data,0,0,0,ysize,xsize); 
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
        if(temp>maxval) maxval = temp;
        if(temp<minval) minval = temp; 
      }
    }
  }
  img->maxval = maxval;
  img->minval = minval;

  /**** equalize image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) = 
            (AREF3(img->data,z,y,x,ysize,xsize)-minval) * 
		(HIVAL-LOVAL)/(maxval-minval) + LOVAL;
      }
    }
  }
}

/*********************************************************/
/**	equalize1 image					**/
/** equalizes the data in img to range[loval - hival]	**/
/*********************************************************/
void
equalize1_img(img,loval,hival)
image_type *img;
float loval,hival;
{
  register int x,y,z,xsize,ysize,zsize;
  float maxval,minval;
  register float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR equalize1_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** find data range ****/
  maxval = minval = AREF3(img->data,0,0,0,ysize,xsize); 
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
        if(temp>maxval) maxval = temp;
        if(temp<minval) minval = temp; 
      }
    }
  }
  img->maxval = maxval;
  img->minval = minval;

  /**** equalize1 image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) = 
            (AREF3(img->data,z,y,x,ysize,xsize)-minval) * 
		(hival-loval-1)/(maxval-minval) + loval;
      }
    }
  }
}

/*********************************************************/
/**     normalize image                                 **/
/** normalize the data in img to range[max - min = val] **/
/*********************************************************/
void
normalize_img(img,val)
image_type *img;
float val;
{
  register int x,y,z,xsize,ysize,zsize;
  float maxval,minval;
  register float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR alize_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** find data range ****/
  maxval = minval = AREF3(img->data,0,0,0,ysize,xsize);
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
        if(temp>maxval) maxval = temp;
        if(temp<minval) minval = temp;
      }
    }
  }
  img->maxval = maxval;
  img->minval = minval;
  temp = val/(maxval - minval);

  /**** normalize image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) *= temp;
      }
    }
  }
}

/*********************************************************/
/**	normfilt					**/
/** normalizes the filter to ensure that each z-plane	**/
/** has the same total energy.  This is particularly	**/
/** important for small oriented filters, otherwise the	**/
/** vert- & horiz filters are too strong		**/
/*********************************************************/
void
normfilt(filt)
image_type *filt;
{
  int x,y,z,xsize,ysize,zsize;
  float *sum,temp;
  
  /**** initialize ****/
  if(filt==NULL){printf("ERROR normfilt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  sum = (float*)malloc(zsize*sizeof(float));
  
  /**** sum up positive values in each z-plane ****/
  for(z=0;z<zsize;z++){
    *(sum+z) = 0.0;
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(filt->data,z,y,x,ysize,xsize);
        if(temp>0.0) *(sum+z) += AREF3(filt->data,z,y,x,ysize,xsize);
      }
    }
  }
  
  /**** normalize the filter ****/
  for(z=0;z<zsize;z++){
    temp = (*sum)/(*(sum+z));
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(filt->data,z,y,x,ysize,xsize) *= temp;
      }
    }
  }
  
}


/*********************************************************/
/**	fabs image					**/
/** converts image to absolute value of image           **/
/*********************************************************/
void
fabs_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR absolute_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** compute absolute value ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) =
	 fabs(AREF3(img->data,z,y,x,ysize,xsize));
      }
    }
  }
}

/*************************************************************************/
/**	filterize_vec							**/
/** converts a vector data structure to a filter       			**/
/*************************************************************************/
void
filterize_vec(vector)
image_type *vector;
{
  imagize_vec(vector);
  vector->type = FILTER;
}

/*****************************************************************/
/**	free image						**/
/** de-allocates an image					**/
/*****************************************************************/
void
free_img(img)
image_type *img;
{
  if(img->type == IMAGE || img->type == FILTER){
    free(img->data);
  }else if(img->type == BYTE){
    free(img->byte);
  }else if(img->type == VECTOR){
    free(img->data);
    free(img->byte);
  }else{
    printf("ERROR free_img: illegal image type %d\n",img->type);
    exit(1);
  }
  free(img);
}


/*********************************************************/
/**	grossmoid image					**/
/** applies a Grossbergian sigmoid to the pixel values	**/
/** after scaling with val; high val tends to saturate, **/
/** low val tends to quench.				**/
/** Negative values are computed just like positive ones**/
/** then multiplied by -1 for a symmetrical negative	**/
/** grossmoid effect.  To saturate negative values to	**/
/** zero, use -t 0.0					**/
/*********************************************************/
void
grossmoid_img(img,val)
image_type *img;
float val;
{
  register int x,y,z,xsize,ysize,zsize;
  float temp,sign;

  /**** initialize ****/
  if(img==NULL){printf("ERROR grossmoid_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** compute grossmoid value ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
	if(temp >= 0.0) sign = 1.0; else sign = -1.0;
        AREF3(img->data,z,y,x,ysize,xsize) = 
	   val*temp*temp/(1.0 + val*temp*temp) * HIVAL * sign;
      }
    }
  }
}

/*********************************************************/
/**	cube image					**/
/** cube all pixel values				**/
/*********************************************************/
void
cube_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR cube_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** compute cube value ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
         temp = AREF3(img->data,z,y,x,ysize,xsize);
         AREF3(img->data,z,y,x,ysize,xsize) = temp * temp * temp;
      }
    }
  }
}

/*************************************************************************/
/**	imagize_vec							**/
/** converts a vector data structure to an image			**/
/*************************************************************************/
void
imagize_vec(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;
  float *new_data;
  int i;
  
  /**** initialize ****/
  if(img==NULL){printf("ERROR imagize_vec: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** allocate new data array ****/
  new_data = (float*)calloc(xsize*ysize*zsize,sizeof(float));

  /**** copy vector data into image data ****/
  for(i=0;i<vec_len(img);i++){
    x = *(img->byte+(i*3)+1);
    y = *(img->byte+(i*3)+2);
    z = *(img->byte+(i*3)+3);
    AREF3(new_data, z, y, x, ysize, xsize) = *(img->data+i);
  }

  /**** switch the pointers and update the header ****/
  free(img->byte);
  free(img->data);
  img->data = new_data;
  img->type = IMAGE;
}

/*************************************************************************/
/**	logistic_img							**/
/** applies a logistic (sigmoid) function to the pixel values		**/
/** mapping them to the range 0 - HIVAL       				**/
/** sigval governs the steepness of the sigmoid (big = steep)		**/
/** midval sets the middle point of the sigmoid				**/
/*************************************************************************/
void
logistic_img(img,sigval,midval)
image_type *img;
float sigval,midval;
{
  float normval,scale;
  int x,y,z,xsize,ysize,zsize;
  
  /**** initialize ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  scale = 5.0*sigval/(img->maxval - midval);
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){    
	normval = AREF3(img->data,z,ysize-y-1,x,ysize,xsize) - midval;
	AREF3(img->data,z,ysize-y-1,x,ysize,xsize) =
	  1.0/(1.0+exp(-(normval*scale))) * HIVAL;
      }
    }
  }
}  

/*************************************************************************/
/**	log_img								**/
/*************************************************************************/
void
log_img(img,sigval,midval)
image_type *img;
float sigval,midval;
{
  float normval,scale;
  int x,y,z,xsize,ysize,zsize;
  
  /**** initialize ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){    
	if(AREF3(img->data,z,y,x,ysize,xsize) > 0.0)
	  AREF3(img->data,z,y,x,ysize,xsize) =
            log(AREF3(img->data,z,y,x,ysize,xsize)) / log(2.0);
      }
    }
  }
}  

/*********************************************************/
/**	make image (or filter or vector)		**/
/*********************************************************/
image_type *make_img(file,comment,type,xsize,ysize,zsize)
char file[],comment[];
int type,xsize,ysize,zsize;
{
  image_type *img;

  /**** allocate space ****/
  img = (image_type*)malloc(sizeof(image_type));
  if(img==NULL){
    printf("ERROR in make_img: cannot allocate %s\n",file);
    exit(1);
  }
  strcpy(img->filename,file);
  strcpy(img->comment,comment);
  img->type = type;
  img->xsize = xsize;
  img->ysize = ysize;
  img->zsize = zsize;
  img->maxval = 0.0;
  img->minval = 0.0;
  if(img->type == IMAGE || img->type == FILTER){
    img->data  = (float*)calloc(xsize*ysize*zsize,sizeof(float));
    if(img->data==NULL)printf("ERROR in make_img: cannot allocate data\n");
  }else if(img->type == BYTE){
    img->byte  = (unsigned char*)calloc(
			xsize*ysize*zsize,sizeof(unsigned char));
    if(img->byte==NULL)printf("ERROR in make_img: cannot allocate data\n");
  }else if(img->type == BRAIN){ /* use the byte pointer for shorts too */
    img->byte  = (unsigned char*)calloc(xsize*ysize*zsize,sizeof(short));
    if(img->byte==NULL)printf("ERROR in make_img: cannot allocate data\n");
  }

  return(img);
}

/*********************************************************/
/**	makelike_img					**/
/** creates a new image using the dimensions of another	**/
/*********************************************************/
image_type *makelike_img(img,filename)
image_type *img;
char filename[200];
{
  image_type *newimg;

  /**** allocate space ****/
  newimg = (image_type*)malloc(sizeof(image_type));
  if(newimg==NULL){
    printf("ERROR in makelike_img: cannot allocate %s\n",filename);
    exit(1);
  }
  if(filename == NULL) strcpy(newimg->filename,img->filename);
  else strcpy(newimg->filename,filename);
  strcpy(newimg->comment,img->comment);
  newimg->type = img->type;
  newimg->xsize = img->xsize;
  newimg->ysize = img->ysize;
  newimg->zsize = img->zsize;
  newimg->maxval = 0.0;
  newimg->minval = 0.0;
  if(newimg->type == IMAGE || newimg->type == FILTER){
    newimg->data  = (float*)calloc(
		     img->xsize*img->ysize*img->zsize,sizeof(float));
    if(newimg->data==NULL)printf("ERROR makelike_img: cannot allocate data\n");
  }else if(newimg->type == BYTE){
    newimg->byte  = (unsigned char*)calloc(
		     img->xsize*img->ysize*img->zsize,sizeof(unsigned char));
    if(newimg->byte==NULL)printf("ERROR makelike_img: cannot allocate data\n");
  }

  return(newimg);
}

/*********************************************************/
/**	read image					**/
/** reads an image from the file to the memory image	**/
/** Modified 8/1/92 by Dan Cruthirds to read from stdin **/
/** if "-" is given for filename.			**/
/*********************************************************/
image_type *read_img(file)
char file[];
{
  register int x,y,z;
  int xsize,ysize,zsize,nitems,type;
  image_type *img;
  FILE *fp,*hfp;
  unsigned char vlen;
  char hdrname[200];
  char basename[200],*bnp, *ext;
  int hrows,hcols,himages,hbyteswap; /* variables for reading .hdr file */
  unsigned short maxShort,minShort;
  float max,min,temp;
  int converting_file=0;
  float *tmpFloatPtr;
  unsigned short *newShortPtr,*tmpShortPtr,*endShortPtr;
  short *newSShortPtr; /* signed short */
  short *tmpSShortPtr,*endSShortPtr;
  short maxSShort,minSShort;

  /**** allocate space for header ****/
  img = (image_type*)malloc(sizeof(image_type)); 
  if(img==NULL)printf("ERROR in read_img: cannot allocate image\n");

  /**** open input image file ****/
  if (strcmp(file,"-") == 0) fp = stdin; /* stdin check */
  else {
    fp = fopen(file,"r");
    strcpy(basename,file);
    bnp = strrchr(basename,'.');
    (*bnp) = 0; /* truncate at last . */
    } /* else */
  if(fp==NULL){
    fprintf(stderr,"ERROR readimg: can't open input file %s\n",file);
    exit(1);
    }

/* --------------------
           .img
   -------------------- */
  if(strcmp(strrchr(file,'.'),".img") == 0){ /* its a BRAIN image */
    /* it has no header so pretend it does in case it's needed later */
    strcpy(img->filename,file);
    sprintf(img->comment,"MGH-CMA .bim MRI brain");
    img->type = BRAIN;  /* this is a 16 bit file w/out header */
    img->xsize = 256;
    img->ysize = 256;
    img->zsize = 1;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .img */

/* --------------------
           .ged
   -------------------- */
  else if(strcmp(strrchr(file,'.'),".ged") == 0){ /* its a ged scan image */
    converting_file=-1;
    /* it has a different header so ignore it & create a new one */
    strcpy(img->filename,file);
    sprintf(img->comment,"MGH-CMA MRI .ged brain scan");
    img->type = BRAIN;  /* this is a 16 bit file with a header */
    img->xsize = 256;
    img->ysize = 256;
    img->zsize = 1;

    /* skip the .ged file's header */
    rewind(fp);
    fseek(fp, 14336, 0);        /* skip header */

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .ged image */

/* --------------------
           .MR
   -------------------- */
  else if(strcmp(strrchr(file,'.'),".MR") == 0){
    converting_file=-1;
    /* it has a different header so ignore it & create a new one */
    strcpy(img->filename,file);
    sprintf(img->comment,"MGH-CMA MRI .MR brain scan");
    img->type = BRAIN;  /* this is a 16 bit file with a header */
    img->xsize = 256;
    img->ysize = 256;
    img->zsize = 1;

    /* skip the file's header */
    rewind(fp);
    fseek(fp, 7904, 0);        /* skip header */

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .MR image */

/* --------------------
           .buchar			convert int data to float (.vim)
   -------------------- */
  else if(strcmp(strrchr(file,'.'),".buchar") == 0){ /* its a buchar image */
    converting_file=-1;
    /* it has a header in a separate file so read it */
    sprintf(hdrname,"%s.hdr",basename);
    hfp= fopen(hdrname,"r");
    fscanf(hfp,"%d %d %d %d",&hrows,&hcols,&himages,&hbyteswap);
    fclose(hfp);

    sprintf(img->filename,"%s.bim",basename);
    sprintf(img->comment,"MGH-NMR .buchar image");
    img->type = BYTE;  /* this is equiv to a .bim file */
    img->xsize = hcols;
    img->ysize = hrows;
    img->zsize = himages;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .buchar image */

/* --------------------
           .bshort		read as SSHORT (signed 16 bit) image
   -------------------- */
  else if  (strcmp(strrchr(file,'.'),".bshort") == 0) {
    converting_file=-1;
    /* it has a header in a separate file so read it */
    sprintf(hdrname,"%s.hdr",basename);
    hfp= fopen(hdrname,"r");
    fscanf(hfp,"%d %d %d %d",&hrows,&hcols,&himages,&hbyteswap);
    fclose(hfp);

    sprintf(img->filename,"%s.bshort",basename);
    sprintf(img->comment,"MGH-NMR .bshort image");
    img->type = SSHORT;  /* is a signed 16 bit file with a header */
    img->xsize = hcols;
    img->ysize = hrows;
    img->zsize = himages;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .bshort image */

/* --------------------
           .bushort			read as BRAIN (16 bit) image
   -------------------- */
  else if (strcmp(strrchr(file,'.'),".bushort") == 0){
    converting_file=-1;
    /* it has a header in a separate file so read it */
    sprintf(hdrname,"%s.hdr",basename);
    hfp= fopen(hdrname,"r");
    fscanf(hfp,"%d %d %d %d",&hrows,&hcols,&himages,&hbyteswap);
    fclose(hfp);

    sprintf(img->filename,"%s.bushort",basename);
    sprintf(img->comment,"MGH-NMR .bushort image");
    img->type = BRAIN;  /* this is a 16 bit file with a header */
    img->xsize = hcols;
    img->ysize = hrows;
    img->zsize = himages;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .bshort image */

/* --------------------
           .bfloat			read as .vim
   -------------------- */
  else if(strcmp(strrchr(file,'.'),".bfloat") == 0){ /* its a bfloat image */
    /* it has a header in a separate file so read it */
    sprintf(hdrname,"%s.hdr",basename);
    hfp= fopen(hdrname,"r");
    fscanf(hfp,"%d %d %d %d",&hrows,&hcols,&himages,&hbyteswap);
    fclose(hfp);

    sprintf(img->filename,"%s.vim",basename);
    sprintf(img->comment,"MGH-NMR .bfloat imageg");
    img->type = IMAGE;  /* this is a .vim file */
    img->xsize = hcols;
    img->ysize = hrows;
    img->zsize = himages;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* .bfloat image */

/* --------------------
      .vim   .bim
   -------------------- */
  else { /* it is a non-cma image, read header */
    nitems = fread(img,sizeof(image_type),1,fp);
    if(nitems != 1) printf("WARNING read_img: fread(header)=%d\n",nitems);
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    } /* non-cma type image */


  if(img->type == BRAIN){

    /**** check file type & extension (except if "-" is given) ****/
    if (strcmp(file,"-") != 0) {
      if((strcmp(strrchr(file,'.'),".img") != 0) &&
         (strcmp(strrchr(file,'.'),".ged") != 0) &&
         (strcmp(strrchr(file,'.'),".bushort") != 0) &&
         (strcmp(strrchr(file,'.'),".MR") != 0)){
	printf("ERROR read_img: image type %d file ext %s mismatch\n",
			img->type,strrchr(file,'.'));
	exit(1);
        }		
      }
    /**** allocate data ****/
    newShortPtr = 
	(unsigned short*)malloc(xsize*ysize*zsize*sizeof(unsigned short));
    if(newShortPtr==NULL)printf("ERROR in read_img: cannot allocate data\n");
    img->byte = (unsigned char *)newShortPtr; 
    /* it is really a pointer to unsigned short */


    /**** read data ****/
    nitems = fread(newShortPtr,sizeof(short),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img: fread %d %d item count mismatch\n",
        nitems, xsize*ysize*zsize);

    /* set max and min */
    tmpShortPtr = newShortPtr;
    endShortPtr = tmpShortPtr + xsize*ysize*zsize;
    maxShort = *tmpShortPtr;
    minShort = maxShort;
    while (tmpShortPtr < endShortPtr) {
      if(*tmpShortPtr<minShort) minShort=*tmpShortPtr;
      if(*tmpShortPtr>maxShort) maxShort=*tmpShortPtr;
      tmpShortPtr++;
      } /* while */
    img->maxval = maxShort;
    img->minval = minShort;
    } /* if BRAIN */

  else if(img->type == SSHORT){

    /**** check file type & extension (except if "-" is given) ****/
    if (strcmp(file,"-") != 0) {
      if(strcmp(strrchr(file,'.'),".bshort") != 0) {
	printf("ERROR read_img: image type %d file ext %s mismatch\n",
			img->type,strrchr(file,'.'));
	exit(1);
        }		
      }
    /**** allocate data ****/
    newSShortPtr = 
	(short*)malloc(xsize*ysize*zsize*sizeof(short));
    if(newSShortPtr==NULL)printf("ERROR in read_img: cannot allocate data\n");
    img->byte = (unsigned char *)newSShortPtr; 
    /* it is really a pointer to signed short */

    /**** read data ****/
    nitems = fread(newSShortPtr,sizeof(short),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img: fread %d %d item count mismatch\n",
        nitems, xsize*ysize*zsize);

    /* set max and min */
    tmpSShortPtr = newSShortPtr;
    endSShortPtr = tmpSShortPtr + xsize*ysize*zsize;
    maxSShort = *tmpSShortPtr;
    minSShort = maxSShort;
    while (tmpSShortPtr < endSShortPtr) {
      if(*tmpSShortPtr<minSShort) minSShort=*tmpSShortPtr;
      if(*tmpSShortPtr>maxSShort) maxSShort=*tmpSShortPtr;
      tmpSShortPtr++;
      } /* while */
    img->maxval = maxSShort;
    img->minval = minSShort;
    } /* if SSHORT */

  /**** if image type or filter type ****/
  else if(img->type == IMAGE || img->type == FILTER){

    /**** check file type & extension (except if "-" is given) ****/
    if (strcmp(file,"-") != 0) {
      if((strcmp(strrchr(file,'.'),".vim") != 0) &&
         (strcmp(strrchr(file,'.'),".bfloat") != 0)) {
	printf("ERROR read_img: image type %d file ext %s mismatch\n",
	       img->type,strrchr(file,'.'));
	exit(1);			
        } /* if error */
    }
    /**** allocate data ****/
    img->data = (float*)malloc(xsize*ysize*zsize*sizeof(float));
    if(img->data==NULL)printf("ERROR in read_img: cannot allocate data\n");

    /**** read data ****/
    nitems = fread(img->data,sizeof(float),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img: fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

  /**** if byte type ****/
  }else if(img->type == BYTE){

    /**** check file type & extension (except if "-" is given) ****/
    if (strcmp(file,"-") != 0) {
      if((strcmp(strrchr(file,'.'),".bim") != 0) &&
         (strcmp(strrchr(file,'.'),".img") != 0) &&
         (strcmp(strrchr(file,'.'),".ged") != 0) &&
         (strcmp(strrchr(file,'.'),".buchar") != 0)){
	printf("ERROR read_img: image type %d file ext %s mismatch\n",
	       img->type,strrchr(file,'.'));
	exit(1);
      }		
    }

    /**** allocate data ****/
    img->byte = (unsigned char*)malloc(
			xsize*ysize*zsize*sizeof(unsigned char));
    if(img->byte==NULL)printf("ERROR in read_img: cannot allocate data\n");

    /**** read bytes ****/
    nitems = fread(img->byte,sizeof(unsigned char),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img: fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

    if(converting_file) { /* converting file types -- set max and min */
      max = AREF3(img->byte,0,0,0,ysize,xsize);
      min = max;
      for(z=0;z<zsize;z++){
        for(y=0;y<ysize;y++){
          for(x=0;x<xsize;x++){
            temp = (float)AREF3(img->byte,z,y,x,ysize,xsize);
	    if(temp<min) min=temp;
	    if(temp>max) max=temp;
            } /* for x */
          } /* for y */
        } /* for z */
      img->maxval = max;
      img->minval = min;
      } /* if converting */

  }else if(img->type == VECTOR){

    /**** check file type & extension (except if "-" is given) ****/
    if (strcmp(file,"-") != 0) {
      if(strcmp(strrchr(file,'.'),".vec") != 0){
	printf("ERROR read_img: image type %d file ext %s mismatch\n",
	       img->type,strrchr(file,'.'));
	exit(1);
      }		
    }
    
    /**** read vector length ****/
    nitems = fread(&vlen,sizeof(unsigned char),1,fp);

    /**** allocate data ****/
    img->data = (float*)malloc(vlen*sizeof(float));
    img->byte = (unsigned char*)malloc((3*vlen+1)*sizeof(unsigned char));

    /**** read the rest of the vector ****/
    *(img->byte) = vlen;
    nitems = fread((img->byte+1),sizeof(unsigned char),3*vlen,fp);
    nitems = fread(img->data,sizeof(float),vlen,fp);

  /**** if illegal type ****/
  }else{
    printf("ERROR read_img: illegal image type %d\n",img->type);
    exit(1);
  }

  /**** exit ****/
  fclose(fp);
  return(img);
}

/*********************************************************/
/**	saturate image					**/
/** applies neural saturation x = (A*x)/(B+x) where	**/
/** A = neural decay, B = max excitation value.		**/
/*********************************************************/
void
saturate_img(img,decay)
image_type *img;
float decay;
{
  int x,y,z,xsize,ysize,zsize;
  float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR saturate_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** saturate image - modified to go 1 to 254 ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
	if(temp<0.0) temp=0.0;
        temp = (HIVAL*temp)/(decay + temp);
        AREF3(img->data,z,y,x,ysize,xsize) = temp;
      }
    }
  }

}

/*********************************************************/
/**	scale image					**/
/** multiplys image by a constant scale factor		**/
/*********************************************************/
void
scale_img(img,scale)
image_type *img;
float scale;
{
  int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR scale_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** scale image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) *= scale;
      }
    }
  }

}

/*********************************************************/
/**	sigmoid image					**/
/** applies Grossberg sigmoid function y=ax^3/(1+ax^3)	**/
/** a good value for a is 0.01				**/
/*********************************************************/
void
sigmoid_img(img,gain)
image_type *img;
float gain;
{
  int x,y,z,xsize,ysize,zsize;
  float temp;

  /**** initialize ****/
  if(img==NULL){printf("ERROR sigmoid_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** sigmoid image - modified to go 1 to 254 ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = AREF3(img->data,z,y,x,ysize,xsize);
	if(temp<0.0) temp=0.0;
        temp = gain*x*x*x/(1.0 + gain*x*x*x);
        AREF3(img->data,z,y,x,ysize,xsize) = temp;
      }
    }
  }

}

/*****************************************************************/
/**	stringval						**/
/** returns the string value of the argument indexed by index+1	**/
/*****************************************************************/
char *stringval(str,argc,argv)
char str[];
int argc;
char *argv[];
{
  int i,index=0;
  for(i=1;i<argc;i++){
    if(strcmp(argv[i],str)==0) index=i;
  }
  if(index>0) return(argv[index+1]);
  else return("");
}

/*****************************************************************/
/**     syserr                                                  **/
/** Prints the system error message after a system error        **/
/*****************************************************************/
void
syserr(msg)
char *msg;
{
  //extern int errno, sys_nerr;
  // LINUX CHANGED: extern char *sys_errlist[];
  //extern __const char *__const sys_errlist[];

  fprintf(stderr,"ERROR: %s (%d",msg,errno);
  //if(errno > 0 && errno < sys_nerr)
  if(errno > 0)
    //fprintf(stderr, ";%s)\n", sys_errlist[errno]);
    fprintf(stderr, ";%s)\n", strerror(errno));
  else
    fprintf(stderr, "\n");
  exit(1);
}

/*********************************************************/
/**	unbias image					**/
/** removes the vertizontal bias by suppressing the 	**/
/** vertizontal planes by factor 			**/
/*********************************************************/
void
unbias_img(img,factor)
image_type *img;
float factor;
{
  register int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR unbias_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** unbias image ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      AREF3(img->data,0,      y,x,ysize,xsize) *= factor; 
      AREF3(img->data,zsize/2,y,x,ysize,xsize) *= factor;
   }
  }
}


/*********************************************************/
/**	threshold image					**/
/** Sets all pixel values to zero if they fall below	**/
/** the threshold value thresh.				**/
/*********************************************************/
void
thresh_img(img,thresh)
image_type *img;
float thresh;
{
  register int x,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR thresh_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** threshold image ****/
  for(x=0;x<xsize*ysize*zsize;x++){
    if(*(img->data+x) < thresh) *(img->data+x) = 0.0;
  }
}

/*********************************************************/
/**	Threshold image					**/
/** Sets all pixel values to Thresh if they fall above	**/
/** the threshold value Thresh.				**/
/*********************************************************/
void
Thresh_img(img,Thresh)
image_type *img;
float Thresh;
{
  register int x,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR Thresh_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** Threshold image ****/
  for(x=0;x<xsize*ysize*zsize;x++){
    if(*(img->data+x) > Thresh) *(img->data+x) = Thresh;
  }
}

/*********************************************************

  Thresh_Max_img - Sets all pixel values to the max (if < Thresh) in a 3x3
    neighborhood if they fall above the threshold value Thresh.  If no
    neighbor is < Thresh, set value to Thresh.

 *********************************************************/
void
Thresh_Max_img(img,Thresh)
image_type *img;
float Thresh;
{
register 	int x,y,z,xx,yy;
int		xsize,ysize,zsize;
float		max, *f_ptr, fn_val;


  /**** initialize ****/
  if(img==NULL){printf("ERROR Thresh_Max_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** Threshold image ****/
  f_ptr = img->data;
  for(z=0; z<zsize; z++){
    for(y=0; y<ysize; y++){
      for(x=0; x<xsize; x++){

	/* if above threshold */
        if(*f_ptr > Thresh) { /* then find max neighbor */

          max = 0.0;
          for(yy=-1; yy<=1; yy++){
            for(xx=-1; xx<=1; xx++){

              if((x+xx>=0) && (x+xx<xsize) && (y+yy>=0) && (y+yy<ysize)) {
		/* then in bounds */
	        fn_val = *(f_ptr+yy*xsize+x);
		/* get max if this neighbor is < Thresh */
	        if((fn_val < Thresh) && (fn_val > max)) max = fn_val;
	        } /* if in bounds */

	    } /* for xx */
	  } /* for yy */

	  if(max != 0.0) *f_ptr = max;
	  else           *f_ptr = Thresh;	/* no neighbors<Thresh*/

          } /* if value is > Thresh */

	f_ptr++;		/* next! */
        } /* for x */
      } /* for y */
    } /* for z */

} /* Thresh_Max_img */

/*************************************************************************/
/**	vec_len								**/
/** returns the number  of elements in a vector  image, stored in  the	**/
/** first element of the *byte pointer.  The length of the *byte array	**/
/** is 3*(vec_len())+1 * sizeof(unsigned int),  and the length  of the	**/
/** *float array is veclen() * sizeof(float).				**/
/*************************************************************************/
int vec_len(img)
image_type *img;
{

  /**** check vector image ****/
  if(img==NULL){
    printf("ERROR vec_len: img=NULL\n");
    exit(1);
  }else if(img->type != VECTOR){
    printf("ERROR vec_len: image type %d is not vector\n",img->type);
    exit(1);
  }

  return(*(img->byte));
}

/*************************************************************************/
/**	vectorize_img							**/
/** converts the image into a vector data structure that encodes only	**/
/** those elements that are greater than a certain small value.		**/
/** The data structure is as follows:					**/
/**	bytevec[0] = veclen		number of elements in vector	**/
/**	bytevec[1], [2], [3] = x, y, z coordinates of element 1	**/
/**	floatvec[0] = image value of element 1 at coordinate x,y,z	**/
/**	bytevec[4], [5], [6] = x, y, z coordinates of element 2	**/
/**	floatvec[1] = image value of element 2 at coordinate x,y,z	**/
/**	bytevec[n], [n+1], [n+2] = x,y,z coordinates of element n/3	**/
/**	floatvec[n] = image value of element n+1			**/
/*************************************************************************/
void
vectorize_img(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;
  float *floatvec,*floatptr;
  unsigned char *bytevec, *byteptr;
  int velement=0;
  int i,j;
  
  /**** initialize ****/
  if(img==NULL){printf("ERROR vectorize_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** allocate enough room for whole image ****/
  floatvec = (float *)malloc(xsize*ysize*zsize*sizeof(float));
  bytevec = (unsigned char *)malloc(
	       (3*xsize*ysize*zsize + 1)*sizeof(unsigned char));

  /**** skip the first element ****/
  floatptr = floatvec;
  byteptr = bytevec + 1;
  *bytevec = 0;
  
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	if(fabs(AREF3(img->data,z,y,x,ysize,xsize)) > SMALLNUM){
	  *byteptr++ = x;
	  *byteptr++ = y;
	  *byteptr++ = z;
	  *floatptr++ = AREF3(img->data,z,y,x,ysize,xsize);
	  *bytevec = *bytevec + 1;
	}
      }
    }
  }

  /**** change image image into vector image ****/
  img->type = VECTOR;
  img->data = floatvec;
  img->byte = bytevec;

  /**** clean up null vectors ****/
  if(*bytevec == 0) img->maxval = img->minval = 0.0;

  /**** free extra allocated space ****/
/****
  free(img->data + (*img->byte) + 1);
  free(img->byte + (*img->byte)*3 + 2);
****/
}

/*********************************************************
 *
 * write_brain - writes a BYTE file as some number of
 *               .img files depending on the z dimension
 *               of the given img.
 *
 *********************************************************/
void
write_brain(img)
image_type *img;
{
  int z,xsize,ysize,zsize;
  FILE *fp;
  char firstname[MAXPATHLEN],name[MAXPATHLEN];
  unsigned char  *tmpBytePtr,*endBytePtr;
  unsigned short *tmpShortPtr,*shortptr;

  if(img==NULL){printf("ERROR write_brain: img=NULL\n"); exit(1);}
  if((img->type != BYTE) && (img->type != BRAIN)) { 
    /* may have to convert */
    /* if illegal image type */
    printf("ERROR write_brain: illegal image type %d\n",img->type);
    exit(1);
    } /* if */

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /* get the first part of the name */
  strncpy(firstname,img->filename,strlen(img->filename)-4);
  firstname[strlen(img->filename)-4] = 0; /* make sure string ends */

  for(z=0;z<zsize;z++) { /* write out each plane (orientation) as
			    a separate file */
  
    /**** open output image file ****/
    if (zsize == 1) strcpy(name,img->filename);
    else sprintf(name,"%s_%d.img",firstname,z);
    fp = fopen(name,"w");
    if(fp==NULL) {
      fprintf(stderr,"ERROR writeimg: can't open output file %s\n", name);
      exit(1);
      } /* if */

    printf("write_brain: writing file <%s>\n",name);

    if(img->type == BYTE) {
      /* first convert unsigned byte to unsigned short */
      tmpShortPtr = shortptr = 
	(unsigned short*)malloc(xsize*ysize*zsize*sizeof(unsigned short));
      tmpBytePtr = img->byte + xsize*ysize*z;
      endBytePtr = tmpBytePtr + xsize*ysize*zsize;
      while (tmpBytePtr < endBytePtr) {
        *tmpShortPtr++ = *tmpBytePtr++;
        } /* while */

      /**** write byte data to file ****/
      fwrite(shortptr,sizeof(unsigned short),xsize*ysize,fp);

      fclose(fp);
      free(shortptr);
      } /* if */

    else { /* img->type == BRAIN */
      shortptr = (unsigned short*)(img->byte + xsize*ysize*z);
      fwrite(shortptr,sizeof(short),xsize*ysize,fp);
      fclose(fp);
      } /* else */

    } /* for z */

} /* write_brain */

/*********************************************************
 *
 * write_pgm - writes a BYTE file as some number of
 *               .pgm files depending on the z dimension
 *               of the given image.
 *
 *********************************************************/
void
write_pgm(img)
image_type *img;
{
int z,xsize,ysize,zsize, num_printed;
FILE *fp;
char firstname[MAXPATHLEN],name[MAXPATHLEN];
unsigned char  *tmpBytePtr,*endBytePtr, maxByte, minByte;
unsigned short *tmpShortPtr,*endShortPtr, maxShort, minShort;

  if(img==NULL){printf("ERROR write_pgm: img=NULL\n"); exit(1);}
  if((img->type != BYTE) && (img->type != BRAIN)) { 
    /* may have to convert */
    /* if illegal image type */
    printf("ERROR write_pgm: illegal image type %d\n",img->type);
    exit(1);
    } /* if */

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /* get the first part of the name */
  strncpy(firstname,img->filename,strlen(img->filename)-4);
  firstname[strlen(img->filename)-4] = 0; /* make sure string ends */

  for(z=0;z<zsize;z++) { /* write out each plane (orientation) as
			    a separate file */
  
    /**** open output image file ****/
    if (zsize == 1) strcpy(name,img->filename);
    else sprintf(name,"%s_%d.pgm",firstname,z);
    fp = fopen(name,"w");
    if(fp==NULL) {
      fprintf(stderr,"ERROR writeimg: can't open output file %s\n", name);
      exit(1);
      } /* if */

    printf("write_pgm: writing file <%s>\n",name);

    if(img->type == BYTE) {

      /* first find max and minimum intensities */
      tmpBytePtr = img->byte + xsize*ysize*z;
      endBytePtr = tmpBytePtr + xsize*ysize;
      minByte = 255;
      maxByte = 0;
      while (tmpBytePtr < endBytePtr) {
        if(*tmpBytePtr < minByte) minByte = *tmpBytePtr;
        if(*tmpBytePtr > maxByte) maxByte = *tmpBytePtr;
	tmpBytePtr++;
        } /* while */

      /* write header info */
      fprintf(fp,"P2\n# %s (converted from %s)\n# %s\n%d %d\n%d\n",
  		name,img->filename,img->comment,
                xsize,ysize, maxByte);

      /**** write byte data to file ****/
      tmpBytePtr = img->byte + xsize*ysize*z;
      endBytePtr = tmpBytePtr + xsize*ysize;
      num_printed = 0;
      while (tmpBytePtr < endBytePtr) {
        fprintf(fp,"%3d ",(*tmpBytePtr));
	if(num_printed++ > 14) { fprintf(fp,"\n"); num_printed=0; }
        tmpBytePtr++;
        } /* while */
      fprintf(fp,"\n");
      } /* if */

    else { /* img->type == BRAIN */

      /* first find max and minimum intensities */
      tmpShortPtr = (unsigned short *)(img->byte);
      tmpShortPtr += xsize*ysize*z;
      endShortPtr = tmpShortPtr + xsize*ysize;
      minShort = 65535;
      maxShort = 0;
      while (tmpShortPtr < endShortPtr) {
        if(*tmpShortPtr < minShort) minShort = *tmpShortPtr;
        if(*tmpShortPtr > maxShort) maxShort = *tmpShortPtr;
	tmpShortPtr++;
        } /* while */

      /* write header info */
      fprintf(fp,"P2\n# %s (converted from %s)\n# %s\n%d %d\n%d\n",
  		name,img->filename,img->comment,
                xsize,ysize, maxShort);

      /**** write byte data to file ****/
      tmpShortPtr = (unsigned short*)(img->byte) + xsize*ysize*z;
      endShortPtr = tmpShortPtr + xsize*ysize;
      num_printed = 0;
      while (tmpShortPtr < endShortPtr) {
        fprintf(fp,"%5d ",(*tmpShortPtr));
	if(num_printed++ > 10) { fprintf(fp,"\n"); num_printed=0; }
        tmpShortPtr++;
        } /* while */
      fprintf(fp,"\n");

      } /* else */

    fclose(fp);
    } /* for z */

} /* write_pgm */

/*********************************************************
 *
 * write_bchar - writes a BYTE image as a .bchar file
 *
 *********************************************************/
void
write_bchar(img,itis_unsigned)
image_type *img;
int	itis_unsigned;
{
int xsize,ysize,zsize;
FILE *fp,*hfp;
char firstname[MAXPATHLEN],name[MAXPATHLEN];
char hdrname[200];
int hrows,hcols,himages; /* variables for writing .hdr file */

  /* check inputs */
  if(img==NULL){printf("ERROR write_bchar: img=NULL\n"); exit(1);}
  if(img->type != BYTE) { 
    /* may have to convert */
    /* if illegal image type */
    printf("ERROR write_bchar: illegal image type %d\n",img->type);
    exit(1);
    } /* if */

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /* get the first part of the name */
  strcpy(firstname,img->filename);
  *strrchr(firstname,'.') = 0; /* chop off ending */

  /* it has a header in a separate file so write it */
  sprintf(hdrname,"%s.hdr",firstname);
  hfp= fopen(hdrname,"w");
  if(hfp==NULL) {
    fprintf(stderr,"ERROR write_bchar: can't open output file %s\n", hdrname);
    exit(1);
    } /* if */
  hcols   = img->xsize;
  hrows   = img->ysize;
  himages = img->zsize;
  fprintf(hfp,"%d %d %d 0",hrows,hcols,himages);
  fclose(hfp);

  /**** open output image file ****/
  if(itis_unsigned) sprintf(name,"%s.buchar",firstname);
  else              sprintf(name,"%s.bchar",firstname);
  fp = fopen(name,"w");
  if(fp==NULL) {
    fprintf(stderr,"ERROR write_bchar: can't open output file %s\n", name);
    exit(1);
    } /* if */

  printf("write_bchar: writing file <%s>\n",name);

  /**** write data to file ****/
  fwrite(img->byte,sizeof(char),xsize*ysize*zsize,fp);

  fclose(fp);

} /* write_bchar */

/*********************************************************
 *
 * write_bshort - writes a BRAIN image as a .bshort 
 *    or .bushort file.
 *
 *********************************************************/
void
write_bshort(img,itis_unsigned)
image_type *img;
int	itis_unsigned;
{
int xsize,ysize,zsize;
FILE *fp,*hfp;
char firstname[MAXPATHLEN],name[MAXPATHLEN];
char hdrname[200];
int hrows,hcols,himages; /* variables for writing .hdr file */

  /* check inputs */
  if(img==NULL){printf("ERROR write_bshort: img=NULL\n"); exit(1);}
  if(img->type != BRAIN) { 
    /* may have to convert */
    /* if illegal image type */
    printf("ERROR write_bshort: illegal image type %d\n",img->type);
    exit(1);
    } /* if */

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /* get the first part of the name */
  strcpy(firstname,img->filename);
  *strrchr(firstname,'.') = 0; /* chop off ending */

  /* it has a header in a separate file so write it */
  sprintf(hdrname,"%s.hdr",firstname);
  hfp= fopen(hdrname,"w");
  if(hfp==NULL) {
    fprintf(stderr,"ERROR write_bshort: can't open output file %s\n", hdrname);
    exit(1);
    } /* if */
  hcols   = img->xsize;
  hrows   = img->ysize;
  himages = img->zsize;
  fprintf(hfp,"%d %d %d 0",hrows,hcols,himages);
  fclose(hfp);

  /**** open output image file ****/
  if(itis_unsigned) sprintf(name,"%s.bushort",firstname);
  else              sprintf(name,"%s.bshort",firstname);
  fp = fopen(name,"w");
  if(fp==NULL) {
    fprintf(stderr,"ERROR write_bshort: can't open output file %s\n", name);
    exit(1);
    } /* if */

  printf("write_bshort: writing file <%s>\n",name);

  /**** write data to file ****/
  fwrite(img->byte,sizeof(unsigned short),xsize*ysize*zsize,fp);

  fclose(fp);

} /* write_bshort */

/*********************************************************
 *
 * write_bfloat - writes an IMAGE as a .bfloat file
 *
 *********************************************************/
void
write_bfloat(img)
image_type *img;
{
int xsize,ysize,zsize;
FILE *fp,*hfp;
char firstname[MAXPATHLEN],name[MAXPATHLEN];
char hdrname[200];
int hrows,hcols,himages; /* variables for writing .hdr file */

  /* check inputs */
  if(img==NULL){printf("ERROR write_bfloat: img=NULL\n"); exit(1);}
  if((img->type != IMAGE) && (img->type != FILTER)) { 
    /* may have to convert */
    /* if illegal image type */
    printf("ERROR write_bfloat: illegal image type %d\n",img->type);
    exit(1);
    } /* if */

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /* get the first part of the name */
  strcpy(firstname,img->filename);
  *strrchr(firstname,'.') = 0; /* chop off ending */

  /* it has a header in a separate file so write it */
  sprintf(hdrname,"%s.hdr",firstname);
  hfp= fopen(hdrname,"w");
  if(hfp==NULL) {
    fprintf(stderr,"ERROR writeimg: can't open output file %s\n", hdrname);
    exit(1);
    } /* if */
  hcols   = img->xsize;
  hrows   = img->ysize;
  himages = img->zsize;
  fprintf(hfp,"%d %d %d 0",hrows,hcols,himages);
  fclose(hfp);

  /**** open output image file ****/
  sprintf(name,"%s.bfloat",firstname);
  fp = fopen(name,"w");
  if(fp==NULL) {
    fprintf(stderr,"ERROR writeimg: can't open output file %s\n", name);
    exit(1);
    } /* if */

  printf("write_bfloat: writing file <%s>\n",name);

  /**** write data to file ****/
  fwrite(img->data,sizeof(float),xsize*ysize*zsize,fp);

  fclose(fp);

} /* write_bfloat */

/*********************************************************/
/**	write image					**/
/** writes an image a file				**/
/** Modified 8/1/92 by Dan Cruthirds to write to stdout **/
/** if "-" is given for filename.			**/
/*********************************************************/
void
write_img(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize,nitems;
  FILE *fp;
  char path[200],name[200],ext[200];
  float maxval,minval;
  register float *tmpFloatPtr,*endFloatPtr,temp;
  unsigned char  *tmpBytePtr,*endBytePtr, maxByte, minByte;

  /**** initialize ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** set maxval & minval fields ****/
  if(img->type == IMAGE || img->type == FILTER) {

    /**** find data range ****/
    tmpFloatPtr = img->data;
    endFloatPtr = tmpFloatPtr + xsize*ysize*zsize;
    maxval = minval = *tmpFloatPtr++;
    while (tmpFloatPtr < endFloatPtr) {
      if(*tmpFloatPtr>maxval) maxval = *tmpFloatPtr;
      if(*tmpFloatPtr<minval) minval = *tmpFloatPtr;
      tmpFloatPtr++;
      } /* while */
    img->maxval = maxval;
    img->minval = minval;
    } /* if IMAGE */
  else if(img->type == VECTOR) {
    maxval = minval = *img->data;
    for(x=0;x<*img->byte;x++){
      temp = *(img->data + x);
      if(temp>maxval)maxval=temp;
      if(temp<minval)minval=temp;
      }
    img->maxval = maxval;
    img->minval = minval;
    } /* if VECTOR */
  else if (img->type == BYTE) {
    tmpBytePtr = img->byte;
    endBytePtr = tmpBytePtr + xsize*ysize*zsize;
    minByte = 255;
    maxByte = 0;
    while (tmpBytePtr < endBytePtr) {
      if(*tmpBytePtr < minByte) minByte = *tmpBytePtr;
      if(*tmpBytePtr > maxByte) maxByte = *tmpBytePtr;
      tmpBytePtr++;
      } /* while */
    img->minval = (float)minByte;
    img->maxval = (float)maxByte;
    } /* if BYTE */

  if(strcmp(strrchr(img->filename,'.'),".img") == 0) { /* it is a BRAIN image */
    write_brain(img);
    return;
    } /* if */
  else if(strcmp(strrchr(img->filename,'.'),".pgm") == 0) {
    write_pgm(img);
    return;
    } /* else */
  else if(strcmp(strrchr(img->filename,'.'),".bfloat") == 0) {
    write_bfloat(img);
    return;
    } /* else */
  else if(strcmp(strrchr(img->filename,'.'),".bchar") == 0) {
    write_bchar(img,0/*signed*/);
    return;
    } /* else */
  else if(strcmp(strrchr(img->filename,'.'),".buchar") == 0) {
    write_bchar(img,1/*unsigned*/);
    return;
    } /* else */
  else if(strcmp(strrchr(img->filename,'.'),".bshort") == 0) {
    write_bshort(img,0/*signed*/);
    return;
    } /* else */
  else if(strcmp(strrchr(img->filename,'.'),".bushort") == 0) {
    write_bshort(img,1/*unsigned*/);
    return;
    } /* else */

  /**** open output image file ****/
  if(img==NULL){printf("ERROR write_img: img=NULL\n"); exit(1);}
  if (strcmp(img->filename,"-") == 0) fp = stdout;	/* check stdout */
  else fp = fopen(img->filename,"w");
  if(fp==NULL){
    fprintf(stderr,"ERROR writeimg: can't open output file %s\n",
			img->filename);
    exit(1);
  }

  /**** write header ****/
  nitems = fwrite(img,sizeof(image_type),1,fp);

  /**** write image to file ****/
  if(img->type == IMAGE || img->type == FILTER){
    fwrite(img->data,sizeof(float),xsize*ysize*zsize,fp);

  /**** write byte to file ****/
  }else if(img->type == BYTE){
    nitems = fwrite(img->byte,sizeof(unsigned char),xsize*ysize*zsize,fp);

  /**** write vector to file ****/
  }else if(img->type == VECTOR){
    nitems = fwrite(img->byte,sizeof(unsigned char),3*vec_len(img)+1,fp);
    nitems = fwrite(img->data,sizeof(float),vec_len(img),fp);

  /**** if illegal image type ****/
  }else{
    printf("ERROR write_img: illegal image type %d\n",img->type);
    exit(1);
  }

  /**** error in writing ****/
  if(nitems == 0){
    printf("ERROR write_img: cannot write %s\n",img->filename);
    syserr("system error message");
  }

  /**** exit ****/
  fclose(fp);
}

/*********************************************************/
/**	zoom image					**/
/** zooms an image by factor zoom			**/
/*********************************************************/
void
zoom_img(img,zoom)
image_type *img;
float zoom;
{
  int x,xx,y,yy,z,xsize,ysize,zsize;
  int newxsize,newysize,shrink;
  float *data,temp,fshrink,fshrinksqr;
  unsigned char *byte;
  unsigned short *brain;

  /**** initialize ****/
  if(img==NULL){printf("ERROR zoom_img: img=NULL\n"); exit(1);}
  if(zoom < 0.0){
    printf("ERROR zoom_img: illegal zoom factor %f\n",zoom);
    exit(0);
  }
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  newxsize = (int)((float)xsize * zoom);
  newysize = (int)((float)ysize * zoom);
  fshrink = 1.0/zoom;
  fshrinksqr = fshrink * fshrink;
  shrink = (int)(fshrink);

  /**** for IMAGE or FILTER images ****/
  if((img->type == IMAGE) || (img->type == FILTER)){

    /**** allocate new space ****/
    data = (float *)malloc(newxsize * newysize * zsize * sizeof(float));
    
    /**** copy data to zoomed data ****/
    if(zoom > 1.0){
      for(z=0;z<zsize;z++){
        for(y=0;y<ysize;y++){
	  for(yy=0;yy<zoom;yy++){
	    for(x=0;x<xsize;x++){
	      for(xx=0;xx<zoom;xx++){
	        AREF3(data,z,(int)zoom*y+yy,(int)zoom*x+xx,newysize,newxsize) =
		  AREF3(img->data, z, y, x, ysize, xsize);
	      }
	    }
	  }
        }
      }
    }else{
      for(z=0;z<zsize;z++){
        for(y=0;y<newysize;y++){
	  for(x=0;x<newxsize;x++){
            AREF3(data,z,y,x,newysize,newxsize) = 0.0;
            for(yy=0;yy<shrink;yy++){
	      for(xx=0;xx<shrink;xx++){
	        AREF3(data,z,y,x,newysize,newxsize) +=
	          AREF3(img->data,z,(int)shrink*y+yy,(int)shrink*x+xx,
			ysize,xsize);
	      }
	    }
            AREF3(data,z,y,x,newysize,newxsize) /= fshrinksqr;
	  }
        }
      }
    }
    
    /**** attach zoomed data to img ****/
    free(img->data);
    img->data = data;

  /**** for BYTE images ****/
  }else if(img->type == BYTE){

    /**** allocate new space ****/
    byte = (unsigned char *)malloc(
        newxsize * newysize * zsize * sizeof(unsigned char));
    
    /**** copy byte to zoomed byte ****/
    if(zoom > 1.0){
      for(z=0;z<zsize;z++){
        for(y=0;y<ysize;y++){
	  for(yy=0;yy<zoom;yy++){
	    for(x=0;x<xsize;x++){
	      for(xx=0;xx<zoom;xx++){
	        AREF3(byte,z,(int)zoom*y+yy,(int)zoom*x+xx,newysize,newxsize) =
		  AREF3(img->byte, z, y, x, ysize, xsize);
	      }
	    }
	  }
        }
      }
    }else{

      for(z=0;z<zsize;z++){
        for(y=0;y<newysize;y++){
	  for(x=0;x<newxsize;x++){
            AREF3(byte,z,y,x,newysize,newxsize) = 0.0;
            for(yy=0;yy<shrink;yy++){
	      for(xx=0;xx<shrink;xx++){
	        AREF3(byte,z,y,x,newysize,newxsize) +=
	          AREF3(img->byte,z,(int)shrink*y+yy,(int)shrink*x+xx,
			ysize,xsize);
	      }
	    }
            AREF3(byte,z,y,x,newysize,newxsize) /= shrink*shrink;
	  }
        }
      }
    }
    
    /**** attach zoomed byte to img ****/
    free(img->byte);
    img->byte = byte;

  }else if(img->type == BRAIN){
    /* BRAIN is not equivilent to a BYTE file but this pointer is stored in
    the "byte" field below */

    /**** allocate new space ****/
    brain = (unsigned short *)malloc(
        newxsize * newysize * zsize * sizeof(unsigned short));
    
    /**** copy byte to zoomed byte ****/
    if(zoom > 1.0){
      for(z=0;z<zsize;z++){
        for(y=0;y<ysize;y++){
	  for(yy=0;yy<zoom;yy++){
	    for(x=0;x<xsize;x++){
	      for(xx=0;xx<zoom;xx++){
	        AREF3(brain,z,(int)zoom*y+yy,(int)zoom*x+xx,newysize,newxsize) =
		  AREF3((unsigned short*)img->byte, z, y, x, ysize, xsize);
	      }
	    }
	  }
        }
      }
    }else{

      for(z=0;z<zsize;z++){
        for(y=0;y<newysize;y++){
	  for(x=0;x<newxsize;x++){
            AREF3(brain,z,y,x,newysize,newxsize) = 0;
            for(yy=0;yy<shrink;yy++){
	      for(xx=0;xx<shrink;xx++){
	        AREF3(brain,z,y,x,newysize,newxsize) +=
	          AREF3((unsigned short*)img->byte,z,
		        (int)shrink*y+yy,(int)shrink*x+xx,
			ysize,xsize);
	      }
	    }
            AREF3(brain,z,y,x,newysize,newxsize) /= shrink*shrink;
	  }
        }
      }
    }
    
    /**** attach zoomed brain to img ****/
    free(img->byte);
    img->byte = (unsigned char *)brain;

  }else{
    printf("ERROR zoom_img: unknown image type %d\n",img->type);
  }

  /**** update header ****/
  img->xsize = newxsize;
  img->ysize = newysize;
}

/*********************************************************/
/**	histo_img					**/
/** prints a histogram 					**/
/*********************************************************/
#define HISTSIZE 10
void
histo_img(img)
image_type *img;
{
register float temp;
int x, y, z, i, hist[HISTSIZE];
float tmax,tmin;

  tmax = img->maxval;
  tmin = img->minval;

  printf("Histogram (for each image):\n");
  for(z=0;z<img->zsize;z++) {
    printf("\nImage plane = %d\n",z);
    for(i=0; i<HISTSIZE; i++) {
      hist[i] = 0;
      }
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE)
          temp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
        else
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	hist[(int)((HISTSIZE-1)*(temp-tmin)/(tmax-tmin))]++;
        }
      }
    for(i=0; i<HISTSIZE; i++) {
      printf("%8.2f -> %8.2f:   %d\n", (i*1.0)/(HISTSIZE-1)*(tmax-tmin)+tmin,
           ((i*1.0)+1)/(HISTSIZE-1)*(tmax-tmin)+tmin, hist[i]);
      }
    }
}

void
fargset(varname, varptr, varval, argc, argv)
     char varname[], *argv[];
     float *varptr, varval;
     int argc;
{
   if(is_arg(varname,argc,argv))
     *varptr = floatval(varname,argc,argv);
   else
     *varptr = varval;
}

void
iargset(varname, varptr, varval, argc, argv)
     char varname[], *argv[];
     int *varptr, varval;
     int argc;
{
   if(is_arg(varname,argc,argv))
     *varptr = intval(varname,argc,argv);
   else
     *varptr = varval;
}

/*********************************************************/
/**	autocrop image					**/
/** find extents of non-background, make new image with **/
/**  given padding                                      **/
/*********************************************************/
void
autocrop_img(imgIn,background,xpad,ypad,zpad)
image_type *imgIn;
int background, xpad,ypad,zpad;
{

register int x,y,z,xsize,ysize,zsize;
image_type *imgOut;
int minx, maxx, miny, maxy, minz, maxz;
int xsizeOut, ysizeOut, zsizeOut;
unsigned char *ucPtr, *endPtr;
unsigned short *usPtr, *endSPtr;

  /**** initialize ****/
  if(imgIn==NULL){printf("ERROR autocrop_img: imgIn=NULL\n"); exit(1);}
  xsize = imgIn->xsize;
  ysize = imgIn->ysize;
  zsize = imgIn->zsize;

  if((imgIn->type != BYTE) && (imgIn->type != BRAIN)) {
    fprintf(stderr,"autocrop_img() Only works for BYTE and BRAIN so far\n"); 
    exit(1);
    }

  minx = xsize;
  miny = ysize;
  minz = zsize;
  maxx = 0;
  maxy = 0;
  maxz = 0;

  /**** find extents ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        if(imgIn->type == BYTE) {
          if(AREF3(imgIn->byte,z,y,x,ysize,xsize) != background) {
	    if(x<minx) minx=x; if(x>maxx) maxx=x;
	    if(y<miny) miny=y; if(y>maxy) maxy=y;
	    if(z<minz) minz=z; if(z>maxz) maxz=z;
	    } /* if not background */
	  } // if BYTE
        else if(imgIn->type == BRAIN) {
          if(AREF3((unsigned short *)imgIn->byte,z,y,x,ysize,xsize) != background) {
	    if(x<minx) minx=x; if(x>maxx) maxx=x;
	    if(y<miny) miny=y; if(y>maxy) maxy=y;
	    if(z<minz) minz=z; if(z>maxz) maxz=z;
	    } /* if not background */
	} // else if BRAIN
      } /* x */
    } /* y */
  } /* z */

  xsizeOut = maxx - minx + 1 + 2*xpad;
  ysizeOut = maxy - miny + 1 + 2*ypad;
  zsizeOut = maxz - minz + 1 + 2*zpad;

  /* make new image */
  
  imgOut = make_img("","autocrop_img'd",imgIn->type,xsizeOut,ysizeOut,zsizeOut);

  if(background != 0) { /* then fill background */
    if(imgIn->type == BYTE) {
      ucPtr = imgOut->byte;
      endPtr = ucPtr + imgOut->xsize*imgOut->ysize*imgOut->zsize;
      while(ucPtr < endPtr) {
        *ucPtr++ = (unsigned char)background;
        } /* while */
      } // if BYTE
    else if(imgIn->type == BRAIN) {
      usPtr = (unsigned short *)imgOut->byte;
      endSPtr = usPtr + imgOut->xsize*imgOut->ysize*imgOut->zsize;
      while(usPtr < endSPtr) {
        *usPtr++ = (unsigned short)background;
        } /* while */
      }
    } /* if filling background */

  /* copy data to new image */
  for(z=minz;z<=maxz;z++){
    for(y=miny;y<=maxy;y++){
      for(x=minx;x<=maxx;x++){
        if(imgIn->type == BYTE) {
          AREF3(imgOut->byte, z-minz+zpad, y-miny+ypad, x-minx+xpad,
	      ysizeOut,xsizeOut) = AREF3(imgIn->byte,z,y,x,ysize,xsize);
	} // if BYTE
        else if(imgIn->type == BRAIN) {
          AREF3((unsigned short *)imgOut->byte, z-minz+zpad, y-miny+ypad, x-minx+xpad,
	      ysizeOut,xsizeOut) = AREF3((unsigned short *)imgIn->byte,z,y,x,ysize,xsize);
	} // if BRAIN
      } /* x */
    } /* y */
  } /* z */

  free(imgIn->byte);
  imgIn->byte = imgOut->byte;
  imgIn->zsize = zsizeOut;
  imgIn->ysize = ysizeOut;
  imgIn->xsize = xsizeOut;

} /* autocrop_img */

/*********************************************************/
/**	mapOldToNew   					**/
/** This reads an unsigned short image and uses a map   **/
/** file to swap the new value for the old in the image.**/
/** Used with readValueMap() below.                     **/
/** This is called from process_img() when the '-map'   **/
/** arguemnt is given.  So it can be used (for instance)**/
/** with the 'copy' command.                            **/
/** If -clear is given, then the mapped values will be  **/
/** set to zero (cleared) if they are non-zero.         **/
/*********************************************************/
void
mapOldToNew(image_type     * imgIn,
            unsigned short * map,
	    int clear)
{

register int x,y,z,xsize,ysize,zsize;
image_type *imgOut;
unsigned short newVal,oldVal; 
unsigned short * ucPtr;

  /**** initialize ****/
  if(imgIn==NULL){fprintf(stderr,"ERROR mapOldToNew_img:imgIn=NULL\n");exit(1);}
  xsize = imgIn->xsize;
  ysize = imgIn->ysize;
  zsize = imgIn->zsize;

  if(imgIn->type != BRAIN) {
    fprintf(stderr,"autocrop_img() can't do anything but SHORTs so far\n"); 
    exit(1);
    }

  if(clear) {
    /**** clear old ****/
    printf("clearing any non-zero values in the map file\n"); 
    ucPtr = (unsigned short *)imgIn->byte;
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          oldVal = AREF3(ucPtr,z,y,x,ysize,xsize);
	  newVal = map[oldVal];
	  if (newVal != 0)
            AREF3(ucPtr,z,y,x,ysize,xsize) = 0;
        } /* x */
      } /* y */
    } /* z */
  } // if clearing
  else { // else normal operation
    /**** swap new for old ****/
    ucPtr = (unsigned short *)imgIn->byte;
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          oldVal = AREF3(ucPtr,z,y,x,ysize,xsize);
	  newVal = map[oldVal];
	  if (newVal != 0)
            AREF3(ucPtr,z,y,x,ysize,xsize) = newVal;
        } /* x */
      } /* y */
    } /* z */
  } // else normal operation

} // mapOldToNew()

/*********************************************************/
/**	readValueMap  					**/
/** reads a text file consisting of pairs of integer    **/
/** values and stores them in an array that can be used **/
/** to swap the new value for the old.                  **/
/** The map file has lines with two numbers:            **/
/**    old1 new1                                        **/
/**    old2 new2                                        **/
/**    old3 new3                                        **/
/**      ...                                            **/
/*********************************************************/
unsigned short *
readValueMap(char * fname)

{
FILE *fp;
#define SOMESIZE 80
char line[SOMESIZE];
int old, new;
unsigned short * map;
int ii;

  // get a cleared map to start
  map = calloc (sizeof(unsigned short), 65536);
  if (!map) {
    fprintf(stderr,"readValueMap() can't get memory.\n"); 
    exit(1);
  } // if mem error

  fp = fopen(fname,"r");
  if (fp) { // then file was read OK
    while(fgets(line, SOMESIZE, fp) != NULL) {
      sscanf (line, "%d %d ", &old, &new);
      map[old]=(unsigned short)new;
      //printf("map[%d]=%d\n",old,new); 
    } // while reading lines
  for (ii=0; ii<65536; ii++) {
    if (map[ii] != 0)
      printf("map[%d]=%d\n",ii,map[ii]);
    } // for ii
  } // if file opned

  else {
    fprintf(stderr,"readValueMap() can't open file.\n"); 
    exit(1);
  } // file error

  return(map);

} /* readValueMap */

/*********************************************************/
/**	set image box					**/
/** Sets voxels to given value if insized givein box    **/
/*********************************************************/
void
set_img_box(img,value,xmin,xmax,ymin,ymax,zmin,zmax)
image_type *img;
float value;
int xmin,xmax,ymin,ymax,zmin,zmax;
{
  int x,y,z,xsize,ysize,zsize;

  /**** initialize ****/
  if(img==NULL){printf("ERROR set_img_box: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** do the boxy box ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        if ((x >= xmin) && (x <= xmax) && 
	    (y >= ymin) && (y <= ymax) && 
	    (z >= zmin) && (z <= zmax)) {

          if(img->type == IMAGE || img->type == FILTER){
            AREF3(img->data,z,y,x,ysize,xsize) = value;
	  }
	  else if (img->type == BYTE) {
            AREF3(img->byte,z,y,x,ysize,xsize) = (unsigned char)rint(value);
	  }
	  else if (img->type == BRAIN) {
            AREF3((unsigned short *)img->byte,z,y,x,ysize,xsize) = 
	       (unsigned short)rint(value);
	  }
	  else if (img->type == SSHORT) {
            AREF3((short *)img->byte,z,y,x,ysize,xsize) = (short)rint(value);
	  }
	} // if
      } // for x
    } // for y
  } // for z

} // set_img_box

