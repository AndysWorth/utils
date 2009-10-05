
/*****************************************************************/
/*****************************************************************/
/**		IMAGE MANIPULATION ROUTINES			**/
/** The following set of routines perform image manipulation	**/
/** functions common to the vision programs in this directory	**/
/*****************************************************************/
/*****************************************************************/
#include "eye.h"

/*********************************************************/
/**	addk image					**/
/** adds a constant value to an image			**/
/*********************************************************/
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
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img->data,z,y,x,ysize,xsize) += k;
      }
    }
  }
}

/*********************************************************/
/**     fabs image                                      **/
/** converts image to absolute value of image           **/
/*********************************************************/
fabs_img(img)
image_type *img;
{
  register int x,y,z,xsize,ysize,zsize;
  float    *img_ptr, *end_ptr;

  /**** initialize ****/
  if(img==NULL){printf("ERROR absolute_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** compute absolute value ****/

  img_ptr = img->data;		/* initialize pointer */
  end_ptr = img_ptr + zsize * ysize * xsize;

  while (img_ptr < end_ptr) {
    *img_ptr = fabs(*img_ptr);
    img_ptr++;
    }

}

/*********************************************************/
/**     check_img                                       **/
/** checks the image header file                        **/
/*********************************************************/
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

  /** copy min/max info **/
  img2->minval = img1->minval;
  img2->maxval = img1->maxval;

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
    convert_img(img2,IMAGE);
    goto imgcopy;
  }
  
  /**** byte to image ****/
  if(img1->type == BYTE && img2->type != BYTE){
    convert_img(img1,IMAGE);
    goto imgcopy;
  }

imgcopy:
  for(x=0;x<xsize*ysize*zsize;x++){
    *(img2->data+x) = *(img1->data+x);
  }
  img2->maxval = img1->maxval;
  img2->minval = img1->minval;
  return;

bytcopy:
  for(x=0;x<xsize*ysize*zsize;x++){
    *(img2->byte+x) = *(img1->byte+x);
  }
  return;

}

/*********************************************************/
/**	convert_img					**/
/** converts images from one type to another		**/
/*********************************************************/
convert_img(img,type)
image_type *img;
int type;
{
  int x,y,z,xsize,ysize,zsize;
  register float temp;
  char c;

  /**** initialize ****/
  if(img==NULL){printf("ERROR convert_img: img=NULL\n"); exit(1);}
  if(type!=IMAGE && type!=FILTER && type!=BYTE && type!=BRAIN){
    printf("ERROR convert_img: illegal type %d\n",type); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** byte to byte ****/
  if(img->type == BYTE && type == BYTE) return;

  /**** image to byte ****/
  if((img->type == IMAGE || img->type == FILTER)  && type == BYTE){
    img->byte = 
      (unsigned short*)malloc(xsize*ysize*zsize*sizeof(unsigned short));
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
  
  /**** image (not filter) to brain ****/
  if(img->type == IMAGE && type == BRAIN){
    img->byte = 
      (unsigned short*)malloc(xsize*ysize*zsize*sizeof(unsigned short));
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  temp = AREF3(img->data,z,y,x,ysize,xsize);
	  if (img->minval<0)
	  	temp += -img->minval; /* make positive */
	  AREF3(img->byte,z,y,x,ysize,xsize) = 
	    (unsigned short)temp; /* + MAPOFFSET */
        }
      }
    }
    img->type = BYTE;
    free(img->data);
    return;
  }
  
  /**** byte to image ****/
  if(img->type == BYTE && (type == IMAGE || type == FILTER)){
    img->data = (float *)malloc(xsize*ysize*zsize*sizeof(float));
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  AREF3(img->data,z,y,x,ysize,xsize) = 
	    (float)AREF3(img->byte,z,y,x,ysize,xsize) - MAPOFFSET;
        }
      }
    }
    img->type = type;
    free(img->byte);
    return;
  }

  /**** image to image ****/
  if((img->type == IMAGE || img->type == FILTER)
 		&& (type == IMAGE || type == FILTER)){
    img->type = type;
    return;
  }

  /**** if here, then no conversion code exists yet ****/
  printf("ERROR: convert_img: conversion not yet supported\n");
  exit(1);
}

/*********************************************************/
/**	equalize image					**/
/** equalizes the data in img to range[LOVAL - HIVAL]	**/
/*********************************************************/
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
		HIVAL/(maxval-minval) + LOVAL;
      }
    }
  }
}

/*********************************************************/
/**	normalize image					**/
/** normalize the data in img to range[max - min = val]	**/
/*********************************************************/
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
/**	intval							**/
/** returns the int value of the argument indexed by index+1	**/
/*****************************************************************/
intval(str,argc,argv)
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
/**	is_arg							**/
/** determines wether a command line argument exists in the	**/
/** form of str.						**/
/*****************************************************************/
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

