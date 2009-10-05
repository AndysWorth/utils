/*********************************************************/
/**	makefilt					**/
/** generates a filter of the specified type		**/
/**							**/
/**	-f file		convolution filter file 	**/
/**	-v value	value 				**/
/**	-fx size	filter x size			**/
/**	-fy size	filter y size			**/	
/**	-fz size	filter z size (# orientations)	**/
/**	-fs scale	filter scale			**/
/**	-ft type	filter type:			**/
/**		coop		cooperative filter	**/
/**		gauss		Gaussian filter		**/
/**		gaussline	Gaussian line filter	**/
/**		gabor		Gabor filter		**/
/**		agabor		averaged Gabor filter	**/
/**		dog		Diff of Gaussian filter	**/
/**		adog		averaged DOG filter	**/
/**		asog		averaged SOG filter	**/
/**	-Sb value	max for shunt (SOG only)	**/
/**	-Sd value	min for shunt (SOG only)	**/
/**		haflinefilt	line filter for reconstr**/
/**		linefilt	line filter for reconstr**/
/**		shiftgauss	shifted	Gaussian 	**/
/**		shiftdog	shifted	dog	 	**/
/**		sobel		Sobel filter		**/
/**	-d		display also			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-n  val		normalize image [range=val]	**/
/** -normfilt 		gives all z-planes the same nrg	**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-V		verbose (run-time printing)	**/
/*********************************************************/
#include "maineye.h"

int verbose=0;

main(argc,argv)
int argc;
char **argv;
{
  image_type *filt;
  int arg,intval();
  char *stringval(),filename[80];
  float floatval();
  int fx,fy,fz;
  float fs;

  if(is_arg("-V",argc,argv)) verbose = -1; else verbose=0;

  /**** initialize dimensions ****/
  if(is_arg("-fx",argc,argv)) fx = intval("-fx",argc,argv); else fx=5;
  if(is_arg("-fy",argc,argv)) fy = intval("-fy",argc,argv); else fy=5;
  if(is_arg("-fz",argc,argv)) fz = intval("-fz",argc,argv); else fz=1;
  if(is_arg("-fs",argc,argv))fs = floatval("-fs",argc,argv); else fs=1.0;
  if(!is_arg("-ft",argc,argv)){
    printf("ERROR makefilt: -ft required\n");
    exit(0);
  }
  if(is_arg("-f",argc,argv)) strcpy(filename,stringval("-f",argc,argv));
  if(is_arg("-o",argc,argv)) strcpy(filename,stringval("-o",argc,argv));

  if(strcmp(stringval("-ft",argc,argv),"sobel")==0) {
    fx = 3; fy = 3; fz = 2;
    } /* if sobel */

  /**** generate the filter ****/
  filt = make_img(filename,stringval("-c",argc,argv),
		  FILTER,fx,fy,fz);
  if(strcmp(stringval("-ft",argc,argv),"coop")==0)
    coop_filt(filt,fs,floatval("-v",argc,argv));
  if(strcmp(stringval("-ft",argc,argv),"gauss")==0)
    gauss_filt(filt,fs);
  /* if(strcmp(stringval("-ft",argc,argv),"gaussline")==0)
    gaussline_filt(filt,fs);
    */
  if(strcmp(stringval("-ft",argc,argv),"gabor")==0)
    gabor_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"agabor")==0)
    agabor_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"dog")==0)
    dog_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"adog")==0)
    adog_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"asog")==0)
    asog_filt(filt,fs,floatval("-Sb",argc,argv),floatval("-Sd",argc,argv));
  if(strcmp(stringval("-ft",argc,argv),"dog2")==0)
    dog_filt2(filt);
  if(strcmp(stringval("-ft",argc,argv),"sog")==0)
    sog_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"sog2")==0)
    sog_filt2(filt);
  if(strcmp(stringval("-ft",argc,argv),"haflinefilt")==0)
    hafline_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"linefilt")==0)
    line_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"shiftgauss")==0)
    shiftgauss_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"shiftdog")==0)
    shiftdog_filt(filt,fs);
  if(strcmp(stringval("-ft",argc,argv),"sobel")==0) {
    sobel_filt(filt);
    } /* if sobel */

  /**** process image ****/
  process_img(filt,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( filt);
  if(is_arg("-f",argc,argv)) write_img(   filt);
  if(is_arg("-o",argc,argv)) write_img(   filt);
}


