/*********************************************************/
/**	blob						**/
/** performs blob operation- finds all connected regions**/
/** that are less than -t threshold, and marks them with**/
/** a unique label.					**/
/**							**/
/**  arguments:						**/
/**	-i  <vim>	direction-of-contrast image	**/
/**	-o  <vim>	feature image			**/
/**	-t  <val>	threshold at val (x<val=0)	**/
/**	-c  <str>	comment string			**/
/**	-z  val		zoom image x val		**/
/**	-d		display when done		**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  int arg,intval();
  char *stringval();
  float floatval();
  int i,j;

  /**** read input image ****/
  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type == BYTE) convert_img(img1,IMAGE,1/*scale*/);

  /**** create blob image ****/
  img2 = make_img(stringval("-o",argc,argv),
		  stringval("-c",argc,argv),
		  BYTE,img1->xsize,img1->ysize,img1->zsize);

  /**** do the blob thing ****/
  blob_img(img1,img2,floatval("-t",argc,argv));

  /**** clean up & write file ****/
  if(is_arg("-z",argc,argv)) zoom_img(img2,floatval("-z",argc,argv));
  if(is_arg("-d",argc,argv)) display_img( img2);
  if(is_arg("-o",argc,argv)) write_img(   img2);

}

/*********************************************************/
/**	blob image					**/
/** performs a blob segmentation of an image		**/
/*********************************************************/
#define MAXCOLORS 1024
blob_img(img1,img2,thresh)
image_type *img1,*img2;
float thresh;
{
  register int x,y,z,xsize,ysize,zsize;
  int i,j,x1,x2,y1,y2,margin=10;
  int class[MAXCOLORS],color=0,temp;
  
  /**** initialize ****/
  if(img1==NULL){printf("ERROR blob_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR blob_img: img2=NULL\n"); exit(1);}
  if(img2->type != BYTE){
    printf("ERROR blob_img: img2->type not BYTE %d\n",img2->type);
    exit(1);
  }
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  for(i=0;i<MAXCOLORS;i++) class[i] = i;
  
  /**** check parameters ****/
  if(xsize != img2->xsize ||
     ysize != img2->ysize ||
     zsize != img2->zsize	){
    printf("ERROR blob_img: image sizes don't match\n");
    exit(1);
  }
  
  /**** clear the edges ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(i=0;i<margin;i++){
        AREF3(img2->byte,z,y,i,        ysize,xsize) = 0;
        AREF3(img2->byte,z,y,xsize-i-1,ysize,xsize) = 0;
      }
    }
    for(x=0;x<xsize;x++){   
      for(i=0;i<margin;i++){
        AREF3(img2->byte,z,i,        x,ysize,xsize) = 0;
        AREF3(img2->byte,z,ysize-i-1,x,ysize,xsize) = 0;
      }
    }
  }

  /**** copy img1 to blob in reverse binary ****/
  for(z=0;z<zsize;z++){
    for(y=margin;y<ysize-margin-1;y++){
      for(x=margin;x<xsize-margin-1;x++){
	if(AREF3(img1->data,z,y,x,ysize,xsize) < thresh)
	  AREF3(img2->byte,z,y,x,ysize,xsize) = 200;
        else
	  AREF3(img2->byte,z,y,x,ysize,xsize) = 0;
      }
    }
  }

  /**** blob ****/
  for(z=0;z<zsize;z++){
    for(y=1;y<ysize;y++){
      for(x=1;x<xsize;x++){
	
	/**** if pix zero go to next pix ****/
        if(AREF3(img2->byte,z,y,x,ysize,xsize)){
	  
	  
	  /**** if above>0 and left=0 then copy from above ****/
	  if(AREF3(img2->byte,z,y-1,x,ysize,xsize) &&
            !AREF3(img2->byte,z,y,x-1,ysize,xsize))
	      AREF3(img2->byte,z,y,x,ysize,xsize) = 
	      AREF3(img2->byte,z,y-1,x,ysize,xsize);
	  
	  /**** if left>0 and above=0 then copy from left ****/
	  if(AREF3(img2->byte,z,y,x-1,ysize,xsize) &&
	    !AREF3(img2->byte,z,y-1,x,ysize,xsize))
	      AREF3(img2->byte,z,y,x,ysize,xsize) =
	      AREF3(img2->byte,z,y,x-1,ysize,xsize);
	  
	  /**** if left and above both > 0 then copy from left ... ****/
	  if(AREF3(img2->byte,z,y,x-1,ysize,xsize) &&
	     AREF3(img2->byte,z,y-1,x,ysize,xsize)){
	       AREF3(img2->byte,z,y,x,ysize,xsize) =
	       AREF3(img2->byte,z,y,x-1,ysize,xsize);
	    
	    /**** if above different from left then modify classes ****/
	    if(class[AREF3(img2->byte,z,y,x-1,ysize,xsize)] !=
	       class[AREF3(img2->byte,z,y-1,x,ysize,xsize)]){
	      
	      /**** copy from above ****/
	      AREF3(img2->byte,z,y,x,ysize,xsize) =
	      AREF3(img2->byte,z,y-1,x,ysize,xsize);
	      
	      /**** for each color value in the class ****/
	      for(i=0;i<color;i++){
		
		/**** if same value as left color then write above color ****/
		if(class[i] == class[AREF3(img2->byte,z,y,x-1,ysize,xsize)]){
		  if(i != AREF3(img2->byte,z,y,x-1,ysize,xsize))
		    class[i] = class[AREF3(img2->byte,z,y-1,x,ysize,xsize)];
		}
	      }
	      class[AREF3(img2->byte,z,y,x-1,ysize,xsize)] =
		class[AREF3(img2->byte,z,y-1,x,ysize,xsize)];
	    }
	  }
	  
	  /**** if above and left both=0 then start new color ****/
	  if(!AREF3(img2->byte,z,y,x-1,ysize,xsize) && 
	     !AREF3(img2->byte,z,y-1,x,ysize,xsize)){
	    color++;
	    if(color >= MAXCOLORS){
	      printf("ERROR img2->byte_img: too many blobs %d\n",color);
	      exit(1);
	    }
	    AREF3(img2->byte,z,y,x,ysize,xsize) = color;
	  }
	  
        }
      }
    }
  }
  
  /**** remap image ****/
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        AREF3(img2->byte,z,y,x,ysize,xsize) = 
          class[AREF3(img2->byte,z,y,x,ysize,xsize)] + MAPOFFSET;
      }
    }
  }

}



