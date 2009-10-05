#include "maineye.h"

void usage() { fprintf(stderr,"\
                                                                    \n\
Usage: addlnoise {-V} -l file -o file -idum int                     \n\
            l d p1 p2 {...}  l d p1 p2 {...}  l ...                 \n\
                                                                    \n\
 - add noise to an image separately for each given label using      \n\
    the given noise distribution and parameters.                    \n\
                                                                    \n\
 Required Arguments:                                                \n\
                                                                    \n\
 -l         (file)  input label image (should be .bim)              \n\
 -o         (file)  output image                                    \n\
 -idum      (int)   random seed                                     \n\
                                                                    \n\
 Following these are some number of < l d p1 p2 ... pn >:           \n\
                                                                    \n\
  l = <int> At pixels in the input image with this integer label,   \n\
            the output image will have a random value based on      \n\
            the following distribution and its required parameters: \n\
                                                                    \n\
  d = g <mean> <var> Gaussian (requires mean and variance)          \n\
  d = r <var>        Rayliegh (requires variance)                   \n\
                                                                    \n\
 Optional Arguments:                                                \n\
                                                                    \n\
 -i            file        input image (e.g. previous addlnoise    \n\
                                            output)                 \n\
 -V                         verbose flag (sets all debug flags)     \n\
 -v            octnum      set debug flags to octnum               \n\
 -default_val  float       if the label was not defined, give      \n\
                            the output image this value             \n\
 -gradient z a b1 b2 b3    multiply in a 3D gradient:               \n\
                        g(x,y,z) = a +b1x + b2y +b3z (all floats)   \n\
 								    \n");
 exit(2); } /* usage */

/*****************************
 * 
 *  Global Constants
 *
 *****************************/

/* diagnostic printing constants (in OCTAL) */ 
#define NUTHIN		000000
#define WHATDO		000001
#define ECHOARGS	000002

#define NUMREQARGS 3

#define MAXLABELS 10
#define MAXPARAMS 10

/*****************************
 * 
 *  Global variables
 *
 *****************************/

int idum;		/* random seed */

int debugflags;		/* for debugging, verbose output, etc */

int intval();
char *stringval();
float floatval();

/*--------------------------------------------------------
 * 
 * ran1 - taken from Numerical Recipies in C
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

float ran1()
{
	static long ix1,ix2,ix3;
	static float r[98];
	float temp;
	static int iff=0;
	int j;
	void nrerror();

	if (idum < 0 || iff == 0) {
		iff=1;
		ix1=(IC1-(idum)) % M1;
		ix1=(IA1*ix1+IC1) % M1;
		ix2=ix1 % M2;
		ix1=(IA1*ix1+IC1) % M1;
		ix3=ix1 % M3;
		for (j=1;j<=97;j++) {
			ix1=(IA1*ix1+IC1) % M1;
			ix2=(IA2*ix2+IC2) % M2;
			r[j]=(ix1+ix2*RM2)*RM1;
		}
		idum=1;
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

/*--------------------------------------------------------
 * 
 * gasdev - taken from Numerical Recipies in C
 *
 *--------------------------------------------------------*/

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