/*********************************************************/
/**	coop filter					**/
/** generates a cooperative filter (propellor shape)	**/
/** Sigma determines the separation of the maximally	**/
/** responding lobes of the filter, and power deter-	**/
/** mines the orientational sharpness, 3=fuzzy, 9=sharp	**/
/*********************************************************/
coop_filt(filt,sigma,power)
image_type *filt;
float sigma,power;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  double g,dist,angle,orientation,dblx,dbly,hafpi;

  /**** check parameters ****/
  if(filt==NULL){printf("ERROR coop_filt: filt=NULL\n"); exit(1);}

  /**** initialize ****/
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  hafpi = PI/2.0;

  /**** generate cooperative filter ****/
  for(z=0;z<zsize;z++){
    orientation = PI/zsize * (zsize-z);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){

	/**** compute distance from center ****/
        dblx = (double)x-hafx;
        dbly = (double)y-hafy;
        dist = sqrt(dblx*dblx + dbly*dbly);

	/**** compute atan around full circle ****/
        angle = fabs(atan(dbly/dblx));
	if     (dblx==0.0 && dbly>=0.0)     angle = 0.0;
	else if(dblx==0.0 && dbly< 0.0)     angle = PI;
	else if(dblx> 0.0 && dbly>=0.0)     angle = hafpi - angle;
        else if(dblx> 0.0 && dbly< 0.0)     angle = hafpi + angle;
	else if(dblx< 0.0 && dbly< 0.0)     angle = PI + hafpi - angle;
	else			            angle = PI + hafpi + angle;

	/**** compute filter value at that point ****/
        /* LINUX CHANGED: g = -exp(-2.0 * pow((dist/sigma - 1.0) * (dist/sigma - 1.0)),2.0) *
            pow( cos(angle - orientation),  power); */
        g = -exp(-2.0 * pow((dist/sigma - 1.0) * (dist/sigma - 1.0),2.0) *
            pow( cos(angle - orientation),  power));


	/**** set value in filter array ****/
        AREF3(filt->data,z,y,x,ysize,xsize) = g;
      }
    }
    AREF3(filt->data,z,hafy,hafx,ysize,xsize) = 0.0;
  }
}

/*********************************************************/
/**	difference of gaussian filter			**/
/** generates a difference of Gaussian filter in filt	**/
/*********************************************************/
dog_filt(filt,sigma1)
image_type *filt;
float sigma1;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma2;
  float temp;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR dog_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  sigma2 = 1.6*sigma1;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        g1 = 1.0/(2*PI*sigma1*sigma1) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma1*sigma1));
        g2 = 1.0/(2*PI*sigma2*sigma2) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma2*sigma2));
        temp = g1-g2;
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
	if ((verbose)&&(z==0)) printf("%8.4f\t",temp);
      }
    if ((verbose)&&(z==0)) printf("\n");
    }
  }
}

