/**********************************************************************

  vim2bim - convert .vim format to .bim format

This routine does the conversion WITHOUT changing the range of values
for the image (like the standard convert_img routine in image.c does).

........................................................................

Required Arguments:

-i file		: input image (.vim)
-o file		: output image (.bim)

Optional Arguments: (none)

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
  image_type *img;

  /**** read the file names ****/
  if(is_arg("-i",argc,argv)) {
    img = read_img(stringval("-i",argc,argv));
    } /* if -i */

  convert_img(img,BYTE,0/*don't scale*/);

  if(is_arg("-o",argc,argv)) {
    strcpy(img->filename,stringval("-o",argc,argv));
    write_img(img);
    }

} /* main */
