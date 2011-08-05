/*********************************************************/
/**	cutvim						**/
/** cuts a region out of img1 and writes it as img2	**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-x size		region x size			**/
/**	-y size		region y size			**/
/**	-z size		region z size			**/
/**	-xo loc		region x origin			**/
/**	-yo loc		region y origin			**/
/**	-zo loc		region z origin			**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int intval(),xorg,yorg,zorg,xsize,ysize,zsize;
  char *stringval();
  float floatval();

  /**** read img1 ****/
  img1 = read_img(stringval("-i",argc,argv));

  /**** compute region ****/
  if(is_arg("-x",argc,argv)) xsize = intval("-x",argc,argv);
  else xsize = img1->xsize;
  if(is_arg("-y",argc,argv)) ysize = intval("-y",argc,argv);
  else ysize = img1->ysize;
  if(is_arg("-z",argc,argv)) zsize = intval("-z",argc,argv);
  else zsize = img1->zsize;
  if(is_arg("-xo",argc,argv)) xorg = intval("-xo",argc,argv);
  else xorg = 0;
  if(is_arg("-yo",argc,argv)) yorg = intval("-yo",argc,argv);
  else yorg = 0;
  if(is_arg("-zo",argc,argv)) zorg = intval("-zo",argc,argv);
  else zorg = 0;

  img2 = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		          img1->type,xsize,ysize,zsize);
  cut_img(img1,img2,xorg,yorg,zorg);

  process_img(img2,argc,argv);

  if(is_arg("-o",argc,argv)) write_img(   img2);
  //if(is_arg("-d",argc,argv)) xdisplay_img(img2,stringval("-d",argc,argv));
}
/*********************************************************/
/**	cut image					**/
/** copies data from img1 to img2. This routine		**/
/** assumes header information has been initialized.	**/
/*********************************************************/
cut_img(img1,img2,xorg,yorg,zorg)
image_type *img1,*img2;
int xorg,yorg,zorg;
{
register int x,y,z,xsize,ysize,zsize;
unsigned short *sptr1,*sptr2;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR cut_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR cut_img: img2=NULL\n"); exit(1);}
  xsize = img2->xsize;
  ysize = img2->ysize;
  zsize = img2->zsize;

  /**** check parameters ****/
  if(	xsize+xorg > img1->xsize ||
	ysize+yorg > img1->ysize ||
	zsize+zorg > img1->zsize){
    printf("ERROR cut_img: region too large\n");
    exit(1);
  }

  /**** copy image ****/
  if(img1->type == IMAGE || img1->type == FILTER){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  AREF3(img2->data,z,y,x,ysize,xsize) = 
	      AREF3(img1->data,z+zorg,y+yorg,x+xorg,img1->ysize,img1->xsize);
	}
      }
    }
  }

  /**** copy byte ****/
  else if(img1->type == BYTE){
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  AREF3(img2->byte,z,y,x,ysize,xsize) = 
	      AREF3(img1->byte,z+zorg,y+yorg,x+xorg,img1->ysize,img1->xsize);
	}
      }
    }
  }

  /**** copy byte ****/
  else if(img1->type == BRAIN){
    sptr1 = (unsigned short *)(img1->byte);
    sptr2 = (unsigned short *)(img2->byte);
    for(z=0;z<zsize;z++){
      for(y=0;y<ysize;y++){
	for(x=0;x<xsize;x++){
	  AREF3(sptr2,z,y,x,ysize,xsize) = 
	      AREF3(sptr1,z+zorg,y+yorg,x+xorg,img1->ysize,img1->xsize);
	}
      }
    }
  }

}