/*********************************************************/
/**	averaged difference of gaussian filter		**/
/** generates a difference of Gaussian filter in filt	**/
/** AVERAGED over 100 values near the x,y point returned**/
/** NOTE: pass in value for inhibitory kernal and then	**/
/** make size of filter approx 3*this size		**/
/*********************************************************/
adog_filt(filt,sigma2)
image_type *filt;
float sigma2;
{
  int x,y,a1,a2,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma1;
  float rx,ry;
  float temp,fmin,fmax,fsum;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR adog_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  if (xsize<(int)3*sigma2-1)
 	 printf("WARNING adog_filt: xsize=%d too small\n",xsize);
  ysize = filt->ysize;
  if (ysize<(int)3*sigma2-1)
 	 printf("WARNING adog_filt: ysize=%d too small\n",ysize);
  zsize = filt->zsize;
  if (zsize!=1) printf("WARNING adog_filt: zsize!=1=%d\n",zsize);
  hafx = xsize/2;
  hafy = ysize/2;
  sigma1 = sigma2/1.6;

  fmin=fmax=fsum=0;

  /**** generate gaussian filter ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      temp = 0.0;
      for(a1=0;a1<=10;a1++){  /* average nearby 121 values */
        for(a2=0;a2<=10;a2++){  /* average nearby 121 values */
          rx = (float)x + (float)a1/10 - 0.5;
          ry = (float)y + (float)a2/10 - 0.5;
          g1 = 1.0/(2*PI*sigma1*sigma1) *
            exp(-1.0*((rx-hafx)*(rx-hafx)+(ry-hafy)*(ry-hafy))/
							(2*sigma1*sigma1));
          g2 = 1.0/(2*PI*sigma2*sigma2) *
            exp(-1.0*((rx-hafx)*(rx-hafx)+(ry-hafy)*(ry-hafy))/
							(2*sigma2*sigma2));
  
          temp += g1-g2;
        } /* for a2 */
      } /* for a1 */
      temp /= 121;
      AREF3(filt->data,0,y,x,ysize,xsize) = temp;
      if(verbose) printf("%7.3f\t",temp);
      fsum += temp;
      if (temp>fmax) fmax = temp;
      if (temp<fmin) fmin = temp;
    } /* for x */
    if(verbose) printf("\n");
  } /* for y */
  if(verbose) printf("min %f\tmax %f\tsum %f\n",fmin,fmax,fsum);
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      AREF3(filt->data,0,y,x,ysize,xsize) -= fsum/(xsize*ysize);
      if(verbose) printf("%7.3f\t",AREF3(filt->data,0,y,x,ysize,xsize));
    } 
    if(verbose) printf("\n");
  } 
}

/*********************************************************/
/**	averaged sum of gaussian filter			**/
/** generates a sum of Gaussian filter in filt		**/
/** AVERAGED over 100 values near the x,y point returned**/
/** NOTE: pass in value for inhibitory kernal and then	**/
/** make size of filter approx 3*this size		**/
/*********************************************************/
asog_filt(filt,sigma2,Bmax,Dmin)
image_type *filt;
float sigma2,Bmax,Dmin;
{
  int x,y,a1,a2,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma1;
  float rx,ry;
  float temp,fmin,fmax,fsum;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR asog_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  if (xsize<(int)3*sigma2-1)
 	 printf("WARNING asog_filt: xsize=%d too small\n",xsize);
  ysize = filt->ysize;
  if (ysize<(int)3*sigma2-1)
 	 printf("WARNING asog_filt: ysize=%d too small\n",ysize);
  zsize = filt->zsize;
  if (zsize!=1) printf("WARNING asog_filt: zsize!=1=%d\n",zsize);
  hafx = xsize/2;
  hafy = ysize/2;
  sigma1 = sigma2/1.6;

  fmin=fmax=fsum=0;

  /**** generate gaussian filter ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      temp = 0.0;
      for(a1=0;a1<=10;a1++){  /* average nearby 121 values */
        for(a2=0;a2<=10;a2++){  /* average nearby 121 values */
          rx = (float)x + (float)a1/10 - 0.5;
          ry = (float)y + (float)a2/10 - 0.5;
          g1 = 1.0/(2*PI*sigma1*sigma1) *
            exp(-1.0*((rx-hafx)*(rx-hafx)+(ry-hafy)*(ry-hafy))/
							(2*sigma1*sigma1));
          g2 = 1.0/(2*PI*sigma2*sigma2) *
            exp(-1.0*((rx-hafx)*(rx-hafx)+(ry-hafy)*(ry-hafy))/
							(2*sigma2*sigma2));
  
          temp += g1/Bmax+g2/Dmin;
        } /* for a2 */
      } /* for a1 */
      temp /= 121;
      AREF3(filt->data,0,y,x,ysize,xsize) = temp;
      if(verbose) printf("%7.3f\t",temp);
      fsum += temp;
      if (temp>fmax) fmax = temp;
      if (temp<fmin) fmin = temp;
    } /* for x */
    if(verbose) printf("\n");
  } /* for y */
  if(verbose) printf("min %f\tmax %f\tsum %f\n",fmin,fmax,fsum);
}

