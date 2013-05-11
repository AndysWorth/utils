
/*********************************************************/
/**	plothist  					**/
/** creates plottable file of histogram of image values	**/
/** (the file is written to standard output)		**/
/**							**/
/**	-i file		input image file		**/
/**							**/
/**  optional:						**/
/**							**/
/**	-max_lim float	ignore values greater than this	**/
/**	-num_bins int	number of bins of histogram 	**/
/**	-add_hist  	also print sum of points in bin/total points **/
/**     -doEachNotAllImges   histo each image plane separately **/
/**     -noScale        don't scale data, instead use raw **/
/**							**/
/*********************************************************/
#include "maineye.h"
#include <stdlib.h>

main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();
  int num_bins;
  float max_lim;
  int doEachNotAllImges;
  int noScale;

  /**** check the image ****/
  img = read_img(stringval("-i",argc,argv));

  process_img(img,argc,argv);

  /**** optional parameters ****/
  if(is_arg("-num_bins",argc,argv)) {
    num_bins  = intval("-num_bins",argc,argv);
    }
  else num_bins=256;
  if(is_arg("-max_lim",argc,argv)) {
    max_lim  = floatval("-max_lim",argc,argv);
    }
  else max_lim=0;
  if(is_arg("-doEachNotAllImges",argc,argv)) {
    doEachNotAllImges = 1;
    }
  else doEachNotAllImges = 0; // do All not each
  if(is_arg("-noScale",argc,argv)) 
   noScale = 1;
  else noScale = 0;

  plothist(img,"Histogram",num_bins,max_lim,doEachNotAllImges,noScale);
}

