/*********************************************************/
/**	maxz						**/
/** maxalizes the z-planes				**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-d		display also			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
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
  int arg,intval();
  char *stringval();
  float floatval();
  float val;

  /**** get command line args ****/
  if(is_arg("-v",argc,argv)){
    val = floatval("-v",argc,argv);
  }else{
    val = 0.5;
  }
  img = read_img(stringval("-i",argc,argv));
  if(img->type == BYTE) convert_img(img,IMAGE,1/*scale*/);

  max_zplanes(img,val);

  /**** process image ****/
  process_img(o_img,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img);
  if(is_arg("-o",argc,argv)){
    strcpy(img->filename,stringval("-o",argc,argv));
    write_img(img);
  }
}

/*********************************************************/
/**	max_zplanes					**/
/** maxalizes values across the z-planes by normalizing	**/
/** all except the maximal pixel in the zplane		**/
/*********************************************************/
max_zplanes(img,val)
image_type *img;
float val;
{
  int x,y,z,zz;
  int xsize,ysize,zsize,hafz;
  float *maxval;
  int *maxindex;

  /**** initialize ****/
  if(img==NULL){printf("ERROR max_zplanes: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  maxval = (float*)calloc(xsize*ysize,sizeof(float));
  maxindex = (int*)calloc(xsize*ysize,sizeof(int));

  /**** initialize maxval ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){      
      AREF(maxval, y, x,xsize) =
	AREF3(img->data, 0, y, x, ysize, xsize);
    }
  }

  /**** find max value & index ****/
  for(z=1;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){      
	if(AREF3(img->data, z, y, x, ysize, xsize) >
	   AREF(maxval, y, x, xsize)){
	  AREF(maxval, y, x, xsize) = 
	    AREF3(img->data, z, y, x, ysize, xsize);
	  AREF(maxindex, y, x, xsize) = z;
	}
      }
    }
  }

  /**** maxalize zplanes ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){      
	if(AREF(maxindex, y, x, xsize) != z){
	  AREF3(img->data, z, y, x, ysize, xsize) *= val;
	}
      }
    }
  }

  free(maxval);
  free(maxindex);
}