/*********************************************************/
/**     constrained difference of gaussian filter	**/
/*********************************************************/
/**     constrained difference of gaussian filter	**/
/** generates a difference of Gaussian filter in filt   **/
/** This version makes a filter with the following	**/
/** properties:						**/
/**	size = -fs size (input parameter)		**/
/** 	sigmaI/sigmaE = 1.6 (approximates 2nd deriv)	**/
/** 	Sum(DOG) = 0 	    (bias = 0)			**/
/** 	Amplitude (max-min) = 1				**/
/** This dog is found by starting with approximate 	**/
/** values and then iterating to make the discrete	**/
/** values match the above constraints.			**/
/*********************************************************/
cdog_filt(filt,size)
image_type *filt;
float size;
{
int	notDone,isize,x,y,z;
int	xsize,ysize,zsize,hafx,hafy;
float	temp,tfilt[50][50];
float	w1,w2,A1,A2;
float	sigmaI,sigmaE;
float	tmin,tmax,ampl,bias;
float	biasRatio,biasSlope,amplSlope;
float	oldbias,oldampl,oldA1,oldA2;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR cdog_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  if (xsize>50) printf("ERROR cdog_filt: xsize=%d too large\n",xsize);
  ysize = filt->ysize;
  if (ysize>50) printf("ERROR cdog_filt: ysize=%d too large\n",ysize);
  zsize = filt->zsize;
  if (zsize!=1) printf("WARNING cdog_filt: zsize!=1=%d\n",zsize);
  hafx = xsize/2;
  hafy = ysize/2;

  isize = (int)(size/2.0);
  w2 = 4.815891216 /(isize*isize); /* -Log(0.3/1.0) * 4 / size*size */
				/* 0.3 = ampl of inhib. kern @ edge */
				/* 1.0 = amplitude of dog */
				/* 4 because size=1/2 of filt */
  sigmaI = sqrt((double)1/(2.506628275 * w2)); /* 2.506... = sqrt(2*Pi) */
  sigmaE = sigmaI/1.6;
  w1 = 1/(2.506628275 * sigmaE * sigmaE); /* 2.506... = sqrt(2*Pi) */
  A1 = 2.0;	/* A1 = amplitude*2 = (1)*2 */
  A2 = 2.0/1.5969;	/* A2 = A1/1.5969 */

  /*** iterate to find A1 and A2 for discrete DOG ***/

  biasRatio =  1.5969; /* initial guestimate */
  biasSlope =  0.0395; /* initial guestimate */
  amplSlope = -1.8921; /* initial guestimate */
  oldbias = 0;
  oldampl = 0;
  oldA2 = 0;
  oldA1 = 0;
  notDone = 1;
  while (notDone) {
    tmin=tmax=bias=0.0;
    /**** generate gaussian filter ****/
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        temp = A1*exp(-1.0*w1*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)))
		- A2*exp(-1.0*w2*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)));
        bias+=temp;
        if (temp>tmax) tmax = temp;
        if (temp<tmin) tmin = temp;
        tfilt[x][y] = temp;
        } /* for x */
      } /* for y */
    ampl = tmax - tmin;
    if(verbose) printf("A1=%7.4f A2=%7.4f Amp=%7.4f Bias=%7.4f\n",A1,A2,ampl,bias);
    if (fabs(bias)>0.01) { /* bias is off, step in right direction */
      if (oldbias!=0) biasSlope = -(A2-oldA2)/(bias-oldbias);
				/* get a new estimation for the slope */
      oldA2 = A2;
      oldbias = bias;
      A2 += 0.75 * biasSlope * bias; 
      } /* if */
    else if (fabs(ampl-1)>0.01) { /* bias is ok but amplitude is off */
      if (oldampl!=0) amplSlope = -(A1-oldA1)/(ampl-oldampl);
      biasRatio = A1/A2;
      A2 = A1/biasRatio;
      oldA1 = A1;
      oldampl = ampl;
      A1 += 0.75 * amplSlope * (ampl-1);
      } /* else if */
    else notDone=0;
    } /* while */

  /* copy temp filter into real filter */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      AREF3(filt->data,0,y,x,ysize,xsize) = tfilt[x][y];
      if(verbose) printf("%7.3f ",tfilt[x][y]);
      } /* for x */
    if(verbose) printf("\n");
    } /* for y */
}

