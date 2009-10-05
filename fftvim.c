/*************************************************************************/
/**	fftvim								**/
/** performs fast Fourier transform on image i,i1			**/
/**									**/
/**	-i  file	real image file					**/
/**	-i1 file	imag image file					**/
/**	-o  file	output Fourier magnitude image file		**/
/**	-o1 file	output Fourier phase image file			**/
/**	-inverse	do inverse transform				**/
/**	-hipass <n>	hipass at radius (0.0 - 1.0 of image size)	**/
/**	-lopass <n>	lopass "		"	"		**/
/**	-hanning	do hanning windowing				**/
/**	
/*************************************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int arg,intval();
  char *stringval();
  float floatval();
  int i,j,index=0,inverse=0;

  /**** read images ****/
  img1 = read_img(stringval("-i",argc,argv));
  if(is_arg("-i1",argc,argv))
    img2 = read_img(stringval("-i1",argc,argv));
  else
    img2 = make_img("temp.vim","",IMAGE,img1->xsize,img1->ysize,img1->zsize);
  inverse = is_arg("-inverse",argc,argv);

  /**** processing before FFT for inverse transform ****/
  if(inverse){
    if(is_arg("-lopass",argc,argv)){
      lopass_img(img1,floatval("-lopass",argc,argv));
    }
    if(is_arg("-hipass",argc,argv)){
      hipass_img(img1,floatval("-hipass",argc,argv));
    }
    swapquad(img1);
    swapquad(img2);
    realimag(img1,img2);
  }

  /**** apply hanning window ****/
  if(is_arg("-hanning",argc,argv)) hanning_img(img1);

  /**** perform FFT ****/
  fft_img(img1,img2,inverse);

  /**** processing  after FFT for forward transform ****/
  if(!inverse){
    swapquad(img1);
    swapquad(img2);
    magphase(img1,img2);

    if(is_arg("-lopass",argc,argv)){
      lopass_img(img1,floatval("-lopass",argc,argv));
    }
    if(is_arg("-hipass",argc,argv)){
      hipass_img(img1,floatval("-hipass",argc,argv));
    }
    process_img(img1,argc,argv);
  }

  /**** write output images ****/
  if(is_arg("-o",argc,argv)){
    strcpy(img1->filename,stringval("-o",argc,argv));
    write_img(img1);
  }
  if(is_arg("-o1",argc,argv)){
    strcpy(img2->filename,stringval("-o1",argc,argv));
    write_img(img2);
  }
}

#define LOG2(x) log((double)x)/log(2.0)
#define ISPOWER2(x) pow(2.0,rint(LOG2(x))) == (double)(x)
/*********************************************************/
/**	fft_img						**/
/** performs Fourier transform on img1 (real) and img2	**/
/** (imaginary) and puts the result in img1 & img2	**/
/*********************************************************/
fft_img(img1,img2,inv)
image_type *img1,*img2;
int inv;
{
  float *data,scale;
  int x,y,z,xsize,hafx,ysize,hafy,zsize,ndim,dimarray[3],isign;
  void fourn();

  /**** check image dimensions ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  if(xsize != img2->xsize ||
     ysize != img2->ysize ||
     zsize != img2->zsize ){
       printf("ERROR fft_img: image dimension mismatch\n");
       exit(1);
  }

  /**** check for power-of-2 dimensions ****/
  if(ISPOWER2(xsize)==0 || ISPOWER2(ysize)==0){
    printf("ERROR fft_img: image dimensions must be power of 2\n");
    exit(1);
  }

  /**** initialize ****/
  dimarray[1] = xsize;
  dimarray[2] = ysize;
  if(inv) isign = -1; else isign = 1;
  hafx = xsize/2;
  hafy = ysize/2;
  scale = 1.0/(float)(xsize*ysize);

  /**** allocate data space ****/
  data = (float*)malloc((unsigned)(2*(xsize+1)*(ysize+1))*sizeof(float))-1;
  if(data == NULL) printf("ERROR fft_img: cannot allocate data array\n");

  /**** copy images into data vector ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	*(data+(y+1+(x*ysize))*2-1) =
	  AREF3(img1->data,z,y,x,ysize,xsize)*scale;
	*(data+(y+1+(x*ysize))*2)   =
	  AREF3(img2->data,z,y,x,ysize,xsize)*scale;
      }	
    }

    /**** do the fft ****/
    fourn(data,dimarray,2,isign);

    /**** copy data vector to images ****/
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	  AREF3(img1->data,z,y,x,ysize,xsize) =
	    *(data+(y+1+(x*ysize))*2-1);
	  AREF3(img2->data,z,y,x,ysize,xsize) =
	    *(data+(y+1+(x*ysize))*2);
      }	
    }
  }
}

