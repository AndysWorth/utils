/**********************************************************************

  gtrsimg - randomly (Gaussian) Translate Rotate and Scale image.

This routine translates rotates, and scales the input image randomly
with 0 means and the given variances.

This program calls the program "trsimg" to do the translation etc.

........................................................................

Required Arguments:

-i file		: input image
-i# file	: label file to gtrs along with -i file
-o file		: output image
-oldx num	: current location of image center (x)
-oldy num	: current location of image center (y)
-trans_var num	: variance of translation
-theta_var num	: variance of rotation (in degrees)
-scale_var num	: variance of scale change (x)
-idum int	: random seed

Optional Arguments:

-test howmany	: makes a histogram of a random value instead
		  Calls the random routine "howmany" times.
-showonly	: prints the system call to TRS the image instead
		  of actually making the system call.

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

char	 	i_name[200], o_name[200];
float 		oldx, oldy, newx, newy, theta, sx, sy;
float 		trans_var, theta_var, scale_var;
int		idum, showonly;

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

  /**** read the file names ****/
  if(is_arg("-i",argc,argv)) {
    strcpy(i_name,stringval("-i",argc,argv));
    } /* if -i */

  if(is_arg("-o",argc,argv)) {
    strcpy(o_name,stringval("-o",argc,argv));
    } /* if -o */

  /* read other required arguments */
  if(is_arg("-oldx",argc,argv)) oldx = floatval("-oldx",argc,argv);
  else printf("ERROR (gtrsimg.c): -oldx required\n");
  if(is_arg("-oldy",argc,argv)) oldy = floatval("-oldy",argc,argv);
  else printf("ERROR (gtrsimg.c): -newy required\n");

  if(is_arg("-trans_var",argc,argv))
	trans_var = floatval("-trans_var",argc,argv);
  else printf("ERROR (gtrsimg.c): -trans_var required\n");

  if(is_arg("-theta_var",argc,argv))
	theta_var = floatval("-theta_var",argc,argv);
  else printf("ERROR (gtrsimg.c): -theta_var required\n");

  if(is_arg("-scale_var",argc,argv))
	scale_var = floatval("-scale_var",argc,argv);
  else printf("ERROR (gtrsimg.c): -scale_var required\n");

  if(is_arg("-idum",argc,argv))
	idum = intval("-idum",argc,argv);
  else printf("ERROR (gtrsimg.c): -idum required\n");

  if(is_arg("-showonly",argc,argv)) showonly = -1;
  else showonly = 0;

  if(is_arg("-test",argc,argv))
    test_it(intval("-test",argc,argv));
  else do_it(argc,argv);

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
 * test_it
 *
 *--------------------------------------------------------*/

test_it(howmany)
int	howmany;
{
float	rx;
int	irx, rx_hist[31];
int	idum,i;

  for(i=0; i<31; i++) {
    rx_hist[i] = 0;
    } /* for i */

/*  idum = 1; */
  for(i=0; i<howmany; i++) {
    rx = gasdev(&idum) * trans_var;
    irx = (int)rint((double)rx) + 15;
    if(irx < 0) irx = 0;
    if(irx > 30) irx = 30;
    rx_hist[irx]++;
    } /* for i */

  for(i=0; i<31; i++) {
    printf("%6d,%6d\n",i,rx_hist[i]);
    } /* for i */

} /* test_it */

/*--------------------------------------------------------
 * 
 * do_it - gtrsimg
 *
 *--------------------------------------------------------*/

do_it(argc,argv)
int argc;
char *argv[];
{
char	syscmd[500],str[5];
float	rx,ry,rtheta,rxscale,ryscale;
int	i;

  rx = -1;
  ry = -2;
  rtheta = -3;
  rxscale = -4;
  ryscale = -5;

/*  idum = 1; */
  rx = gasdev(&idum) * trans_var;
  if(showonly) printf("rx = %g\n",rx);
  ry = gasdev(&idum) * trans_var;
  if(showonly) printf("ry = %g\n",ry);
  rtheta = gasdev(&idum) * theta_var;
  if(showonly) printf("rtheta = %g\n",rtheta);
  rxscale = gasdev(&idum);
  if (rxscale >= 0.0) rxscale = rxscale * scale_var + 1.0;
  else rxscale = 1.0/((1.0-rxscale) * scale_var + 1.0);
  if(showonly) printf("rxscale = %g\n",rxscale);
  ryscale = gasdev(&idum);
  if (ryscale >= 0.0) ryscale = ryscale * scale_var + 1.0;
  else ryscale = 1.0/((1.0-ryscale) * scale_var + 1.0);
  if(showonly) printf("ryscale = %g\n",ryscale);

  sprintf(syscmd,"trsimg -i %s -o %s -oldx %g -oldy %g -newx %g -newy %g -theta %g -sx %g -sy %g",
	i_name, o_name, oldx, oldy, 
	oldx+rx, oldy+ry, rtheta, rxscale, ryscale);

  if(showonly) printf("calling trsimg with:\n%s\n",syscmd);
  else system(syscmd);

  /**** do the same to any label files ****/
  for(i=0;i<10;i++){
    sprintf(str,"-i%1d",i);
    if(is_arg(str,argc,argv)){
      sprintf(i_name,"%s.vim",stringval(str,argc,argv));
      sprintf(o_name,"%s.trs.vim",stringval(str,argc,argv));
      sprintf(syscmd,"trsimg -i %s -o %s -oldx %g -oldy %g -newx %g -newy %g -theta %g -sx %g -sy %g",
        i_name, o_name, oldx, oldy, 
	oldx+rx, oldy+ry, rtheta, rxscale, ryscale);

      if(showonly) printf("calling trsimg with:\n%s\n",syscmd);
      else system(syscmd);
      } /* if */
    } /* for i */

} /* do_it */
