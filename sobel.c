/********************************************************************

	sobel - given an image, convolve it with the two Sobel
		edge enhancement masks, then calculate an output
		image with the magnitude and direction of the
		Sobel output in two separate image planes.

*********************************************************************

required file args:

	-i  file	input file
	-o  file	output file (first zplane=magnitude, 
					second=direction)

optional file args:

	-savetemp file	save temp image (first zplane=horizontal
			edge mask response, second=vertical)

required parameter args:

	-maxmag val	scale magnitude to [0..maxmag]

********************************************************************/

#include "maineye.h"
#include <math.h>
float	floatval();

/*--------------------------------------------------------------
 * 
 * sobel_filt - creates horizontal and vertical parts of the 
 * 		sobel mask (the filter is flipped in both x
 *		and y to make correlation a convolution).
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
  AREF3(filt->data,0,2,2,3,3) = -1;
  AREF3(filt->data,0,2,1,3,3) = -2;
  AREF3(filt->data,0,2,0,3,3) = -1;

  AREF3(filt->data,0,1,2,3,3) =  0;
  AREF3(filt->data,0,1,1,3,3) =  0;
  AREF3(filt->data,0,1,0,3,3) =  0;

  AREF3(filt->data,0,0,2,3,3) =  1;
  AREF3(filt->data,0,0,1,3,3) =  2;
  AREF3(filt->data,0,0,0,3,3) =  1;

  /* make vertical line enhancement mask: G_v */
  AREF3(filt->data,1,2,2,3,3) = -1;
  AREF3(filt->data,1,2,1,3,3) =  0;
  AREF3(filt->data,1,2,0,3,3) =  1;

  AREF3(filt->data,1,1,2,3,3) = -2;
  AREF3(filt->data,1,1,1,3,3) =  0;
  AREF3(filt->data,1,1,0,3,3) =  2;

  AREF3(filt->data,1,0,2,3,3) = -1;
  AREF3(filt->data,1,0,1,3,3) =  0;
  AREF3(filt->data,1,0,0,3,3) =  1;

} /* sobel_filt */

/*--------------------------------------------------------
 * 
 * 	correlate  -  img1 with filt to produce img2
 *			using pointers instead of AREFs
 *
 *--------------------------------------------------------*/
/* Every plane of img1 is correlate with every plane
   of filt to produce img2 that has as many z-planes
   as z of img1 times z of filt.  */
correlate_img(img1,filt,img2)
image_type *img1,*filt,*img2;
{
  register int x,y,xx,yy,z,z2;
  int xsize,ysize,zsize,fxsize,fysize,fzsize;
  int hafx,hafy;
  float *img1_ptr, *img2_ptr, *filt_ptr;
  float *img1_xstart, *img1_ystart, *img1_zstart;
  float *filt_zstart;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR correlate_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR correlate_img: img2=NULL\n"); exit(1);}
  if(filt==NULL){printf("ERROR correlate_img: filt=NULL\n"); exit(1);}
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  fxsize = filt->xsize;
  fysize = filt->ysize;
  fzsize = filt->zsize;
  hafx = fxsize/2;
  hafy = fysize/2;

  /**** check parameters ****/
  if(img2->xsize != xsize ||
     img2->ysize != ysize ||
     img2->zsize != fzsize*zsize ){
        printf("ERROR correlate: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  /**** correlate ****/

  img2_ptr = img2->data + hafy * xsize + hafx;
  img1_zstart = img1->data; /* start over */

  for(z=0; z<zsize; z++) {

    /* start with the filter's first z-plane */
    filt_zstart = filt->data;

    for(z2=0; z2<fzsize; z2++) {
    
      /* initialize pointers for this filtr z-plane */
      img1_ystart = img1_zstart;

      for(y=hafy; y<ysize-hafy; y++) {
  
        /* initialize pointers for this line pass */
        img1_xstart = img1_ystart;
  
        for(x=hafx; x<xsize-hafx; x++) {
  
          /* initialize pointers to do this line */
          img1_ptr = img1_xstart; /* start over on this line */
          filt_ptr = filt_zstart; /* start over in this filtr z-plane */
    
          /* initially clear the output image value */
          *img2_ptr = 0.0;

          for (yy=0; yy<fysize; yy++) {

            for (xx=0; xx<fxsize; xx++) {

/* check if we're pointing to the correct place
	      if (img2_ptr !=
	          (img2->data)+(z*fzsize+z2)*(xsize)*(ysize)+(xsize)*(y)+(x))
		printf("%d %d %d %d %d %d img2 not equal\n",z,z2,y,x,yy,xx);
	      if (img1_ptr !=
		  (img1->data)+(z)*(xsize)*(ysize)+(xsize)*(y+yy-hafy)
		  +(x+xx-hafx)) {
		printf("%d %d %d %d %d %d img2 not equal\n",z,z2,y,x,yy,xx);
		printf("img1_ptr=%ld should be=%ld\n",img1_ptr,
		  (img1->data)+(z)*(xsize)*(ysize)+(xsize)*(y+yy-hafy)
		  +(x+xx-hafx)); 
		exit(1);
		}
              if (filt_ptr !=
	          (filt->data)+(z2)*(fxsize)*(fysize)+(fxsize)*(yy)+(xx))
		printf("%d %d %d %d %d %d img2 not equal\n",z,z2,y,x,yy,xx);
*/
  
              /* This is it!  The inner sanctum of the loop */
              if(*filt_ptr > 0.001 || *filt_ptr < (-0.001) ) 
		*img2_ptr += *img1_ptr * *filt_ptr;
  
	      /* increment to next filtr pixel */
              img1_ptr++;
              filt_ptr++;
	      /* img2_ptr stays same */
              } /* done with one line of filt*/
  
            /* increment to next filtr line */
            img1_ptr += xsize-fxsize;
            /* filt_ptr is already pointing to the next line */
            /* img2_ptr stays same */
            } /* done with one pixel of img2 (one full pass of filtr) */

          /* increment to next image pixel */
          img1_xstart++;
          /* filt_ptr will be started over */
          img2_ptr++;
          } /* done with one line of img2 */
  
        /* increment to next image line */
        img1_ystart += xsize;
        /* filt_ptr will be started over */
        img2_ptr += fxsize-1; /* -1 because img2_ptr was already ++d */
        } /* done w/ one complete z-plane of img2 */
    
      /* increment to next filtr z-plane */
      /* img1_ptr will be started over in the same img1z-plane */
      filt_zstart = filt_ptr; /* filt_ptr already points to the next one */
      img2_ptr += (fysize-1) * xsize;
    
      } /* done w/ all z-planes of filtr */
  
    /* increment to next z-plane of img1*/
    /* img1_ystart almost points to the next z-plane */
    img1_zstart = img1_ystart + (fysize-1) * xsize; 
    /* filt_ptr will be started over */
    /* img2_ptr is already pointing to its next z-plane */

    } /* done w/ all z-planes of img1*/
} /* correlate_img */

/*--------------------------------------------------------
 * 
 *  calc_sobel - converts Sobel horizontal and vertical
 *		response image to magnitude and
 *		direction image.
 *
 *--------------------------------------------------------*/
calc_sobel(img1,img2) 
image_type *img1,*img2;
{
int		x,y,xsize,ysize;
double		G_h,G_v;
float		temp1,temp2;

  xsize = img1->xsize;
  ysize = img1->ysize;

  /* doit toit */
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      G_h = (double)AREF3(img1->data,0,y,x,ysize,xsize);
      G_v = (double)AREF3(img1->data,1,y,x,ysize,xsize);
      temp1 = (float)sqrt(G_h*G_h + G_v*G_v);
      temp2 = (float)atan(G_v/G_h);
      AREF3(img2->data,0,y,x,ysize,xsize) = (float)sqrt(G_h*G_h + G_v*G_v);
      if(G_h==0) AREF3(img2->data,1,y,x,ysize,xsize) = PI/2;
      else AREF3(img2->data,1,y,x,ysize,xsize) = (float)atan(G_v/G_h);
      if(G_v/G_h<0) 
	temp1=temp1;
      } /* x */
    } /* y */

} /* calc_sobel */