/*********************************************************/
/**	difference of gaussian filter #2		**/
/** generates a difference of Gaussian filter in filt	**/
/**  this version uses the kernels and parameters as	**/
/**  described in Grossberg & Mingolla, 1987.		**/
/*********************************************************/
dog_filt2(filt)
image_type *filt;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma2;
  float C_param, alpha, E_param, beta, B_param, D_param;
  float temp;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR dog_filt2: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /* the following parameters came from Grossberg & Mingolla, 1987 */
  C_param = 18.0;
  alpha   = 0.25;
  E_param = 0.5;
  beta    = 3.0;
  B_param = 90.0;
  D_param = 60.0;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	g1 = C_param * 
          exp(-0.30103*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (alpha*alpha));
        g2 = E_param *
          exp(-0.30103*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (beta*beta));
        temp = (B_param*g1)-(D_param*g2);
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
        if((verbose)&&(z==0)) printf("%8.4f\t",temp);
      }
      if((verbose)&&(z==0)) printf ("\n");
    }
  }
}

/*********************************************************/
/**	     sum of gaussian filter #2			**/
/** generates a sum of Gaussian filter in filt		**/
/**  this version uses the kernels and parameters as	**/
/**  described in Grossberg & Mingolla, 1987.		**/
/*********************************************************/
sog_filt2(filt)
image_type *filt;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma2;
  float C_param, alpha, E_param, beta, B_param, D_param;
  float temp;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR dog_filt2: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /* the following parameters came from Grossberg & Mingolla, 1987 */
  C_param = 18.0;
  alpha   = 0.25;
  E_param = 0.5;
  beta    = 3.0;
  B_param = 90.0;
  D_param = 60.0;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	g1 = C_param * 
          exp(-0.30103*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (alpha*alpha));
        g2 = E_param *
          exp(-0.30103*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (beta*beta));
        temp = g1+g2;
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
        if((verbose)&&(z==0)) printf("%8.4f\t",temp);
      }
      if((verbose)&&(z==0)) printf ("\n");
    }
  }
}

/*********************************************************/
/**	sum of gaussian filter			        **/
/** generates a sum of Gaussian filter in filt	        **/
/*********************************************************/
sog_filt(filt,sigma1)
image_type *filt;
float sigma1;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g1,g2,sigma2;
  float temp;

  /**** Initialize ****/
  if(filt==NULL){printf("ERROR sog_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  sigma2 = 1.6*sigma1;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        g1 = 1.0/(2*PI*sigma1*sigma1) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma1*sigma1));
        g2 = 1.0/(2*PI*sigma2*sigma2) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma2*sigma2));
        temp = g1+g2;
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
        if((verbose)&&(z==0)) printf("%8.4f\t",temp);
      }
      if((verbose)&&(z==0)) printf("\n");
    }
  }
}

/*********************************************************/
/**	flat filter					**/
/** generates a flat filter in filt by setting the 	**/
/** filter elements to val				**/
/*********************************************************/
flat_filt(filt,val)
image_type *filt;
float val;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR flat_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** generate flat filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(filt->data,z,y,x,ysize,xsize) = val;
      }
    }
  }
}

/*********************************************************/
/**	gaussian filter					**/
/** generates a Gaussian filter in filt			**/
/*********************************************************/
gauss_filt(filt,sigma)
image_type *filt;
float sigma;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR gauss_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        g = 1.0/(2*PI*sigma*sigma) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma*sigma));
        AREF3(filt->data,z,y,x,ysize,xsize) = g;
      }
    }
  }
}

