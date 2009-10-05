/*********************************************************/
/**	panelz						**/
/** copies img1(x,y,z) to img2(x,y) with the z planes	**/
/** placed in one plane in adjacent panels.		**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-v		arrange the panels vertically	**/
/**			(the default is horazontal)	**/
/**	-V		value to use to pad with	**/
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
/**	-k  value	add constant			**/
/**	-t  val		threshold image at val		**/
/**	-b		convert output to byte image	**/
/**	-f		convert output to float image	**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"

int padgiven=0;
float padvalue;

main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int intval();
  char *stringval();
  float floatval();

  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type == VECTOR){
    printf("ERROR panelz: image type VECTOR not supported\n");
    exit(1);
  }
  img2 = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  img1->type,img1->xsize*img1->zsize,img1->ysize,1);
  if(is_arg("-f",argc,argv)) convert_img(img1,IMAGE,1/*scale*/);

  /**** process image ****/
  process_img(o_img,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img1);
  if(is_arg("-V",argc,argv)) {
    padvalue = floatval("-V",argc,argv);
    padgiven=-1;
    }

  /**** panelz the image ****/
  if(is_arg("-v",argc,argv)) panelzy_img(img1,img2);
  else panelz_img(img1,img2);

  /**** write output ****/
  if(is_arg("-o",argc,argv)) write_img(   img2);
}

/*************************************************************************/
/**	panelz_image							**/
/*************************************************************************/
panelz_img(img1,img2)
image_type *img1,*img2;
{
  int x,y,z,xsize,ysize,zsize;
  
  /**** initialize ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  
  /**** if not byte then read from data ****/
  if(img1->type == IMAGE || img1->type == FILTER){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  AREF(img2->data,y,x+xsize*z,img2->xsize) =
	    AREF3(img1->data,z,y,x,ysize,xsize);
	}
	/**** paint vertical bars ****/
	if(padgiven)
          AREF(img2->data,y,xsize*z,img2->xsize) = padvalue;
	else
          AREF(img2->data,y,xsize*z,img2->xsize) = img2->maxval;
      }
    }
    
  /**** else read from byte ****/
  }else if(img1->type == BYTE){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  AREF(img2->byte,y,x+xsize*z,img2->xsize) =
	    AREF3(img1->byte,z,y,x,ysize,xsize);
	}
	/**** paint vertical bars ****/
	if(padgiven)
          AREF(img2->byte,y,xsize*z,img2->xsize) = padvalue;
	else
          AREF(img2->byte,y,xsize*z,img2->xsize) = 255;
      }
    }
  }      
}  

/*********************************************************/
/**	panelzy_image					**/
/** copies img1(x,y,z) to img2(x,y) with the z planes	**/
/** placed in one plane in adjacent panels vertically	**/
/** (in columns) as opposed to panelz which does so in	**/
/** horazontally (in rows).				**/
/*********************************************************/
panelzy_img(img1,img2)
image_type *img1,*img2;
{
  int x,y,z,xsize,ysize,zsize;
  
  /**** initialize ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  
  /**** if not byte then read from data ****/
  if(img1->type == IMAGE || img1->type == FILTER){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  AREF(img2->data,y+ysize*z,x,img2->xsize) =
	    AREF3(img1->data,z,y,x,ysize,xsize);
	}
	/**** paint vertical bars ****/
	if(padgiven)
          AREF(img2->data,ysize*z,x,img2->xsize) = padvalue;
	else
          AREF(img2->data,ysize*z,x,img2->xsize) = img2->maxval;
      }
    }
    
  /**** else read from byte ****/
  }else if(img1->type == BYTE){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
	  AREF(img2->byte,y+ysize*z,x,img2->xsize) =
	    AREF3(img1->byte,z,y,x,ysize,xsize);
	}
	/**** paint vertical bars ****/
	if(padgiven)
          AREF(img2->byte,ysize*z,x,img2->xsize) = padvalue;
	else
          AREF(img2->byte,ysize*z,x,img2->xsize) = 255;
      }
    }
  }      
}  

