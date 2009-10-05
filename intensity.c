/*********************************************************/
/**     intensity                                       **/
/** prints intensity of image values along the given    **/
/** line.  Names of the input files to extract the      **/
/** intensities from are read from standard input and   **/
/** the output is written to standard output            **/
/**                                                     **/
/**     -x1 loc         starting x location             **/
/**     -y1 loc         starting y location             **/
/**     -x2 loc         ending x location               **/
/**     -y2 loc         ending y location               **/
/**     -z loc          z plane (optional)              **/
/**     -s num          separation value (optional)     **/
/**                     (horiz. dist. betweed plots)    **/
/**     -g              output in graph(1g) format      **/
/**     -m              output in mathematica format	**/
/**     -0              draw location of 0 inten (optnl)**/
/**                                                     **/
/*********************************************************/
 
/***********
USAGE EXAMPLE:

intensity -x1 55 -y1 112 -x2 216 -y2 130 -g <names >graphme
 
where "graphme" is an output file that will be created and
"names" is a file that has a list of names of images and z values
to be opened like: 
 
0 8_1_20.img
0 doc1.img 
1 ori1.img 
 
"names" can have up to 20 file names (see NUMIMAGES below) 
z values are the 3rd dimension (orientation)
 
***********/

#include "maineye.h"
#include <math.h>

#define NUMIMAGES 30
#define MAXDIST 724

/*** global variables ***/
  float datapoint[MAXDIST][NUMIMAGES];
  float dmax[NUMIMAGES],dmin[NUMIMAGES];
  float max[NUMIMAGES],min[NUMIMAGES];
  char filename[NUMIMAGES][30];
  int orientation[NUMIMAGES];
  /* float mult=1.0,plus=0.0; */
  int separation=-1;
  int showzero=0;
  int x_start,y_start,x_end,y_end,z=0;
  int inum,count;

main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();
  int notdone;

  /**** check the image ****/
  x_start = intval("-x1",argc,argv);
  y_start = intval("-y1",argc,argv);
  x_end = intval("-x2",argc,argv);
  y_end = intval("-y2",argc,argv);
  if(is_arg("-z",argc,argv)) z = intval("-z",argc,argv);
  if(is_arg("-s",argc,argv)) separation = intval("-s",argc,argv);
  if(is_arg("-0",argc,argv)) showzero = 1;

  if (sqrt((x_end-x_start)*(x_end-x_start)
	  +(y_end-y_start)*(y_end-y_start)) > MAXDIST) {
	  printf("intensity: Yikes! that line is longer than %d!\n",MAXDIST);
	  exit(1);
	  }

  inum = 0;  notdone=1;
  while (notdone) {
    scanf("%d%s",&orientation[inum],filename[inum]); 
    if (!filename[inum][0]) notdone=0;
    else {
      fprintf(stderr,"reading %s[%d]\n",filename[inum],orientation[inum]);
      img = read_img(filename[inum]);
      inten_img(img);
      inum++;
      }
    }
  if(separation != -1) scale_all();
  /* if(is_arg("-m",argc,argv)) mult=floatval("-m",argc,argv); */
  /* if(is_arg("-p",argc,argv)) plus=floatval("-p",argc,argv); */
  if(is_arg("-g",argc,argv)) out_graph();
  if(is_arg("-m",argc,argv)) out_math();
}

/*********************************************************/
/**	inten_img					**/
/** extracts datapoints, max, min, dmax, dmin		**/
/*********************************************************/
inten_img(img)
image_type *img;
{
int	i,x,y,xdist,ydist,temp;
double	fx,fy,xinc,yinc;
unsigned short	*uShort_ptr;

  xdist = abs(x_end-x_start);
  ydist = abs(y_end-y_start);

  if (xdist > ydist) {
    count = xdist;
    xinc = 1.0;
    yinc = (float)ydist/(float)xdist;
    }
  else {
    count = ydist;
    xinc = (float)xdist/(float)ydist;
    yinc = 1.0;
    }

  fx = (float) x_start + 0.499;
  fy = (float) y_start + 0.499;

  z = orientation[inum];

  for(i=0; i<count; i++) {
    x = (int)rint(fx);
    y = (int)rint(fy);
    if (img->type==BYTE)
      datapoint[i][inum] = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
    else if (img->type==IMAGE)
      datapoint[i][inum] = AREF3(img->data,z,y,x,img->ysize,img->xsize);
    else if (img->type==BRAIN) {
      uShort_ptr = (unsigned short *)img->byte;  /* coersion! */
      datapoint[i][inum] = AREF3(uShort_ptr,z,y,x,img->ysize,img->xsize);
      } /* if */
    else {
      printf("ERROR: intensity: only works on BYTE or IMAGE files\n");
      exit(1);
      }
    if (i==0) dmax[inum]=dmin[inum]=datapoint[0][inum];
    else {
	if (datapoint[i][inum]<dmin[inum])
		dmin[inum]=datapoint[i][inum];
	if (datapoint[i][inum]>dmax[inum])
		dmax[inum]=datapoint[i][inum];
	}
    fx += xinc;
    fy += yinc;
    }

  max[inum] = dmax[inum]; /* max & min to use to print out */
  min[inum] = dmin[inum]; /* because dmax & dmin are modified */
}

/*********************************************************/
/**	scale_all					**/
/** add an offset to each image intensity to stack them	**/
/*********************************************************/
scale_all()
{
int	i,j;

	for(i=1; i<inum; i++) {
	  for(j=0; j<count; j++)
		datapoint[j][i] += dmax[i-1]+separation-dmin[i];
	  dmax[i] += dmax[i-1]+separation - dmin[i];
	  dmin[i] = dmax[i-1]+separation;
	  }
}

/*********************************************************/
/**	out_graph					**/
/** print output in xgraph format			**/
/*********************************************************/
out_graph()
{
int	i,im;

  for(im=0; im<inum; im++) {
    for(i=0;i<count;i++) {
        printf("%d\t%f\n",i,datapoint[i][im]);
      } /* for i */
    /* printf("\n\n"); */
    /* if (showzero && max[im]>0 && min[im]<0) */
    /*   printf("%d\t%f\n%d\t%f\t\" \"\n\n",     0,dmin[im]-min[im], */
    /* 				        count,dmin[im]-min[im]); */
    printf("\"(%.0f, %.0f) %s\"\n\n",
		  min[im] ,max[im] ,filename[im]); /* add loc for label */
  } /* for im */
} /* out_graph */


/*********************************************************/
/**	out_math					**/
/** print output in mathematica format			**/
/*********************************************************/
out_math()
{
int	i,im;
int	num_printed, max_per_line;

  max_per_line = 5;
  for(im=0; im<inum; im++) {
    num_printed = 0;
    printf("%s = {\n",filename[im]);
    for(i=0;i<count;i++) {
        printf("%f",datapoint[i][im]);
        if (i<count-1) printf(", ");
	num_printed++;
	if(num_printed>=max_per_line) {
	  printf("\n");
	  num_printed=0;
	  } /* if */
      } /* for i */
    printf("}\n");
  } /* for im */
}