/*********************************************************/
/**	gabor filter					**/
/** generates a Gabor filter in filt			**/
/*********************************************************/
gabor_filt(filt,scale)
image_type *filt;
float scale;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float expterm, sinterm, costerm, u, v, angle, scale1;
  float freq = 0.8;
  float temp;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR gabor_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  scale1 = 1.0/(scale * 2.5); /** 2.5 for compatibility with shiftgauss **/

  /**** generate gabor filter ****/
  for(z=0;z<zsize;z++){
    angle = PI/2.0 - (float)z/(float)zsize*PI;
    u = scale1*sin(angle);
    v = scale1*cos(angle);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        expterm = exp(-PI*( (x-hafx)*(x-hafx)*scale1*scale1 +
		            (y-hafy)*(y-hafy)*scale1*scale1 ));
/****
	costerm = cos((double)(2.0*PI*(u*(x-hafx) + v*(y-hafy))));
****/
	sinterm = sin((double)(2.0*PI*(u*(x-hafx) + v*(y-hafy))) * freq);
	temp = expterm * sinterm;
        if(verbose) printf("%7.3f ",temp);
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
      } /* for x */
    if(verbose) printf("\n");
    } /* for y */
  if(verbose) printf("\n");
  } /* for z */
}

/*********************************************************/
/**	agabor filter					**/
/** generates an AVERAGED normalized Gabor filter in	**/
/**  filt.						**/
/*********************************************************/
agabor_filt(filt,scale)
image_type *filt;
float scale;
{
  int x,y,z,a1,a2,xsize,ysize,zsize;
  int hafx,hafy;
  float expterm, sinterm, costerm, u, v, angle, scale1;
  float freq = 0.8;
  float temp,fmin,fmax,fsum,rx,ry;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR gabor_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  scale1 = 1.0/(scale * 2.5); /** 2.5 for compatibility with shiftgauss **/

  /**** generate gabor filter ****/
  for(z=0;z<zsize;z++){
    angle = PI/2.0 - (float)z/(float)zsize*PI;
    u = scale1*sin(angle);
    v = scale1*cos(angle);
    fmin=fmax=fsum=0;
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
	temp = 0.0;
        for(a1=0;a1<=10;a1++){  /* average nearby 121 values */
          for(a2=0;a2<=10;a2++){  /* average nearby 121 values */
            rx = (float)x + (float)a1/10 - 0.5;
            ry = (float)y + (float)a2/10 - 0.5;

            expterm = exp(-PI*( (rx-hafx)*(rx-hafx)*scale1*scale1 +
		            (ry-hafy)*(ry-hafy)*scale1*scale1 ));
	    sinterm = sin((double)(2.0*PI*(u*(rx-hafx) + v*(ry-hafy))) * freq);
	    temp += expterm * sinterm;
            } /* for a2 */
          } /* for a1 */
        temp /= 121;
        AREF3(filt->data,z,y,x,ysize,xsize) = temp;
        if(verbose) printf("%7.3f\t",temp);
        fsum += fabs(temp);
        if (temp>fmax) fmax = temp;
        if (temp<fmin) fmin = temp;
        } /* for x */
      if(verbose) printf("\n");
      } /* for y */
    if(verbose) printf("\n");
    if(verbose) printf("min %f\tmax %f\tsum %f\n",fmin,fmax,fsum);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(filt->data,z,y,x,ysize,xsize) /= fsum;
        if(verbose) printf("%7.3f\t",AREF3(filt->data,z,y,x,ysize,xsize));
      } 
      if(verbose) printf("\n");
    } 
    if(verbose) printf("\n");
  } /* for z */
}