/************************************************************************/
/**    void fourn(data,nn,ndim,isign)  (from Numerical Recipes in C)   **/
/************  Complex-to-complex multi-dimensional FFT  ****************/
/**  Replaces contents of  data[]  by its  ndim -dimensional Fourier   **/
/**  transform or scaled inverse transform, as  isign = +1 or -1 resp. **/
/**  Vector  nn[1..ndim]  contains size along each dimension (no. of   **/
/**  complex values) which must all be powers of 2. Array  data[1..    **/
/**  ..2*(nn[1]*..nn[ndim])]  is arranged in the sequence              **/
/**      data[1][1]...[1][1]  = real part of point (1,1,..,1)          **/
/**      data[1][1]...[1][2]  = imag  "    "    "      "               **/
/**      data[1][1]...[2][1]  = real  "    "    "  (1,1,..,2)          **/
/**      data[1][1]...[2][2]  = imag  "    "    "      "               **/
/**  etc., with indices in same order as dimensions in  nn, changing   **/
/**  more rapidly going left to right.                                 **/
/**  (Note use of Numerical Recipes array-addressing conventions.)     **/
/************************************************************************/
#include <math.h>

#define SWAP(a,b) tempr=(a);(a)=(b);(b)=tempr

void fourn(data,nn,ndim,isign)
float data[];
int nn[],ndim,isign;
{
  int i1,i2,i3,i2rev,i3rev,ip1,ip2,ip3,ifp1,ifp2;
  int ibit,idim,k1,k2,n,nprev,nrem,ntot;
  float tempi,tempr;
  double theta,wi,wpi,wpr,wr,wtemp;
  
  ntot=1;
  for (idim=1;idim<=ndim;idim++)
    ntot *= nn[idim];
  nprev=1;
  for (idim=ndim;idim>=1;idim--) {
    n=nn[idim];
    nrem=ntot/(n*nprev);
    ip1=nprev << 1;
    ip2=ip1*n;
    ip3=ip2*nrem;
    i2rev=1;
    for (i2=1;i2<=ip2;i2+=ip1) {
      if (i2 < i2rev) {
	for (i1=i2;i1<=i2+ip1-2;i1+=2) {
	  for (i3=i1;i3<=ip3;i3+=ip2) {
	    i3rev=i2rev+i3-i2;
	    SWAP(data[i3],data[i3rev]);
	    SWAP(data[i3+1],data[i3rev+1]);
	  }
	}
      }
      ibit=ip2 >> 1;
      while (ibit >= ip1 && i2rev > ibit) {
	i2rev -= ibit;
	ibit >>= 1;
      }
      i2rev += ibit;
    }
    ifp1=ip1;
    while (ifp1 < ip2) {
      ifp2=ifp1 << 1;
      theta=isign*6.28318530717959/(ifp2/ip1);
      wtemp=sin(0.5*theta);
      wpr = -2.0*wtemp*wtemp;
      wpi=sin(theta);
      wr=1.0;
      wi=0.0;
      for (i3=1;i3<=ifp1;i3+=ip1) {
	for (i1=i3;i1<=i3+ip1-2;i1+=2) {
	  for (i2=i1;i2<=ip3;i2+=ifp2) {
	    k1=i2;
	    k2=k1+ifp1;
	    tempr=wr*data[k2]-wi*data[k2+1];
	    tempi=wr*data[k2+1]+wi*data[k2];
	    data[k2]=data[k1]-tempr;
	    data[k2+1]=data[k1+1]-tempi;
	    data[k1] += tempr;
	    data[k1+1] += tempi;
	  }
	}
	wr=(wtemp=wr)*wpr-wi*wpi+wr;
	wi=wi*wpr+wtemp*wpi+wi;
      }
      ifp1=ifp2;
    }
    nprev *= n;
  }
}

#undef SWAP

/*********************************************************/
/**	swapquad					**/
/** swap quadrants 1&3, and 2&4				**/
/*********************************************************/
swapquad(img)
image_type *img;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  float *buffer;

  /**** check image dimensions ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** allocate data space ****/
  buffer = (float*)malloc(xsize*ysize*zsize*sizeof(float));
  if(buffer == NULL) printf("ERROR swapquad: cannot allocate buffer array\n");

  /**** copy images into data vector ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<hafy;y++){
      for(x=0;x<hafx;x++){
	AREF3(buffer,z,y,x,ysize,xsize) =
	  AREF3(img->data,z,y+hafy,x+hafx,ysize,xsize);
	AREF3(buffer,z,y+hafy,x+hafx,ysize,xsize) =
	  AREF3(img->data,z,y,x,ysize,xsize);
	AREF3(buffer,z,y,x+hafx,ysize,xsize) =
	  AREF3(img->data,z,y+hafy,x,ysize,xsize);
	AREF3(buffer,z,y+hafy,x,ysize,xsize) =
	  AREF3(img->data,z,y,x+hafx,ysize,xsize);
      }	
    }
  }

  /**** swap data pointer ****/
  free(img->data);
  img->data = buffer;
}

