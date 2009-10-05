/*****************************************************************/
/*****************************************************************/
/**		IMAGE MANIPULATION ROUTINES			**/
/** The following set of routines perform image manipulation	**/
/** functions common to the vision programs in this directory	**/
/*****************************************************************/
/*****************************************************************/
#include "eye.h"

/*****************************************************************/
/**	process_img						**/
/*****************************************************************/
process_img(img,argc,argv)
image_type *img;
int argc;
char *argv[];
{
  int intval();
  char *stringval();
  float floatval();

  /**** process image as required ****/
  if(img->type == IMAGE || img->type == FILTER){
    if(is_arg("-t",argc,argv)) thresh_img(  img,floatval("-t",argc,argv));
    if(is_arg("-m",argc,argv)) scale_img(   img,floatval("-m",argc,argv));
    if(is_arg("-k",argc,argv)) addk_img(    img,floatval("-k",argc,argv));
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
    if(is_arg("-elo",argc,argv) && !is_arg("-ehi",argc,argv))
      equalize1_img(img, floatval("-elo",argc,argv), HIVAL);
    if(is_arg("-ehi",argc,argv) && !is_arg("-elo",argc,argv))
      equalize1_img(img, LOVAL, floatval("-ehi",argc,argv));
    if(is_arg("-elo",argc,argv) && is_arg("-ehi",argc,argv))
      equalize1_img(img, floatval("-elo",argc,argv),
		         floatval("-ehi",argc,argv));
  }
  if(is_arg("-Z",argc,argv)) zoom_img(img,floatval("-Z",argc,argv));
  if(is_arg("-b",argc,argv)) convert_img( img,BYTE);
  if(is_arg("-c",argc,argv)) strcpy(img->comment,stringval("-c",argc,argv));
  if(is_arg("-o",argc,argv)) strcpy(img->filename,stringval("-o",argc,argv));

  /**** convert ****/
  if(is_arg("-vec",argc,argv)) convert_img(img,VECTOR);
  if(is_arg("-bim",argc,argv))      convert_img(img,BYTE);
  if(is_arg("-vim",argc,argv))      convert_img(img,IMAGE);
}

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
/**	check_img					**/
/** checks the image header file			**/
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

  /**** initialize ****/
  if(img==NULL){printf("ERROR convert_img: img=NULL\n"); exit(1);}
  if(type!=IMAGE && type!=FILTER && type!=BYTE && type !=VECTOR){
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
  
  /**** filter to byte ****/
  if(img->type == FILTER && type == BYTE){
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
  
  /**** byte to image ****/
  if(img->type == BYTE && type != BYTE){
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
		(HIVAL-LOVAL)/(maxval-minval) + LOVAL;
      }
    }
  }
}