/*********************************************************/
/**	make image (or filter)				**/
/*********************************************************/
image_type *make_img(file,comment,type,xsize,ysize,zsize)
char file[],comment[];
int type,xsize,ysize,zsize;
{
  image_type *img;

  /**** allocate space ****/
  img = (image_type*)malloc(sizeof(image_type));
  if(img==NULL)printf("ERROR in make_img: cannot allocate\n");
  strcpy(img->filename,file);
  strcpy(img->comment,comment);
  img->type = type;
  img->xsize = xsize;
  img->ysize = ysize;
  img->zsize = zsize;
  if(img->type == IMAGE || img->type == FILTER){
    img->data  = (float*)calloc(xsize*ysize*zsize,sizeof(float));
    if(img->data==NULL)printf("ERROR in make_img: cannot allocate data\n");
  }else{
    img->byte  = (unsigned short*)calloc(
			xsize*ysize*zsize,sizeof(unsigned short));
    if(img->byte==NULL)printf("ERROR in make_img: cannot allocate data\n");
  }
  return(img);
}

/*********************************************************/
/**	read image					**/
/** reads an image from the file to the memory image	**/
/*********************************************************/
image_type *read_img(file)
char file[];
{
  register int x,y,z;
  int xsize,ysize,zsize,nitems,type;
  image_type *img;
  FILE *fp;

  /**** allocate space ****/
  img = (image_type*)malloc(sizeof(image_type)); 
  if(img==NULL)printf("ERROR in read_img: cannot allocate image\n");

  /**** open input image file ****/
  fp = fopen(file,"r");
  if(fp==NULL){
    fprintf(stderr,"ERROR readimg: can't open input file %s\n",file);
    exit(1);
  }


  if(strcmp(strrchr(file,'.'),".img") == 0){ /* its a BRAIN image */
    /* it has no header so pretend it does in case it's needed later */
    strcpy(img->filename,file);
    sprintf(img->comment,"MGH-CMA MRI brain");
    img->type = BYTE;  /* this is equiv to a .bim file w/out header */
    img->xsize = 256;
    img->ysize = 256;
    img->zsize = 1;

    /* now pretend like we just read the header */
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    }
  else if(strcmp(strrchr(file,'.'),".ged") == 0){ /* its a ged scan image */
    /* it has a different header so ignore it & create a new one */
    strcpy(img->filename,file);
    sprintf(img->comment,"MGH-CMA MRI .ged brain scan");
    img->type = BYTE;  /* this is equiv to a .bim file */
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
    }
  else {
    /**** read header ****/
    nitems = fread(img,sizeof(image_type),1,fp);
    if(nitems != 1) printf("WARNING read_img: fread(header)=%d\n",nitems);
    xsize = img->xsize;
    ysize = img->ysize;
    zsize = img->zsize;
    type  = img->type;
    }

  /**** if image type or filter type ****/
  if(img->type == IMAGE || img->type == FILTER){

    /**** check file type & extension ****/
    if(strcmp(strrchr(file,'.'),".vim") != 0){
      printf("ERROR read_img: image type %d file ext %s mismatch\n",
		img->type,strrchr(file,'.'));
      exit(1);
    }

    /**** allocate data ****/
    img->data = (float*)malloc(xsize*ysize*zsize*sizeof(float));
    if(img->data==NULL) {
	printf("ERROR in read_img(1): cannot allocate data\n");
	}

    /**** read data ****/
    nitems = fread(img->data,sizeof(float),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img(float): fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

  /**** if byte type ****/
  }else if(img->type == BYTE){

    /**** check file type & extension ****/
    if((strcmp(strrchr(file,'.'),".bim") != 0) &&
        (strcmp(strrchr(file,'.'),".img") != 0) &&
        (strcmp(strrchr(file,'.'),".ged") != 0)){
      printf("ERROR read_img: image type %d file ext %s mismatch\n",
		img->type,strrchr(file,'.'));
      exit(1);
    }

    /**** allocate data ****/
    img->byte = (unsigned short*)malloc(
			xsize*ysize*zsize*sizeof(unsigned short));
    if(img->byte==NULL)printf("ERROR in read_img: cannot allocate data\n");

    /**** read bytes ****/
    nitems = fread(img->byte,sizeof(unsigned short),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img(byte): fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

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
        temp = (248.0*temp)/(decay + temp)+1.0;
        AREF3(img->data,z,y,x,ysize,xsize) = temp;
      }
    }
  }

}

/*********************************************************/
/**	scale image					**/
/** multiplys image by a constant scale factor		**/
/*********************************************************/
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
  else return("nostring");
}