/*--------------------------------------------------------
 * 
 *  norm_the_mag - normalizes the magnitude image to 0..1
 *
 *--------------------------------------------------------*/
norm_the_mag(imgptr,imgsize,maxmag) 
float 	*imgptr;
int	imgsize;
float	maxmag;
{
float	*tmpFloatPtr,*endFloatPtr,maxval,minval,range;

  /* find range: maxval and minval */
  tmpFloatPtr = imgptr;
  endFloatPtr = tmpFloatPtr + imgsize;
  maxval = minval = *tmpFloatPtr++;
  while (tmpFloatPtr < endFloatPtr) {
    if(*tmpFloatPtr>maxval) maxval = *tmpFloatPtr;
    if(*tmpFloatPtr<minval) minval = *tmpFloatPtr;
    tmpFloatPtr++;
    } /* while */;

  range = maxval - minval;

  /* normalize */
  tmpFloatPtr = imgptr;
  endFloatPtr = tmpFloatPtr + imgsize;
  while (tmpFloatPtr < endFloatPtr) {
    *tmpFloatPtr = (*tmpFloatPtr-minval)/range * maxmag;
    tmpFloatPtr++;
    } /* while */

} /* norm_the_mag */

/*****************************
 * 
 *  Main program
 *
 *****************************/
main(argc,argv)
int argc;
char **argv;
{
image_type *in_img,*out_img,*temp_img,*filt;
int	imgsize;
float	maxmag;

  /* read input image */
  in_img = read_img(stringval("-i",argc,argv));
  if(in_img->type == BYTE) convert_img(in_img,IMAGE,1/*scale*/);

  /* create output and filter images */
  temp_img = make_img(stringval("-savetempt",argc,argv),
			stringval("-c",argc,argv),IMAGE,
			in_img->xsize,in_img->ysize,in_img->zsize*2);
  out_img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  IMAGE,in_img->xsize,in_img->ysize,in_img->zsize*2);
  filt = make_img("sobel.vim",stringval("-c",argc,argv),FILTER,3,3,2);

  if(is_arg("-maxmag",argc,argv)) maxmag = floatval("-maxmag",argc,argv);
  else maxmag = 1.0;

  /* set values for filter image */
  sobel_filt(filt);

  /* get response to horizontal and vertical images */
  correlate_img(in_img,filt,temp_img);

  /* get magnitude and direction from h and v responses */
  calc_sobel(temp_img,out_img);

  /* normalize the magnitude image */
  imgsize = in_img->xsize*in_img->ysize*in_img->zsize;
  norm_the_mag(out_img->data,imgsize,maxmag);

  /* process image */
  process_img(out_img,argc,argv);

  /* write image */
  if(is_arg("-savetemp",argc,argv)) write_img(temp_img);
  if(is_arg("-o",argc,argv)) write_img(out_img);

} /* sobel */
