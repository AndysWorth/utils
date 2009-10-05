#include "maineye.h"

void usage() { fprintf(stderr,"\
									\n\
Usage:	img2eps	-i infile -o outfile {options, any order}		\n\
									\n\
 -  convert image (.img .ged .bim .vim) to encapsulated postscript file	\n\
									\n\
 Required Arguments:							\n\
									\n\
	-i file		input image file				\n\
	-o file		output postscript file				\n\
									\n\
 Optional Arguments:							\n\
									\n\
	-inchx		output x dimension (float)inch			\n\
	-inchy		output y dimension (float)inch			\n\
	-c val		number of copies				\n\
	-b 		put boarder around image			\n\
	-e		equalize image [0-255]				\n\
	-s  value	saturate image decay (10 - 400)			\n\
	-m  value	multiply by scaling constant			\n\
	-k  value	add constant					\n\
	-t  val		threshold image at val				\n\
									\n");
exit(2); } /* usage */

/********************************************************************
This program was originally Copied from Steve Lehar's vim2ps.c and was
then modified according to Alan Gove, Dan Cruthird, and Jim Williamson's 
img2ps.c.
*********************************************************************/

main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int x,y,z,xsize,ysize,zsize;
  float inchx,inchy;
  int intval(),copies=1,boarder=0;
  char *stringval(),outfile[80];
  float floatval();
  unsigned char *buff;

  /**** read image ****/
  if(is_arg("-i",argc,argv)) img = read_img(stringval("-i",argc,argv));
  else { 
    fprintf(stderr,"img2eps: ERROR must provide -i inputfilename\n");
    usage(); /* exit here */
    } /* else */
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  buff = (unsigned char*)malloc(xsize*ysize*sizeof(unsigned char));

  /**** process image as required ****/
  if(img->type != BYTE){
    if(is_arg("-t",argc,argv)) thresh_img(  img,floatval("-t",argc,argv));
    if(is_arg("-m",argc,argv)) scale_img(   img,floatval("-m",argc,argv));
    if(is_arg("-k",argc,argv)) addk_img(    img,floatval("-k",argc,argv));
    if(is_arg("-a",argc,argv)) fabs_img(    img);
    if(is_arg("-s",argc,argv)) saturate_img(img,floatval("-s",argc,argv));
    if(is_arg("-e",argc,argv)) equalize_img(img);
    if(is_arg("-Z",argc,argv)) zoom_img(img,floatval("-Z",argc,argv));
  }

  /**** convert to byte ****/
  if(img->type != BYTE) convert_img(img,BYTE,1/*scale*/);

  /**** set command line options ****/
  if(is_arg("-c",argc,argv)) copies = intval("-c",argc,argv);
  if(is_arg("-b",argc,argv)) boarder = 1;
  if(is_arg("-inchx",argc,argv)) inchx = floatval("-inchx",argc,argv);
  else inchx = 6.5;
  if(is_arg("-inchy",argc,argv)) inchy = floatval("-inchy",argc,argv);
  else inchy = 9.0;
  if(is_arg("-o",argc,argv)) strcpy(outfile,stringval("-o",argc,argv));
  else { 
    fprintf(stderr,"img2eps: ERROR must provide -o outputfilename\n");
    usage(); /* exit here */
    } /* else */

  /**** print image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){    
	AREF(buff,y,x,xsize) = 
	  AREF3(img->byte,z,ysize-y-1,x,ysize,xsize) - MAPOFFSET;
      }
    }
    postscript(buff,xsize,ysize,inchx,inchy,boarder,copies,
		outfile,img->filename);
  }
}

/*****************************************************************/
/**	postscript						**/
/*****************************************************************/
postscript(buff,xsize,ysize,inchx,inchy,frame,copies,outfile,ifile)
unsigned char *buff;
int xsize,ysize,frame,copies;
float inchx,inchy;
char outfile[],*ifile;
{
  FILE *fp;
  int i, j, c, n, d;
  unsigned char	u;
  int count;
  float width, height;
  float gXCenter, gYCenter, gXOffset, gYOffset;


  /**** calculate width and height ****/
  if ((xsize * inchy) > (ysize * inchx)) {
      width  = inchx;
      height = ysize * width / xsize;
  } 
  else { 
      height = inchy;
      width  = xsize * height / ysize;
  }

  /* these are in inches.  (0,0) is at bottom left of page */
  gXCenter = 4.25;
  gYCenter = 5.5;
  /* width  =  8.0; height = 10.5; this would be the the whole page */

  /* lower left corner of graphics */
  gXOffset = gXCenter - width / 2.0;
  gYOffset = gYCenter - height / 2.0;

  /**** create postscript file ****/
  fp = fopen(outfile,"w");
  fprintf(fp, "%%!PS-Adobe-2.0 EPSF-2.0\n");
  fprintf(fp,"%%%%BoundingBox: %4d %4d %4d %4d\n",
          (int) floor(gXOffset*72.0),
          (int) floor(gYOffset*72.0),
          (int) ceil((gXOffset+width)*72.0),
          (int) ceil((gYOffset+height)*72.0));
  fprintf(fp, "%%%%Title: %s\n", ifile);
  fprintf(fp, "%%%%Creator: img2eps\n");
  fprintf(fp, "%%%%Pages: 0 1\n");
  fprintf(fp, "%%%%EndComments\n");
  fprintf(fp, "%%begin(plot)\n");
  fprintf(fp, "1.000 1.000 scale\n");
  fprintf(fp, " gsave\n /inch { 72 mul } def\n"); 
  fprintf(fp, "%f inch %f inch scale\n", width, height);
  fprintf(fp, "/inchx { %f div } def /inchy { %f div } def\n", width, height);

  /**** define storage for 1 row. ****/
  /* fprintf(fp, "/picstr %d string def\n", 256); */
  fprintf(fp, "/picstr %d string def\n", ysize); 
  /* fprintf(fp, "/intstr %d string def\n", 10); what was this for? */

  /**** Center the picture ****/
  fprintf(fp, "%f inchx %f inchy translate\n", (8.5 - width) / 2.0, 
					      (11.0 - height) / 2.0);
  if (frame) {
      fprintf(fp, "0.01  setlinewidth\n");
      fprintf(fp, "0 0 moveto 0 1 lineto 1 1 lineto 1 0 lineto closepath stroke\n");
  }

  /**** Set up for the image operator ****/
  fprintf(fp, "%d %d 8 ", xsize,ysize);
  fprintf(fp, "[ %d 0 0 %d 0 0] ", xsize,ysize); 
  fprintf(fp, "{ currentfile picstr readhexstring pop } image\n");
  count = 0;
  for (j = 0; j < ysize; j++){
    for (i = 0; i < xsize; i++) {
      u = *(buff + (j*xsize) + i);
      fprintf(fp, "%02.2x", u);
      if (count++ % 38 == 0) 
	fprintf(fp, "\n");
    }
  }

  fprintf(fp, "\ngrestore\n");

  fprintf(fp, "%%end(plot)\n");
  fclose(fp);

} /* img2eps */