/*********************************************************/
/**	equalize1 image					**/
/** equalizes the data in img to range[loval - hival]	**/
/*********************************************************/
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
/**	fabs image					**/
/** converts image to absolute value of image           **/
/*********************************************************/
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
filterize_vec(vector)
image_type *vector;
{
  imagize_vec(vector);
  vector->type = FILTER;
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
/**	free image						**/
/** de-allocates an image					**/
/*****************************************************************/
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

/*************************************************************************/
/**	logistic_img							**/
/** applies a logistic (sigmoid) function to the pixel values		**/
/** mapping them to the range 0 - HIVAL
/** sigval governs the steepness of the sigmoid (big = steep)		**/
/** midval sets the middle point of the sigmoid				**/
/*************************************************************************/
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
	    log2(AREF3(img->data,z,y,x,ysize,xsize));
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
  if(img==NULL)printf("ERROR in make_img: cannot allocate\n");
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
  unsigned short vlen;

  /**** allocate space ****/
  img = (image_type*)malloc(sizeof(image_type)); 
  if(img==NULL)printf("ERROR in read_img: cannot allocate image\n");

  /**** open input image file ****/
  fp = fopen(file,"r");
  if(fp==NULL){
    fprintf(stderr,"ERROR readimg: can't open input file %s\n",file);
    exit(1);
  }

  /**** read header ****/
  nitems = fread(img,sizeof(image_type),1,fp);
  if(nitems != 1) printf("WARNING read_img: fread(header)=%d\n",nitems);
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  type  = img->type;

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
    if(img->data==NULL)printf("ERROR in read_img: cannot allocate data\n");

    /**** read data ****/
    nitems = fread(img->data,sizeof(float),xsize*ysize*zsize,fp);
    if(nitems != xsize*ysize*zsize)
      printf("WARNING read_img: fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

  /**** if byte type ****/
  }else if(img->type == BYTE){

    /**** check file type & extension ****/
    if(strcmp(strrchr(file,'.'),".bim") != 0){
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
      printf("WARNING read_img: fread %d %d item count mismatch\n",
      nitems, xsize*ysize*zsize);

  }else if(img->type == VECTOR){

    /**** check file type & extension ****/
    if(strcmp(strrchr(file,'.'),".vec") != 0){
      printf("ERROR read_img: image type %d file ext %s mismatch\n",
		img->type,strrchr(file,'.'));
      exit(1);
    }

    /**** read vector length ****/
    nitems = fread(&vlen,sizeof(unsigned short),1,fp);

    /**** allocate data ****/
    img->data = (float*)malloc(vlen*sizeof(float));
    img->byte = (unsigned short*)malloc((3*vlen+1)*sizeof(unsigned short));

    /**** read the rest of the vector ****/
    *(img->byte) = vlen;
    nitems = fread((img->byte+1),sizeof(unsigned short),3*vlen,fp);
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
syserr(msg)
char *msg;
{
  extern int errno, sys_nerr;
  extern char *sys_errlist[];

  fprintf(stderr,"ERROR: %s (%d",msg,errno);
  if(errno > 0 && errno < sys_nerr)
    fprintf(stderr, ";%s)\n", sys_errlist[errno]);
  else
    fprintf(stderr, "\n");
  exit(1);
}

/*********************************************************/
/**	unbias image					**/
/** removes the vertizontal bias by suppressing the 	**/
/** vertizontal planes by factor 			**.
/*********************************************************/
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
/**	shortvec[0] = veclen		number of elements in vector	**/
/**	shortvec[1], [2], [3] = x, y, z coordinates of element 1	**/
/**	floatvec[0] = image value of element 1 at coordinate x,y,z	**/
/**	shortvec[4], [5], [6] = x, y, z coordinates of element 2	**/
/**	floatvec[1] = image value of element 2 at coordinate x,y,z	**/
/**	shortvec[n], [n+1], [n+2] = x,y,z coordinates of element n/3	**/
/**	floatvec[n] = image value of element n+1			**/
/*************************************************************************/
vectorize_img(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;
  float *floatvec,*floatptr;
  unsigned short *shortvec, *shortptr;
  int velement=0;
  int i,j;
  
  /**** initialize ****/
  if(img==NULL){printf("ERROR vectorize_img: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  /**** allocate enough room for whole image ****/
  floatvec = (float *)malloc(xsize*ysize*zsize*sizeof(float));
  shortvec = (unsigned short *)malloc(
	       (3*xsize*ysize*zsize + 1)*sizeof(unsigned short));

  /**** skip the first element ****/
  floatptr = floatvec;
  shortptr = shortvec + 1;
  *shortvec = 0;
  
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	if(fabs(AREF3(img->data,z,y,x,ysize,xsize)) > SMALLNUM){
	  *shortptr++ = x;
	  *shortptr++ = y;
	  *shortptr++ = z;
	  *floatptr++ = AREF3(img->data,z,y,x,ysize,xsize);
	  *shortvec = *shortvec + 1;
	}
      }
    }
  }

  /**** change image image into vector image ****/
  img->type = VECTOR;
  img->data = floatvec;
  img->byte = shortvec;

  /**** clean up null vectors ****/
  if(*shortvec == 0) img->maxval = img->minval = 0.0;

  /**** free extra allocated space ****/
/****
  free(img->data + (*img->byte) + 1);
  free(img->byte + (*img->byte)*3 + 2);
****/
}

/*********************************************************/
/**	write image					**/
/** writes an image a file				**/
/*********************************************************/
write_img(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize,nitems;
  FILE *fp;
  char path[80],name[80],ext[80];
  float maxval,minval;
  register float temp;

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
  }else if(img->type == VECTOR){
    maxval = minval = *img->data;
    for(x=0;x<*img->byte;x++){
      temp = *(img->data + x);
      if(temp>maxval)maxval=temp;
      if(temp<minval)minval=temp;
    }
  }
  img->maxval = maxval;
  img->minval = minval;

  /**** write header ****/
  nitems = fwrite(img,sizeof(image_type),1,fp);

  /**** write image to file ****/
  if(img->type == IMAGE || img->type == FILTER){
    fwrite(img->data,sizeof(float),xsize*ysize*zsize,fp);

  /**** write byte to file ****/
  }else if(img->type == BYTE){
    nitems = fwrite(img->byte,sizeof(unsigned short),xsize*ysize*zsize,fp);

  /**** write vector to file ****/
  }else if(img->type == VECTOR){
    nitems = fwrite(img->byte,sizeof(unsigned short),3*vec_len(img)+1,fp);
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
zoom_img(img,zoom)
image_type *img;
float zoom;
{
  int x,xx,y,yy,z,xsize,ysize,zsize;
  int newxsize,newysize,shrink;
  float *data,temp,fshrink,fshrinksqr;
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
  fshrink = 1.0/zoom;
  fshrinksqr = fshrink * fshrink;
  shrink = (int)(fshrink);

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
