#include "maineye.h"
#include <stdlib.h>

void usage() { fprintf(stderr,"\
									\n\
Usage: copy {args in any order}						\n\
									\n\
	- copies an image while performing any standard options		\n\
	that are available in proces_img.				\n\
									\n\
Required arguments:							\n\
									\n\
-i imagename 	input image						\n\
-o imagename	output image						\n\
									\n");
 exit(2); } /* usage */

main(argc,argv)
int argc;
char **argv;
{
  image_type *img;

  if (argc<2) {
    usage();
    exit(-1);
    }
  else {
    img = read_img(stringval("-i",argc,argv));
  
    /**** process as required ****/
    process_img(img,argc,argv);

    /**** write output ****/
    if(is_arg("-o",argc,argv)) write_img(   img);
    } /* else */
}
