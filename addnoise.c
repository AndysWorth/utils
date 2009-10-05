/*********************************************************

	addnoise - add Gaussian white noise to an image

........................................................................

Required Arguments:

-i file		: input image
-o file		: output image
-var num	: variance of noise
-idum int	: random seed

Optional Arguments: (none)

*********************************************************/

#include "maineye.h"

/*****************************
 * 
 *  Global Constants
 *
 *****************************/

/*****************************
 * 
 *  Global variables
 *
 *****************************/

image_type 	*i_img, *o_img;
int 		xsize, ysize;
float 		var;
int		idum;

/*--------------------------------------------------------
 * 
 * main - reads arguments and initializes
 *
 *--------------------------------------------------------*/
main(argc,argv)
{
  int intval();
  char *stringval();
  float floatval();

  /**** read the input files ****/

  if(is_arg("-i",argc,argv)) {
    i_img = read_img(stringval("-i",argc,argv));
    if(i_img->type == BYTE) convert_img(i_img,IMAGE,1/*scale*/);
    } /* if -i */
  else fprintf(stderr,
    "trsimg: ERROR: missing input filename: -i\n");

  if(is_arg("-o",argc,argv)) {
    o_img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
	IMAGE,i_img->xsize,i_img->ysize,i_img->zsize);
    } /* if -o */
  else fprintf(stderr,
    "trsimg: ERROR: missing input filename: -o\n");

  /* read other required arguments */
  if(is_arg("-var",argc,argv)) var = floatval("-var",argc,argv);
  else printf("ERROR (trsimg.c): -var required\n");

  if(is_arg("-idum",argc,argv))
	idum = intval("-idum",argc,argv);
  else printf("ERROR (gtrsimg.c): -idum required\n");

  if(is_arg("-defaults",argc,argv)) {
    i_img = read_img("results/pwtest.vim");
    o_img = make_img("results/tr.vim","",
	IMAGE,i_img->xsize,i_img->ysize,i_img->zsize);
    var = 1.0;
    }

  /* initialize */
  xsize = i_img->xsize;
  ysize = i_img->ysize;

  do_it();

  /**** process image ****/
  process_img(o_img,argc,argv);

  /**** write out result ****/
  if(is_arg("-o",argc,argv)) write_img(o_img);
  if(is_arg("-defaults",argc,argv)) write_img(o_img);

} /* main */

/*--------------------------------------------------------
 * 
 * the following taken from Numerical Recipies in C
 *
 *--------------------------------------------------------*/

#define M1 259200
#define IA1 7141
#define IC1 54773
#define RM1 (1.0/M1)
#define M2 134456
#define IA2 8121
#define IC2 28411
#define RM2 (1.0/M2)
#define M3 243000
#define IA3 4561
#define IC3 51349

float ran1(idum)
int *idum;
{
	static long ix1,ix2,ix3;
	static float r[98];
	float temp;
	static int iff=0;
	int j;
	void nrerror();

	if (*idum < 0 || iff == 0) {
		iff=1;
		ix1=(IC1-(*idum)) % M1;
		ix1=(IA1*ix1+IC1) % M1;
		ix2=ix1 % M2;
		ix1=(IA1*ix1+IC1) % M1;
		ix3=ix1 % M3;
		for (j=1;j<=97;j++) {
			ix1=(IA1*ix1+IC1) % M1;
			ix2=(IA2*ix2+IC2) % M2;
			r[j]=(ix1+ix2*RM2)*RM1;
		}
		*idum=1;
	}
	ix1=(IA1*ix1+IC1) % M1;
	ix2=(IA2*ix2+IC2) % M2;
	ix3=(IA3*ix3+IC3) % M3;
	j=1 + ((97*ix3)/M3);
	if (j > 97 || j < 1) printf("RAN1: This cannot happen.\n");
	temp=r[j];
	r[j]=(ix1+ix2*RM2)*RM1;
	return temp;
}

#undef M1
#undef IA1
#undef IC1
#undef RM1
#undef M2
#undef IA2
#undef IC2
#undef RM2
#undef M3
#undef IA3
#undef IC3

float gasdev(idum)
int *idum;
{
	static int iset=0;
	static float gset;
	float fac,r,v1,v2;
	float ran1();

	if  (iset == 0) {
		do {
			v1=2.0*ran1(idum)-1.0;
			v2=2.0*ran1(idum)-1.0;
			r=v1*v1+v2*v2;
		} while (r >= 1.0);
		fac=sqrt(-2.0*log(r)/r);
		gset=v1*fac;
		iset=1;
		return v2*fac;
	} else {
		iset=0;
		return gset;
	}
}

/*--------------------------------------------------------
 * 
 * do_it - addnoise
 *
 *--------------------------------------------------------*/

do_it()
{
int	x,y,xl,xh,yl,yh;
double	xp,yp,z1,z2,z3,z4,za,zb,zp;
double	cosT, sinT, cosTsq, sinTsq, rtheta;

  /* for each pixel in this input image */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){

        AREF(o_img->data,y,x,xsize) = 
		AREF(i_img->data,y,x,xsize) + gasdev(&idum) * var;

      } /* for x */
    } /* for y */

} /* do_it */
