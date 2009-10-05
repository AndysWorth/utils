/*****************************************************************/
/**	extract - finds all parts of a binary image with 	**/
/**		the given value and writes them to the output	**/
/**		image						**/
/*****************************************************************/
/**							**/
/** required args:					**/
/**							**/
/**	-i file		input image file (bim)		**/
/**	-o file		output image file 		**/
/**	-label val	pixel value to find 		**/
/**		(if val = "all" then extract each dif-	**/
/**		 ferent label in a separate image	**/
/**	-value val	assigned to pixels found	**/
/**	-background val	assigned to pixels not found	**/
/**	-nolessthan val	don't create an image for any	**/
/**			label w/less than this # of	**/
/**			pixels in it			**/
/**							**/
/*********************************************************/
#include <string.h>
#include <stdio.h>
#include "maineye.h"
/*****************************
 * 
 *  Global variables
 *
 *****************************/

/*****************************
 * 
 *  Main program
 *
 *****************************/
main(argc,argv)
int argc;
char **argv;
{
  int intval();
  char *stringval();
  float floatval();

image_type 	*in_img,*out_img;
int		label,background,value,nolessthan;
char		label_str[20];

  /**** read input images ****/
  if(is_arg("-i",argc,argv)) {
    in_img = read_img(stringval("-i",argc,argv));
    if (in_img->type != BYTE) {
      printf("ERROR: input file (-i) must be a byte image (.bim)\n");
      exit(1);
      } /* if not byte */
    } /* if */
  else {
    printf("ERROR: input file (-i) required\n");
    exit(1);
    } /* else */

  if(is_arg("-o",argc,argv)) {
    out_img = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  BYTE,in_img->xsize,in_img->ysize,in_img->zsize);
    } /* if */
  else {
    printf("ERROR: output file (-o) required\n");
    exit(1);
    } /* else */

  if(is_arg("-value",argc,argv)) {
    value = intval("-value",argc,argv);
    } /* if */
  else {
    printf("ERROR: value value (-value) required\n");
    exit(1);
    } /* else */

  if(is_arg("-background",argc,argv)) {
    background = intval("-background",argc,argv);
    } /* if */
  else {
    printf("ERROR: background value (-background) required\n");
    exit(1);
    } /* else */

  if(is_arg("-nolessthan",argc,argv)) {
    nolessthan = intval("-nolessthan",argc,argv);
    } /* if */
  else {
    nolessthan = 0;
    } /* else */

  if(is_arg("-label",argc,argv)) {
    strcpy(label_str,stringval("-label",argc,argv));

    if(strcmp(label_str,"all")==0)
      extract_all(in_img,out_img,background,value,nolessthan);

    else {
      label = intval("-label",argc,argv);

      extract(in_img,out_img,label,background,value);

      if(value>background)
        out_img->maxval = (float)value;
      else 
        out_img->maxval = (float)background;
      out_img->minval = 0.0;

      process_img(out_img,argc,argv);
    
      write_img(out_img);
      } /* else */
    } /* if */

  else {
    printf("ERROR: label value (-label) required\n");
    exit(1);
    } /* else */
}

/*********************************************************/
/**	extract - write pixels to output img if = value	**/
/*********************************************************/

extract(in_img,out_img,label,background,value)
image_type 	*in_img,*out_img;
int		label,background,value;
{
int x,y,z;
int xsize,ysize,zsize;

  /**** initialize ****/
  if(in_img==NULL){printf("ERROR overlap: in_img=NULL\n"); exit(1);}
  if(out_img==NULL){printf("ERROR overlap: out_img=NULL\n"); exit(1);}
  xsize = in_img->xsize;
  ysize = in_img->ysize;
  zsize = in_img->zsize;

  /* doit toit */
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        if(AREF3(in_img->byte,z,y,x,ysize,xsize) == label)
          AREF3(out_img->byte,z,y,x,ysize,xsize) = value;
        else AREF3(out_img->byte,z,y,x,ysize,xsize) = background;
      } /* for x */
    } /* for y */
  } /* for z */

} /* extract */

/******************************************************************/
/**	extract_all - for each pixel value, write an output file **/
/**			with all pixel in the input image that   **/
/**			have that value				 **/
/******************************************************************/

#define MAXDIFPIXS 200
#define SPECIALVAL 123

extract_all(in_img,out_img,background,value,nolessthan)
image_type 	*in_img,*out_img;
int		background,value,nolessthan;
{
int	x,y,z,xsize,ysize,zsize;
int	pix_val[MAXDIFPIXS],num_pixs[MAXDIFPIXS];
int	num_dif_pix,i,j,label,max_num,max_index;
char	img_name[30],*img_suf;

  /* initialize table of different pixel values */
  num_dif_pix = 0;
  for(i=0;i<MAXDIFPIXS;i++) {
    pix_val[i] = SPECIALVAL;  /* this number means "unused" */
    num_pixs[i] = 0;
    } /* for i */

  /* get name */
  strcpy(img_name,out_img->filename);
  img_suf = strrchr(img_name,'.');
  *img_suf=0;
  img_suf++;

  /* get sizes */
  xsize = in_img->xsize;
  ysize = in_img->ysize;
  zsize = in_img->zsize;

  /* find all pixel values */
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){

        label = AREF3(in_img->byte,z,y,x,ysize,xsize);
	/* find where this pixel is in pix_val */ 
	i=0;
	while(pix_val[i] != label) {
	  if(num_pixs[i]==0) { /* then this is a new pixel label */
	    num_dif_pix++;
	    pix_val[i]=label;
	    } /* if new */
	  else {
	    i++;
	    if(i>MAXDIFPIXS) {
	      printf("ERROR: extract_all: too many pixel labels:%d\n",i);
	      i--;
	      printf("pixels labeled %d will be ingored\n",pix_val[i]);
	      pix_val[i]=label;
	      num_pixs[i]=0;
	      } /* if error */
	    } /* else next i */
	  } /* while */

	/* if the current label happens to be the same as the
	   "unused" number used to mark the pix_val array, then
	   make sure this is counted as a different pixel value */
	if(label==SPECIALVAL) { /* make sure this is counted */
	  if(num_pixs[i]==0) num_dif_pix++;
	  }

	/* now pix_val[i]=this pixel value */
	num_pixs[i]++; /* count how many there are */

      } /* for x */
    } /* for y */
  } /* for z */

  printf("Number of regions in image: %d\n",num_dif_pix);
  printf(" val\t  num\n");
  printf("____\t______\n");
  for(j=0;j<num_dif_pix;j++) {
    printf("%4d\t%6d\n",pix_val[j],num_pixs[j]);
    } /* for j */

  /* extract all pixels starting with the most used value */
  for(i=0;i<num_dif_pix;i++) {

    /* find largest number of pixels */
    max_index=0;
    max_num=0;
    for(j=0;j<num_dif_pix;j++) {
      if(num_pixs[j]>max_num) {
	max_num = num_pixs[j];
	max_index = j;
	} /* if max */
      } /* for j */

    if(num_pixs[max_index]>nolessthan) {
      printf("Extracting %d pixels=%d\n",
		num_pixs[max_index],pix_val[max_index]);
      extract(in_img,out_img,pix_val[max_index],background,value);
      num_pixs[max_index] = 0;
  
      /* write the iamge */
      sprintf(out_img->filename,"%s.%03d.%s",img_name,i,img_suf);
      if(value>background) out_img->maxval = (float)value;
      else out_img->maxval = (float)background;
      out_img->minval = 0.0;
      write_img(out_img);
      } /* if not < nolessthan */
    else i = num_dif_pix;
    } /* for i */

} /* extract_all */