/*********************************************************/
/**	plothist					**/
/** prints a histogram and checks the image header file	**/
/*********************************************************/
plothist(img,str,num_bins,max_lim,doEachNotAllImges,noScale)
image_type *img;
char str[];
int num_bins;
float max_lim;
int doEachNotAllImges;
int noScale;
{
register	float temp;
float		tmax, tmin;
int		x, y, z, i, *hist,index, num_binned=0;
short		itemp;
unsigned short	uitemp;
int		numvals;
float		sumhist;

  /**** print the header information ****/
  fprintf(stderr,"===== %s =====\n",str);
  fprintf(stderr,"filename: %s\n",img->filename);
  fprintf(stderr,"comment:  %s\n",img->comment);
  fprintf(stderr,"type:     ");
  if(img->type == IMAGE)  fprintf(stderr,"IMAGE\n");
  if(img->type == FILTER) fprintf(stderr,"FILTER\n");
  if(img->type == BYTE)   fprintf(stderr,"BYTE\n");
  if(img->type == BRAIN)  fprintf(stderr,"BRAIN (unsigned 16 bit int)\n");
  if(img->type == SSHORT) fprintf(stderr,"SSHORT (signed  16 bit int)\n");
  fprintf(stderr,"xsize:    %d\n",img->xsize);
  fprintf(stderr,"ysize:    %d\n",img->ysize);
  fprintf(stderr,"zsize:    %d\n",img->zsize);
  fprintf(stderr,"maxval:   %f\n",img->maxval);
  fprintf(stderr,"minval:   %f\n",img->minval);

  fprintf(stderr,"Checking Max & Min:\n"); 
  if(max_lim != 0) fprintf(stderr,"  max_lim:%g\n",max_lim);
  tmax = 0.0;
  tmin = 10000000.0;
  for(z=0;z<img->zsize;z++) {
    for(y=0;y<img->ysize;y++) {
      for(x=0;x<img->xsize;x++) {
        if (img->type == BYTE) {
          itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * itemp;
	  } /* if */
        else if (img->type == BRAIN) {
          unsigned short * sPtr = (unsigned short *)img->byte;
          uitemp = AREF3(sPtr,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * uitemp;
	  } /* if */
        else if (img->type == SSHORT) {
          short * ssPtr = (short *)img->byte;
          uitemp = AREF3(ssPtr,z,y,x,img->ysize,img->xsize);
	  temp = 1.0 * uitemp;
	  } /* if */
        else
          temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	if (temp<tmin) tmin = temp;
	if (max_lim != 0) {
	  if ((temp<=max_lim) && (temp>tmax)) tmax = temp;
	  /* else just ignor it if > max_lim */
	  } /* if using max_lim */
	else if (temp>tmax) tmax = temp;
        }
      }
    }
  fprintf(stderr,"maxval:   %f\n",tmax);
  fprintf(stderr,"minval:   %f\n",tmin);

  numvals = img->ysize * img->xsize;

  hist = (int *)malloc(num_bins*sizeof(int));
  fprintf(stderr,"Creating histogram with %d bins\n",num_bins);

  if (doEachNotAllImges) {
    fprintf(stderr,"Histogram (for each image):\n");
    for(z=0;z<img->zsize;z++) {
      fprintf(stderr,"\nImage plane = %d\n",z);
      for(i=0; i<num_bins; i++) {
        hist[i] = 0;
        }
      for(y=0;y<img->ysize;y++) {
        for(x=0;x<img->xsize;x++) {
          if (img->type == BYTE) {
            itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	    temp = 1.0*itemp;
	    }
          else if (img->type == BRAIN) {
            unsigned short * sPtr = (unsigned short *)img->byte;
            itemp = AREF3(sPtr,z,y,x,img->ysize,img->xsize);
	    temp = 1.0 * itemp;
	    } /* if */
          else if (img->type == SSHORT) {
            short * ssPtr = (short *)img->byte;
            uitemp = AREF3(ssPtr,z,y,x,img->ysize,img->xsize);
	    temp = 1.0 * uitemp;
	    } /* if */
          else {
            temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	    }
	  index = (int)((num_bins)*(temp-tmin)/(tmax-tmin));
	  if (index==num_bins) index--;
	  if (index>num_bins) 
            fprintf(stderr,"ignoring value: %g bin: %d\n",temp,index);
	  else {
	    hist[index]++;
	    num_binned++;
	    } /* else */
          }
        }
      for(i=0; i<num_bins; i++) {
        printf("%g\t%5d\n",((i*1.0)+0.5)/(num_bins)*(tmax-tmin)+tmin,hist[i]);
        }
  
      fprintf(stderr,"Number of values binned: %d\n",num_binned);
  
      } // for z
    } // if doEachNotAllImges

  else { // do histogram over all images at once not each image
    // clear histo
    for(i=0; i<num_bins; i++) {
      hist[i] = 0;
      }
    for(z=0;z<img->zsize;z++) {
      for(y=0;y<img->ysize;y++) {
        for(x=0;x<img->xsize;x++) {
          if (img->type == BYTE) {
            itemp = AREF3(img->byte,z,y,x,img->ysize,img->xsize);
	    temp = 1.0*itemp;
	    }
          else if (img->type == BRAIN) {
            unsigned short * sPtr = (unsigned short *)img->byte;
            itemp = AREF3(sPtr,z,y,x,img->ysize,img->xsize);
	    temp = 1.0 * itemp;
	    } /* if */
          else if (img->type == SSHORT) {
            short * ssPtr = (short *)img->byte;
            uitemp = AREF3(ssPtr,z,y,x,img->ysize,img->xsize);
	    temp = 1.0 * uitemp;
	    } /* if */
          else {
            temp = AREF3(img->data,z,y,x,img->ysize,img->xsize);
	    }
	  if (noScale)
	    index = (int)temp;
	  else
	    index = (int)((num_bins)*(temp-tmin)/(tmax-tmin));
	  if (index==num_bins) index--;
	  if (index>num_bins) 
            fprintf(stderr,"ignoring value: %g bin: %d\n",temp,index);
	  else {
	    hist[index]++;
	    num_binned++;
	    } /* else */
          } // for x
        } // for y
      } // for z
    for(i=0; i<num_bins; i++) {
      if (noScale)
        printf("%d\t%5d\n",i,hist[i]);
      else
        printf("%g\t%5d\n",((i*1.0)+0.5)/(num_bins)*(tmax-tmin)+tmin,hist[i]);
      } // for i
    fprintf(stderr,"Number of values binned: %d\n",num_binned);
    } // else do histogram over all images at once not each image
} // plothist


/* --------- not used:
    printf("\n% values less than each value\n");
    sumhist = 0;
    for(i=0; i<num_bins; i++) {
      sumhist += hist[i];
      printf("%g\t%g\n",((i*1.0)+0.5)/(num_bins)*(tmax-tmin)+tmin,
		sumhist/numvals*100);
      }
------------ */
