#include "maineye.h"
#include <sys/param.h>

void usage() { fprintf(stderr,"\
                                                                    \n\
Usage: chg_img_vals {-V} {-v octnum} -i ifile -o ofile -change int1 -to int2\n\
                                                                    \n\
 - change all pixels that have are int1 to int2                     \n\
                                                                    \n\
 Required Arguments:                                                \n\
                                                                    \n\
 -i         (.img file)  input label image                          \n\
 -o         (.img file)  output image                               \n\
 -change    (short) value to be changed                             \n\
 -to        (short) change value to this                            \n\
                                                                    \n\
 -V                         verbose flag (sets all debug flags)     \n\
 -v           (octnum)      set debug flags to octnum               \n\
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

#define NUMREQARGS 1

#define MAXLABELS 10
#define MAXPARAMS 10

/*****************************
 * 
 *  Global variables
 *
 *****************************/

int debugflags;		/* for debugging, verbose output, etc */

int intval();
char *stringval();
float floatval();

/*--------------------------------------------------------
 * 
 * do_it - chg_img_vals
 *
 *--------------------------------------------------------*/
do_it(i_img,o_img,change,to)
short 		*i_img, *o_img, change, to;
{
short 	this_label;
int	i,x,y,xsize,ysize,foundit;

  /* initialize */
  xsize = 256;
  ysize = 256;

  /* for each pixel in this input image */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){

      this_label = AREF(i_img,y,x,xsize);
      if(this_label == change) {
        AREF(o_img,y,x,xsize) = to;
	} /* if changing */
      else AREF(o_img,y,x,xsize) = this_label;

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
short 		*i_img, *o_img;
short		change, to;
int		i, next_arg=1, nitems;
FILE 		*fp;
char		oname[MAXPATHLEN];

  i_img = NULL;
  o_img = NULL;

  /* parse command line */
  debugflags=NUTHIN; 				/* set default flags */
  while (argc>NUMREQARGS && *argv[next_arg] == '-') {

    if (strcmp(argv[next_arg],"-i")==0) { 
      i_img = (short*)malloc(256*256*sizeof(short));
      fp = fopen(argv[next_arg+1],"r");
      if(fp == NULL) {
	fprintf(stderr,"Couldn't read %s (fp=NUL)\n", argv[next_arg+1]);
	exit(1);
        } /* read error */
      nitems = fread(i_img,sizeof(short),256*256,fp);
      if(nitems != 256*256) {
	fprintf(stderr,"Couldn't read %s (nitems=%d)\n",
		argv[next_arg+1],nitems);
	exit(1);
	} /* read error */
      fclose(fp);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-o")==0) { 
      o_img = (short*)malloc(256*256*sizeof(short));
      strcpy(oname,argv[next_arg+1]);	/* get output file name */
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-change")==0) { 
      change = (short)atoi(argv[next_arg+1]);
      argc--; next_arg++;			/* and skip this arg */
      } /* if */

    else if (strcmp(argv[next_arg],"-to")==0) { 
      to = (short)atoi(argv[next_arg+1]);
      argc--; next_arg++;			/* and skip this arg */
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
  if (i_img==NULL) {
    fprintf(stderr,"chg_img_vals: ERROR: missing input filename: -i\n");
    usage();
    } /* if no image */
  if (oname[0]==0) {
    fprintf(stderr,"chg_img_vals: ERROR: missing output filename: -o\n");
    usage();
    } /* if no image */

  do_it(i_img,o_img,change,to);

  /**** write out result ****/
  fp = fopen(oname,"w");
  if(fp==NULL) {
    fprintf(stderr,"ERROR chg_img_vals: can't open output file %s\n", oname);
    exit(1);
    } /* if */
  fwrite(o_img,sizeof(short),256*256,fp);
  fclose(fp);

} /* main */