/*********************************************************/
/**	half line filter				**/
/** this filter is a line oriented in the proper 	**/
/** direction with a gaussian intensity profile, for	**/
/** use with -p reconstruct				**/
/** this increments orientations by PI/zsize instead of	**/
/** 2*PI/zsize to do colinear images			**/
/*********************************************************/
hafline_filt(filt,sigma)
image_type *filt;
float sigma;
{
  int x,y,z,xsize,ysize,zsize,hafx,hafy;
  float rmin,rmax;
  float r,theta=0,d_theta,g;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR line_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  d_theta = PI/zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** clear the filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(filt->data,z,y,x,ysize,xsize) = 0.0;
      }
    }
  }

  /**** generate line ****/
  rmax = sqrt((double)(xsize*xsize + ysize*ysize));
  rmin = -rmax;
  for(z=0;z<zsize;z++){
    theta = z*d_theta - PI/2.0;
    for(r=rmin;r<rmax;r++){
      x = (int)(r * cos(theta)) + hafx; 
      y = (int)(r * sin(theta)) + hafy;
      if(((x>=0) && (x<xsize)) && ((y>=0) && (y<ysize))){
        g = 1.0/(2*PI*sigma*sigma) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) /(2*sigma*sigma));
        AREF3(filt->data,z,y,x,ysize,xsize) = g;
      }
    }
  }
            
}

/*********************************************************/
/**	line filter					**/
/** this filter is a line oriented in the proper 	**/
/** direction with a gaussian intensity profile, for	**/
/** use with -p reconstruct				**/
/*********************************************************/
line_filt(filt,sigma)
image_type *filt;
float sigma;
{
  int x,y,z,xsize,ysize,zsize,hafx,hafy;
  float rmin,rmax;
  float r,theta=0,d_theta,g;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR line_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  d_theta = PI/zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** clear the filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(filt->data,z,y,x,ysize,xsize) = 0.0;
      }
    }
  }

  /**** generate line ****/
  rmax = sqrt((double)(xsize*xsize + ysize*ysize));
  rmin = -rmax;
  for(z=0;z<zsize;z++){
    theta = z*d_theta - PI/2.0;
    for(r=rmin;r<rmax;r++){
      x = (int)(r * cos(theta)) + hafx; 
      y = (int)(r * sin(theta)) + hafy;
      if(((x>=0) && (x<xsize)) && ((y>=0) && (y<ysize))){
        g = 1.0/(2*PI*sigma*sigma) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) /(2*sigma*sigma));
        AREF3(filt->data,z,y,x,ysize,xsize) = g;
      }
    }
  }
}

/*********************************************************/
/**	shifted dog filter				**/
/** Generates a series of directional filters by 	**/
/** subtracting one DOG from another shifted in a	**/
/** direction theta. Theta is varied through 2*PI to	**/
/** fill each z-plane of filt with a different filter.	**/
/** e_sigma is the deviation of the excitatory gaussian	**/
/** and i_sigma is 1.6*e_sigma.				**/
/*********************************************************/
shiftdog_filt(filt,e_sigma)
image_type *filt;
float e_sigma;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float dx,dy,r,theta=0,d_theta,x2,y2;
  float e_gauss,i_gauss,on_dog,off_dog,i_sigma;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR dir_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  r = 0.1;
  d_theta = PI/zsize;
  i_sigma = 1.6 * e_sigma;

  /**** generate shifted dog filter ****/
  for(z=0;z<zsize;z++){
    theta = z*d_theta;
    dx = cos(theta); 
    dy = sin(theta);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){

        /**** generate the on-dog ****/
        x2 = (float)((x-hafx+dx)*(x-hafx+dx));
        y2 = (float)((y-hafy+dy)*(y-hafy+dy));
        e_gauss = 1.0/(2*PI*e_sigma*e_sigma) * 
			exp(-1.0*(x2+y2) / (2*e_sigma*e_sigma));
        i_gauss = 1.0/(2*PI*i_sigma*i_sigma) * 
			exp(-1.0*(x2+y2) / (2*i_sigma*i_sigma));
        on_dog = e_gauss - i_gauss;

        /**** generate the off-dog ****/
        x2 = (float)((x-hafx-dx)*(x-hafx-dx));
        y2 = (float)((y-hafy-dy)*(y-hafy-dy));
        e_gauss = 1.0/(2*PI*e_sigma*e_sigma) * 
			exp(-1.0*(x2+y2) / (2*e_sigma*e_sigma));
        i_gauss = 1.0/(2*PI*i_sigma*i_sigma) * 
			exp(-1.0*(x2+y2) / (2*i_sigma*i_sigma));
        off_dog = i_gauss - e_gauss;

        /**** off-dog to on-dog ****/
        AREF3(filt->data,z,y,x,ysize,xsize) = on_dog + off_dog;
      }
    }
  }
}

