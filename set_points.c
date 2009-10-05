/*********************************************************/
/**	set_points - sets individual pixels to the	**/
/**	  given values.					**/
/**							**/
/**	-i file		input image file 		**/
/**	-o file		output image file 		**/
/**	-xN value	x location of point N		**/
/**	-yN value	y location of point N		**/
/**	-zN value	z location of point N		**/
/**	-vN value	value of point N		**/
/**							**/
/**	(there can be up to MAXN points set)		**/
/**							**/
/*********************************************************/
#include "maineye.h"
#include <stdlib.h>
#include <string.h>

#define MAXN 20
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval(),xsize,ysize,zsize,x[MAXN],y[MAXN],z[MAXN];
  int not_done,i,num_i;
  char *stringval();
  float floatval();
  char oname[80];
  float v[MAXN];
  char xarg[5];
  char yarg[5];
  char zarg[5];
  char varg[5];

  if(is_arg("-o",argc,argv)) strcpy(oname,stringval("-o",argc,argv));
  else {
    printf("ERROR: set_points: missing -o argument\n"); exit(-1);
    }

  /**** create image ****/
  if(is_arg("-i",argc,argv)) {
    img = read_img(stringval("-i",argc,argv));
    strcpy(img->filename,oname); /* change the name */
    } /* if already had img */
  else {
    printf("ERROR: set_points: missing -i argument\n"); exit(-1);
    } /* else had to make image */

  num_i=1;
  sprintf(xarg,"-x%d",num_i);
  while(is_arg(xarg,argc,argv)) {
    x[num_i] = intval(xarg,argc,argv);

    sprintf(yarg,"-y%d",num_i);
    if(is_arg(yarg,argc,argv)) y[num_i] = intval(yarg,argc,argv);
    else {printf("ERROR: set_points: missing %s argument\n",yarg); exit(-1);}

    sprintf(zarg,"-z%d",num_i);
    if(is_arg(zarg,argc,argv)) z[num_i] = intval(zarg,argc,argv);
    else {printf("ERROR: set_points: missing %s argument\n",zarg); exit(-1);}

    sprintf(varg,"-v%d",num_i);
    if(is_arg(varg,argc,argv)) v[num_i] = floatval(varg,argc,argv);
    else {printf("ERROR: set_points: missing %s argument\n",varg); exit(-1);}

    /* next */
    num_i++;
    if(num_i>=MAXN) {
      printf("ERROR: set_points: to many points (>%d)\n",MAXN);
      exit(-1);
      }
    sprintf(xarg,"-x%d",num_i);
    } /* while */

  /**** set test locations ****/
  if ( (img->type == IMAGE) || (img->type == FILTER) ) {
    for(i=1; i<num_i; i++)
      AREF3(img->data,z[i],y[i],x[i],img->ysize,img->xsize) = v[i];
  } // if using ->data  pointer
  else if (img->type == BRAIN) { // then use ->byte ptr
    unsigned short * usPtr = (unsigned short *)img->byte;
    for(i=1; i<num_i; i++)
      AREF3(usPtr,z[i],y[i],x[i],img->ysize,img->xsize) = v[i];
  } // else using ->byte pointer, 16 bit
  else { // img->type == BYTE, use ->byte ptr, 8 bits
    for(i=1; i<num_i; i++)
      AREF3(img->byte,z[i],y[i],x[i],img->ysize,img->xsize) = v[i];
  } // else BYTE

  /**** process as required ****/
  process_img(img,argc,argv);

  /**** display ****/
  //if(is_arg("-d",argc,argv)) xdisplay_img(img,stringval("-d",argc,argv));

  /**** write output ****/
  write_img(img);
}