/*********************************************************/
/**	threshold image					**/
/** Sets all pixel values to zero if they fall below	**/
/** the threshold value thresh.				**/
/*********************************************************/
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

/*********************************************************
 *
 * write_brain - writes a BYTE file as some number of
 *               .img files depending on the z dimension
 *               of the given img.
 *
 *********************************************************/
write_brain(img)
image_type *img;
{
  int z;
  FILE *fp;
  char firstname[80],name[80];

  if(img==NULL){printf("ERROR write_brain: img=NULL\n"); exit(1);}
 
  /* get the first part of the name */
  strncpy(firstname,img->filename,strlen(img->filename)-4);
  firstname[strlen(img->filename)-4] = 0; /* make sure string ends */

  for(z=0;z<img->zsize;z++) { /* write out each plane (orientation) as
			    a separate file */
  
    /**** open output image file ****/
    if (img->zsize == 1) strcpy(name,img->filename);
    else sprintf(name,"%s_%d.img",firstname,z);
    fp = fopen(name,"w");
    if(fp==NULL) {
      fprintf(stderr,"ERROR writeimg: can't open output file %s\n",
			  name);
      exit(1);
      }

    printf("write_brain: writing file <%s>\n",name);

    /**** write byte data to file ****/
    if(img->type == BYTE)
      fwrite(img->byte,sizeof(unsigned short),img->xsize*img->ysize,fp);

    /**** if illegal image type ****/
    else {
      printf("ERROR write_brain: illegal image type %d\n",img->type);
      exit(1);
      }

    fclose(fp);

    img->byte += img->xsize*img->ysize;
    /* img->byte += sizeof(unsigned short)*img->xsize*img->ysize; */

    }

} /* write_brain */

/*********************************************************/
/**	write image					**/
/** writes an image a file				**/
/*********************************************************/
write_img(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;
  FILE *fp;
  char path[80],name[80],ext[80];
  float maxval,minval;
  register float temp;

  if(strcmp(strrchr(img->filename,'.'),".img") == 0) { /* it is a BRAIN image */
    write_brain(img);
    return;
    }

  /**** open output image file ****/
  if(img==NULL){printf("ERROR write_img: img=NULL\n"); exit(1);}
  fp = fopen(img->filename,"w");
  if(fp==NULL){
    fprintf(stderr,"ERROR writeimg: can't open output file %s\n",
			img->filename);
    exit(1);
  }

  /**** initialize ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** set maxval & minval fields ****/
  if(img->type == IMAGE || img->type == FILTER){
    maxval = minval = AREF3(img->data,0,0,0,ysize,xsize); 
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  temp = AREF3(img->data,z,y,x,ysize,xsize);
	  if(temp>maxval)maxval=temp;
	  if(temp<minval)minval=temp;
	}
      }
    }
    img->maxval = maxval;
    img->minval = minval;
  }

  /**** write header ****/
  fwrite(img,sizeof(image_type),1,fp);

  /**** write image to file ****/
  if(img->type == IMAGE || img->type == FILTER){
    fwrite(img->data,sizeof(float),xsize*ysize*zsize,fp);

  /**** write byte to file ****/
  }else if(img->type == BYTE){
    fwrite(img->byte,sizeof(unsigned short),xsize*ysize*zsize,fp);

  /**** if illegal image type ****/
  }else{
    printf("ERROR write_img: illegal image type %d\n",img->type);
    exit(1);
  }

  /**** exit ****/
  fclose(fp);
}

/*********************************************************/
/**	zoom image					**/
/** zooms an image by factor zoom			**/
/*********************************************************/
zoom_img(img,zoom)
image_type *img;
float zoom;
{
  int x,xx,y,yy,z,xsize,ysize,zsize;
  int newxsize,newysize,shrink;
  float *data;
  unsigned short *byte;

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
  shrink = (int)(1.0/zoom);

  /**** for IMAGE or FILTER images ****/
  if(img->type != BYTE){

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
	          AREF3(img->data,z,(int)zoom*y+yy,(int)zoom*x+xx,
			ysize,xsize);
	      }
	    }
            AREF3(data,z,y,x,newysize,newxsize) /= shrink*shrink;
	  }
        }
      }
    }
    
    /**** attach zoomed data to img ****/
    free(img->data);
    img->data = data;

  /**** for BYTE images ****/
  }else{

    /**** allocate new space ****/
    byte = (unsigned short *)malloc(
        newxsize * newysize * zsize * sizeof(unsigned short));
    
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
	          AREF3(img->byte,z,(int)zoom*y+yy,(int)zoom*x+xx,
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
  }

  /**** update header ****/
  img->xsize = newxsize;
  img->ysize = newysize;
}