/*********************************************************/
/**	shifted gaussian filter				**/
/** Generates a series of directional filters by 	**/
/** subtracting one Gaussian from another shifted in a	**/
/** direction theta. Theta is varied through 2*PI to	**/
/** fill each z-plane of filt with a different filter	**/
/*********************************************************/
shiftgauss_filt(filt,sigma)
image_type *filt;
float sigma;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float dx,dy,r,theta=0,d_theta,x2,y2;
  float g1,g2;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR dir_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;
  r = 0.1;
  d_theta = PI/zsize;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    theta = z*d_theta;
    dx = cos(theta); 
    dy = sin(theta);
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        x2 = (float)((x-hafx+dx)*(x-hafx+dx));
        y2 = (float)((y-hafy+dy)*(y-hafy+dy));
        g1 = 1.0/(2*PI*sigma*sigma) * exp(-1.0*(x2+y2) / (2*sigma*sigma));
        x2 = (float)((x-hafx-dx)*(x-hafx-dx));
        y2 = (float)((y-hafy-dy)*(y-hafy-dy));
        g2 = 1.0/(2*PI*sigma*sigma) * exp(-1.0*(x2+y2) / (2*sigma*sigma));
        AREF3(filt->data,z,y,x,ysize,xsize) = g1-g2;
      }
    }
  }
}

/*********************************************************/
/**	gaussline filter				**/
/** this filter is a line oriented in the proper 	**/
/** direction, with a gaussian profile in the orthogonal**/
/** direction.						**/
/*********************************************************/
gaussline(filt,sigma)
image_type *filt;
float sigma;
{
  int x,y,z,xsize,ysize,zsize;
  int hafx,hafy;
  float g;

  /**** initialize ****/
  if(filt==NULL){printf("ERROR gauss_filt: filt=NULL\n"); exit(1);}
  xsize = filt->xsize;
  ysize = filt->ysize;
  zsize = filt->zsize;
  hafx = xsize/2;
  hafy = ysize/2;

  /**** generate gaussian filter ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        g = 1.0/(2*PI*sigma*sigma) *
          exp(-1.0*((x-hafx)*(x-hafx)+(y-hafy)*(y-hafy)) / (2*sigma*sigma));
        AREF3(filt->data,z,y,x,ysize,xsize) = g;
      }
    }
  }
}

/*--------------------------------------------------------------
 * 
 * sobel_filt - creates horizontal and vertical parts of the 
 * 		sobel filter.
 * 
 *  Magnitude = sqrt(G_h^2 + G_v^2)
 *  Direction = arctan(G_v/G_h)
 * 
 *--------------------------------------------------------------*/
sobel_filt(filt)
image_type *filt;
{

/* xsize = ysize = 3 */

  /* make horizontal line enhancement mask: G_h */
  AREF3(filt->data,0,0,0,3,3) = -1;
  AREF3(filt->data,0,0,1,3,3) = -2;
  AREF3(filt->data,0,0,2,3,3) = -1;

  AREF3(filt->data,0,1,0,3,3) =  0;
  AREF3(filt->data,0,1,1,3,3) =  0;
  AREF3(filt->data,0,1,2,3,3) =  0;

  AREF3(filt->data,0,2,0,3,3) =  1;
  AREF3(filt->data,0,2,1,3,3) =  2;
  AREF3(filt->data,0,2,2,3,3) =  1;

  /* make vertical line enhancement mask: G_v */
  AREF3(filt->data,1,0,0,3,3) = -1;
  AREF3(filt->data,1,0,1,3,3) =  0;
  AREF3(filt->data,1,0,2,3,3) =  1;

  AREF3(filt->data,1,1,0,3,3) = -2;
  AREF3(filt->data,1,1,1,3,3) =  0;
  AREF3(filt->data,1,1,2,3,3) =  2;

  AREF3(filt->data,1,2,0,3,3) = -1;
  AREF3(filt->data,1,2,1,3,3) =  0;
  AREF3(filt->data,1,2,2,3,3) =  1;

} /* sobel_filt */