/*********************************************************/
/**	hanning						**/
/** apply a hanning window (rolls off to zero at edges)	**/
/*********************************************************/
hanning_img(img)
image_type *img;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  float val;

  /**** check image dimensions ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** apply hanning window ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<hafy;y++){
      for(x=0;x<hafx;x++){
	val = 0.5*(1.0-cos(2*PI*(float)x/((float)(xsize-1)))) *
	      0.5*(1.0-cos(2*PI*(float)y/((float)(xsize-1))));
        AREF3(img->data,z,y,x,ysize,xsize)                     *= val;
        AREF3(img->data,z,y,(xsize-1)-x,ysize,xsize)           *= val;
        AREF3(img->data,z,(ysize-1)-y,x,ysize,xsize)           *= val;
        AREF3(img->data,z,(ysize-1)-y,(xsize-1)-x,ysize,xsize) *= val;
      }
    }
  }
}

/*********************************************************/
/**	lopass						**/
/** apply a lopass to the FFT at a radius defined by	**/
/** freq, which is a fraction of the image size.	**/
/*********************************************************/
lopass_img(img,freq)
image_type *img;
float freq;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  float radius,thresh;

  /**** check image dimensions ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** compute threshold ****/
  thresh = freq*(float)(xsize+ysize)/2.0;

  /**** apply lopass filter ****/
   for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	radius = sqrt((float)((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)));
	if(radius > thresh){
	  AREF3(img->data,z,y,x,ysize,xsize) = 0.0;
	}
      }
    }
  }
}

/*********************************************************/
/**	hipass						**/
/** apply a hipass to the FFT at a radius defined by	**/
/** freq, which is a fraction of the image size.	**/
/*********************************************************/
hipass_img(img,freq)
image_type *img;
float freq;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  float radius,thresh;

  /**** check image dimensions ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** compute threshold ****/
  thresh = freq*(float)(xsize+ysize)/2.0;

  /**** apply hipass filter ****/
   for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	radius = sqrt((float)((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)));
	if(radius <= thresh){
	  AREF3(img->data,z,y,x,ysize,xsize) = 0.0;
	}
      }
    }
  }
}

/*********************************************************/
/**	magphase					**/
/** converts a real/imaginary pair of images into a	**/
/** phase/magnitude pair.				**/
/*********************************************************/
magphase(img1,img2)
image_type *img1,*img2;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  image_type *img3,*img4;
  
  /**** check image dimensions ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  if(xsize != img2->xsize ||
     ysize != img2->ysize ||
     zsize != img2->zsize ){
       printf("ERROR magphase: image dimension mismatch\n");
       exit(1);
  }

  /**** create new images for output ****/
  img3 = make_img(img1->filename,img1->comment,img1->type,xsize,ysize,zsize);
  img4 = make_img(img2->filename,img2->comment,img2->type,xsize,ysize,zsize);

   /**** convert to magnitude phase ****/
   for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){

	/**** compute magnitude ****/
	AREF3(img3->data,z,y,x,ysize,xsize) = 
	  sqrt(AREF3(img1->data,z,y,x,ysize,xsize) *
	       AREF3(img1->data,z,y,x,ysize,xsize) +
	       AREF3(img2->data,z,y,x,ysize,xsize) *
	       AREF3(img2->data,z,y,x,ysize,xsize));

	/**** compute phase ****/
	if(AREF3(img1->data,z,y,x,ysize,xsize) != 0.0){
	  AREF3(img4->data,z,y,x,ysize,xsize) = 
	    atan2(
		  AREF3(img2->data,z,y,x,ysize,xsize),
		  AREF3(img1->data,z,y,x,ysize,xsize));
	}else{
	  AREF3(img3->data,z,y,x,ysize,xsize) = 0.0;
	}
      }
    }
  }

  /**** swap data pointers to put result into input images ****/
  img1->data = img3->data;
  img2->data = img4->data;
}

/*********************************************************/
/**	realimag					**/
/** converts a magnitude/phase pair of images into a	**/
/** real/imaginary pair.				**/
/*********************************************************/
realimag(img1,img2)
image_type *img1,*img2;
{
  int x,y,z,xsize,hafx,ysize,hafy,zsize;
  image_type *img3,*img4;
  
  /**** check image dimensions ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  if(xsize != img2->xsize ||
     ysize != img2->ysize ||
     zsize != img2->zsize ){
       printf("ERROR realimag: image dimension mismatch\n");
       exit(1);
  }

  /**** create new images for output ****/
  img3 = make_img(img1->filename,img1->comment,img1->type,xsize,ysize,zsize);
  img4 = make_img(img2->filename,img2->comment,img2->type,xsize,ysize,zsize);

   /**** convert to magnitude phase ****/
   for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){

	/**** compute real ****/
	AREF3(img3->data,z,y,x,ysize,xsize) = 
	  AREF3(img1->data,z,y,x,ysize,xsize) *
	    cos(AREF3(img2->data,z,y,x,ysize,xsize));

	/**** compute imaginary ****/
	AREF3(img4->data,z,y,x,ysize,xsize) = 
	  AREF3(img1->data,z,y,x,ysize,xsize) *
	    sin(AREF3(img2->data,z,y,x,ysize,xsize));

      }
    }
  }

  /**** swap data pointers to put result into input images ****/
  img1->data = img3->data;
  img2->data = img4->data;
}


