/*********************************************************/
/**	histogram					**/
/** prints a histogram of image values			**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();

  /**** check the image ****/
  img = read_img(stringval("-i",argc,argv));

  /**** process image ****/
  process_img(img,argc,argv);

  //if(is_arg("-d",argc,argv)) display_img( img);
  if(is_arg("-o",argc,argv)){ write_img(img); }
  my_histo_img(img,"Histogram");
}

/*********************************************************/
/**	histo_img					**/
/** prints a histogram and checks the image header file	**/
/*********************************************************/
#define HISTSIZE 10
my_histo_img(img,str)
image_type *img;
char str[];
{
register float temp;
float tmax, tmin;
int x, y, z, i, hist[HISTSIZE],index;
short itemp;
float	sum,num,avg,sdev;
unsigned short * ushortPtr;

  /**** print the header information ****/
  printf("===== %s =====\n",str);
  printf("filename: %s\n",img->filename);
  printf("comment:  %s\n",img->comment);
  printf("type:     ");
  if(img->type == IMAGE)  printf("IMAGE\n");
  if(img->type == FILTER) printf("FILTER\n");
  if(img->type == BYTE)   printf("BYTE\n");
  if(img->type == BRAIN)  printf("BRAIN\n");
  printf("xsize:    %d\n",img->xsize);
  printf("ysize:    %d\n",img->ysize);
  printf("zsize:    %d\n",img->zsize);
  printf("maxval:   %f\n",img->maxval);
  printf("minval:   %f\n",img->minval);

  printf("Checking Max & Min:\n"); tmax = 0.0;
  tmin = 10000000.0;
  sum = num = 0.0;
  for(z=0;z<img->zsize;z++) {
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE) {
          itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else if (img->type == BRAIN) { // unsigned short (16 bit)
	  ushortPtr = (unsigned short *)img->byte;
          itemp = AREF3(ushortPtr,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	if (temp<tmin) tmin = temp;
	if (temp>tmax) tmax = temp;
	sum += temp;
	num += 1.0;
        }
      }
    }
  printf("maxval:   %f\n",tmax);
  printf("minval:   %f\n",tmin);

  avg = sum/num;
  printf("average:  %f\n",avg);

  sum = num = 0.0;
  for(z=0;z<img->zsize;z++) {
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE) {
          itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else if (img->type == BRAIN) { // unsigned short (16 bit)
	  ushortPtr = (unsigned short *)img->byte;
          itemp = AREF3(ushortPtr,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	sum += (temp-avg)*(temp-avg);
	num += 1.0;
        } /* for x */
      } /* for y */
    } /* for z */
  sdev = sqrt(sum/(num-1.0));
  printf("sdev:     %f\n",sdev);

  printf("Histogram (for each image):\n");
  for(z=0;z<img->zsize;z++) {
    printf("\nImage plane = %d\n",z);
    for(i=0; i<HISTSIZE; i++) {
      hist[i] = 0;
      }
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE) {
          itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else if (img->type == BRAIN) { // unsigned short (16 bit)
	  ushortPtr = (unsigned short *)img->byte;
          itemp = AREF3(ushortPtr,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else {
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	  }
	index = (int)((HISTSIZE)*(temp-tmin)/(tmax-tmin));
	if (index==HISTSIZE) index--;
	hist[index]++;
        }
      }
    for(i=0; i<HISTSIZE; i++) {
      printf("%10.3f -> %10.3f: %5d\n", (i*1.0)/(HISTSIZE)*(tmax-tmin)+tmin,
           ((i*1.0)+1)/(HISTSIZE)*(tmax-tmin)+tmin, hist[i]);
      }
    }
}