float gasdev()
{
	static int iset=0;
	static float gset;
	float fac,r,v1,v2;
	float ran1();

	if  (iset == 0) {
		do {
			v1=2.0*ran1()-1.0;
			v2=2.0*ran1()-1.0;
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
 * gaussian - Gaussian distribution
 * 
 *--------------------------------------------------------*/
double gaussian(mean,var)
double	mean,var;
{
double g1;

  g1 = gasdev() * var + mean;

  return(g1);

} /* gaussian */

/*--------------------------------------------------------
 * 
 * rayleigh - Rayleigh distribution
 * 
 *--------------------------------------------------------*/
double rayleigh(var)
double	var;
{
double g1,g2;

  g1 = gasdev() * var;
  g2 = gasdev() * var;

  /* square root of the sum of the squares of two gaussians */
  return(sqrt(g1*g1 + g2*g2));

} /* rayleigh */

/*--------------------------------------------------------
 * 
 * do_it - addlnoise
 *
 *--------------------------------------------------------*/
do_it(l_img,o_img,label,noise_type,params,num_labels,default_val,
		gr_z, gr_a,gr_b1,gr_b2,gr_b3)
image_type 	*l_img, *o_img;
int		label[MAXLABELS];
char		noise_type[MAXLABELS];
double		params[MAXLABELS][MAXPARAMS];
int		num_labels;
float		default_val;
double 		gr_z, gr_a,gr_b1,gr_b2,gr_b3;
{
unsigned char this_label;
int	i,x,y,xsize,ysize,foundit;
double	value;

  /* initialize */
  xsize = l_img->xsize;
  ysize = l_img->ysize;

  /* for each pixel in this input image */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){

      /* get the class label from the label image for this pixel */
      this_label = AREF(l_img->byte,y,x,xsize);

      /* find the type of noise to add for this label */
      for(i=0, foundit=-1 ; (i<num_labels && foundit==-1); i++) {
	if(label[i]==this_label) foundit = i;
	} /* for */

      if (foundit != -1) { /* calculate the value for this pixel */
	switch (noise_type[foundit]) {
          case 'g':
	    value = gaussian(params[foundit][0],params[foundit][1]);
	    break;
          case 'r':
	    value = rayleigh(params[foundit][0]);
	    break;
          } /* switch */
	} /* if */
      else value = default_val; /* use default if label value not defined */

      /* if -gradient was used, multiply in the specified gradient */
      if (gr_z != -1.0) value = value*(gr_a + gr_b1*x + gr_b2*y + gr_b3*gr_z);

      AREF(o_img->data,y,x,xsize) = (float)value;

      } /* for x */
    } /* for y */

} /* do_it */

/*--------------------------------------------------------
 * 
 * main - reads arguments and initializes
 *
 *--------------------------------------------------------*/
main(argc,argv)
int argc;
char **argv;
{
image_type 	*l_img, *o_img;
int		label[MAXLABELS];
char		noise_type[MAXLABELS];
double		params[MAXLABELS][MAXPARAMS];
int		i, num_labels, next_arg=1;
float		default_val;
double 		gr_z, gr_a,gr_b1,gr_b2,gr_b3;

  l_img = NULL;
  o_img = NULL;
  idum = -15623; /* some random number */
  default_val = 0.0;
  gr_z  = -1.0;	/* default saying no gradient should be used */

  /* parse command line */
  debugflags=NUTHIN; 				/* set default flags */
  while (argc>NUMREQARGS && *argv[next_arg] == '-') {

    if (strcmp(argv[next_arg],"-i")==0) { 
      o_img = read_img(argv[next_arg+1]);	/* read input file */
      if(o_img->type == BYTE) convert_img(o_img,IMAGE,1/*scale*/);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-l")==0) { 
      l_img = read_img(argv[next_arg+1]);	/* read input file */
      if(l_img->type != BYTE) 
	convert_img(l_img,BYTE,1/*scale*/);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-o")==0) { 
      if(l_img == NULL) {
	fprintf(stderr,"addlnoise: ERROR: -l must come before -o\n");
	exit(-1);
	} /* if error */
      o_img = make_img(argv[next_arg+1],stringval("-c",argc,argv),
	IMAGE,l_img->xsize,l_img->ysize,l_img->zsize);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-idum")==0) { 
      idum = atoi(argv[next_arg+1]);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-default_val")==0) { 
      default_val = (float)atof(argv[next_arg+1]);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-gradient")==0) { 
      gr_z  = atof(argv[next_arg+1]);
      gr_a  = atof(argv[next_arg+2]);
      gr_b1 = atof(argv[next_arg+3]);
      gr_b2 = atof(argv[next_arg+4]);
      gr_b3 = atof(argv[next_arg+5]);
      argc-=5; next_arg+=5;			/* and skip these args */
      } /* if */

    else if (*(argv[next_arg]+1)=='v') { 
      sscanf(argv[next_arg+1],"%o",&debugflags);
      } /* if */

    else if (*(argv[next_arg]+1)=='V') { 
      debugflags = -1; 				/* turn all flags ON */
      } /* if */

    else {
      fprintf(stderr,"Unknown argument: %s\n",argv[next_arg]);
      usage(); } /* else */
    argc--;
    next_arg++;
    } /* while */
  if(argc<NUMREQARGS) usage();

  /* make sure all required args were found */
  if (l_img==NULL) {
    fprintf(stderr,"addlnoise: ERROR: missing input filename: -l\n");
    usage();
    } /* if no image */
  if (o_img==NULL) {
    fprintf(stderr,"addlnoise: ERROR: missing output filename: -o\n");
    usage();
    } /* if no image */

  if(idum == -15623) { /* that same random number */
    printf("addlnoise: ERROR: -idum required\n");
    } /* if missing -idum argument */

  num_labels = 0;
  while(argc>NUMREQARGS) {
    label[num_labels] = atoi(argv[next_arg]);
    argc--; next_arg++;		/* next argument */
    noise_type[num_labels] = argv[next_arg][0];
    argc--; next_arg++;		/* next argument */

    switch(noise_type[num_labels]) {
      case 'g':
        params[num_labels][0] = atof(argv[next_arg]);	/* mean */
        argc--; next_arg++;		/* next argument */
        params[num_labels][1] = atof(argv[next_arg]);	/* var */
        argc--; next_arg++;		/* next argument */
	break;
      case 'r':
        params[num_labels][0] = atof(argv[next_arg]);	/* var */
        argc--; next_arg++;		/* next argument */
	break;
      default:
        fprintf(stderr,"addlnoise: ERROR: unknown distribution type: %c\n",
			noise_type[num_labels]);
	break;
      } /* switch */

    num_labels++;
    } /* while */

  if (debugflags&ECHOARGS) {
    fprintf(stderr,"\nEchoing arguments:\n");
    fprintf(stderr,"\tflags \t = %o\n",debugflags);
    fprintf(stderr,"\tl_img \t = %s\n",l_img->filename);
    fprintf(stderr,"\to_img \t = %s\n",o_img->filename);
    for(i=0; i<num_labels; i++) {
      fprintf(stderr,"\tlabel = %d\tnoise_type = %c",
		label[i],noise_type[i]);
      switch(noise_type[i]) {
        case 'g':
          fprintf(stderr,"\tmean = %g",params[i][0]);
          fprintf(stderr,"\tvar  = %g\n",params[i][1]);
	  break;
        case 'r':
          fprintf(stderr,"\tvar  = %g\n",params[i][0]);
	  break;
        } /* switch */
      } /* for i */
      if(gr_z != -1.0) { /* using gradient, echo arguments */
        fprintf(stderr,"\tgr_z \t = %g\n",gr_z);
        fprintf(stderr,"\tgr_a \t = %g\n",gr_a);
        fprintf(stderr,"\tgr_b1\t = %g\n",gr_b1);
        fprintf(stderr,"\tgr_b2\t = %g\n",gr_b2);
        fprintf(stderr,"\tgr_b3\t = %g\n",gr_b3);
        } /* if using gradient */
    } /* if echoing arguments */

  do_it(l_img,o_img,label,noise_type,params,num_labels,default_val,
		gr_z, gr_a,gr_b1,gr_b2,gr_b3);

  /**** process image ****/
  process_img(o_img,argc,argv);

  /**** write out result ****/
  write_img(o_img);

} /* main */
