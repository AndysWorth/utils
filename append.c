/*********************************************************/
/**	Append						**/
/** appends the z-planes all input images		**/
/**							**/
/**	-i file		input image file		**/
/**	-i# file	additional input image file	**/
/**	-o file		output image file 		**/
/**	-d		display also			**/
/**	-dx loc		display x location		**/
/**	-dy loc		display y location		**/
/**	-dh value	display high value (255?)	**/
/**	-dl value	display low value  (0?)		**/
/**	-c  string	comment string			**/
/**	-b		convert output to byte		**/
/**	-Z  val		zoom image x val		**/
/**	-e		equalize image [0-255]		**/
/**	-s  value	saturate image decay (10 - 400)	**/
/**	-m  value	multiply by scaling constant	**/
/**	-k  value	add constant	**/
/**	-t  val		threshold image at val		**/
/**	-q		quiet (no run-time printing)	**/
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
  int i,j,index=0;
  char str[10];

  /**** check for -i arg ****/
  if(is_arg("-i",argc,argv)){
    img1 = read_img(stringval("-i",argc,argv));
    index++;
  }

  /**** check for -i# args ****/
  for(i=0;i<10;i++){
    sprintf(str,"-i%1d",i);
    if(is_arg(str,argc,argv)){
      if(index==0){
        img1 = read_img(stringval(str,argc,argv));
      }else{
	img2 = read_img(stringval(str,argc,argv));
	img1 = append_img(img1,img2);
      }
      index++;
    }
  }

  /**** process image ****/
  process_img(img1,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img1);
  if(is_arg("-o",argc,argv)) write_img(   img1);
}

/*********************************************************/
/**	append_img					**/
/** appends img2 onto img1 and returns the result	**/
/*********************************************************/
image_type *append_img(img1,img2)
image_type *img1, *img2;
{
  register int i,x,y,z,xsize,ysize,zsize;
  image_type *new_img;

  /**** get img1 dimensions ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  /**** check image dimensions ****/
  if(	xsize != img2->xsize ||
	ysize != img2->ysize  ){
    printf("ERROR appen_img: image dimension mismatch\n");
    exit(1);
  }
  if(img1->type != img2->type){
    printf("ERROR append_img image type mismatch %d <> %d\n",
	   img1->type,img2->type);
    exit(1);
  }

  /**** create new image ****/
  new_img = make_img("nostring","appended",img1->type,
			xsize, ysize, (img1->zsize + img2->zsize) );

  /**** copy image or filter ****/
  if(img1->type == IMAGE || img1->type == FILTER){

  /**** copy image1 data to new image ****/
    for(z=0; z<zsize; z++){
      for(y=0; y<ysize; y++){
	for(x=0; x<xsize; x++){
	  AREF3(new_img->data, z, y, x, ysize, xsize) =
	  AREF3(img1->data,    z, y, x, ysize, xsize);
	}
      }
    }

    /**** copy image2 data to new image ****/
    for(z=zsize; z<(img1->zsize+img2->zsize); z++){
      for(y=0; y<ysize; y++){
	for(x=0; x<xsize; x++){
	  AREF3(new_img->data, z,         y, x, ysize, xsize) =
	  AREF3(img2->data,z-img1->zsize, y, x, ysize, xsize);
	}
      }
    }

    /**** copy byte ****/
    }else if(img1->type == BYTE){

    /**** copy img1 byte to new image ****/
    for(z=0; z<zsize; z++){
      for(y=0; y<ysize; y++){
	for(x=0; x<xsize; x++){
	  AREF3(new_img->byte, z, y, x, ysize, xsize) =
	  AREF3(img1->byte,    z, y, x, ysize, xsize);
	}
      }
    }

    /**** copy image2 data to new image ****/
    for(z=zsize; z<(img1->zsize+img2->zsize); z++){
      for(y=0; y<ysize; y++){
	for(x=0; x<xsize; x++){
	  AREF3(new_img->byte, z,         y, x, ysize, xsize) =
	  AREF3(img2->byte,z-img1->zsize, y, x, ysize, xsize);
	}
      }
    }
  }

  /**** return result ****/
  return(new_img);
}

