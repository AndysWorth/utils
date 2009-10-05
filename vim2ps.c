/*********************************************************/
/**	vim2ps						**/
/**  convert image to postscript file			**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output postscript file		**/
/**	-inchx		output x dimension (float)inch	**/
/**	-inchy		output y dimension (float)inch	**/
/**	-c val		number of copies		**/
/**	-b 		put boarder around image	**/ 
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
/**	-t  val		threshold image at val		**/
/*********************************************************/
#include "maineye.h"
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
  img = read_img(stringval("-i",argc,argv));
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
  inchx = floatval("-inchx",argc,argv);
  inchy = floatval("-inchy",argc,argv);
  strcpy(outfile,stringval("-o",argc,argv));

  /**** print image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){    
	AREF(buff,y,x,xsize) = 
	  AREF3(img->byte,z,ysize-y-1,x,ysize,xsize) - MAPOFFSET;
      }
    }
    postscript(buff,xsize,ysize,inchx,inchy,boarder,copies,outfile);
  }
}

/*****************************************************************/
/**	postscript						**/
/*****************************************************************/
postscript(buff,xsize,ysize,inchx,inchy,frame,copies,outfile)
unsigned char *buff;
int xsize,ysize,frame,copies;
float inchx,inchy;
char outfile[];
{
  FILE *fp;
  int i, j, c, n, d;
  unsigned char	u;
  int count;
  double width, height;

  if(inchx == 0.0) inchx = 6.5;
  if(inchy == 0.0) inchy = 9.0;

  /**** calculate width and height ****/
  if ((xsize * inchy) > (ysize * inchx)) {
      width  = inchx;
      height = ysize * width / xsize;
  } 
  else { 
      height = inchy;
      width  = xsize * height / ysize;
  }

  /**** create postscript file ****/
  fp = fopen(outfile,"w");
  fprintf(fp, "%%!\n gsave\n /inch { 72 mul } def\n"); 
  fprintf(fp, "%f inch %f inch scale\n", width, height);
  fprintf(fp, "/inchx { %f div } def /inchy { %f div } def\n", width, height);

  /**** define storage for 1 row. ****/
  fprintf(fp, "/picstr %d string def\n", 256); 
  fprintf(fp, "/intstr %d string def\n", 10); 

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

  fprintf(fp, "grestore\n");

  while (--copies)
      fprintf(fp, "copypage ");
  fprintf(fp, "showpage\n");
  fclose(fp);
}























































