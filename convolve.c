/*********************************************************/
/**	convolve					**/
/** convolves image with filter.			**/
/**							**/
/**	-i file		input image file		**/
/**	-o file		output image file 		**/
/**	-f file		convolution filter file 	**/
/**	-except float	convolve except where img=float	**/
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
/**	-k  value	add constant			**/
/**	-t  val		threshold image at val		**/
/**	-q		quiet (no run-time printing)	**/
/*********************************************************/
#include "maineye.h"
main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2,*filt;
  int intval(),verbose,wrap,except;
  char *stringval(),*disp_name;
  float floatval();

  /**** open images and filter ****/
  if(is_arg("-f",argc,argv)) filt = read_img(stringval("-f",argc,argv));
  else printf("ERROR convolve: -f filter file required\n");
  if(filt->type == IMAGE) convert_img(filt,FILTER,1/*scale*/);
  img1 = read_img(stringval("-i",argc,argv));
  if(img1->type == BYTE) convert_img(img1,IMAGE,1/*scale*/);
  img2 = make_img(stringval("-o",argc,argv),stringval("-c",argc,argv),
		  IMAGE,img1->xsize,img1->ysize,img1->zsize*filt->zsize);

  /**** set flags ****/
  verbose = is_arg("-v",argc,argv);
  wrap = is_arg("-wrap",argc,argv);
  except = is_arg("-except",argc,argv);

  /**** check for display name ****/
  disp_name = stringval("-d", argc, argv);

  /**** convolve the image ****/
  if(filt->type == FILTER){
    if(except) e_convolve_img(img1,filt,img2,verbose,
	floatval("-except", argc, argv));
    else if(wrap)wrapconvolve_img(img1,filt,img2,verbose);
    else        convolve_img(img1,filt,img2,verbose);
  }
  else if(filt->type == VECTOR) vconvolve_img(img1,filt,img2);

  /**** process image ****/
  process_img(img2,argc,argv);

  /**** display image ****/
  if(is_arg("-d",argc,argv)) xdisplay_img(img2, disp_name);

  /**** write image ****/
  if(is_arg("-o",argc,argv)) write_img(img2);
}

/*********************************************************/
/**	convolve image					**/
/** Convolves img1 with filter to produce img2.		**/
/** Every plane of img1 is convolved with every plane	**/
/** of filt to produce img2 that has as many z-planes	**/
/** as z of img1 times z of filt.			**/
/*********************************************************/
convolve_img(img1,filt,img2,verbose)
image_type *img1,*filt,*img2;
int verbose;
{
  register int x,y,xx,yy,z,z2;
  register float filtval;
  int xsize,ysize,zsize,fxsize,fysize,fzsize;
  int hafx,hafy;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR convolve_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR convolve_img: img2=NULL\n"); exit(1);}
  if(filt==NULL){printf("ERROR convolve_img: filt=NULL\n"); exit(1);}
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
        printf("ERROR convolve: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  /**** convolve ****/
  for(z=0;z<zsize;z++){
    for(z2=0;z2<fzsize;z2++){
    if(verbose)fprintf(stderr,"%4d    \r",z2);
      for(y=hafy;y<ysize-hafy;y++){
        for(x=hafx;x<xsize-hafx;x++){
          AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) = 0.0;
          for(yy=0;yy<fysize;yy++){
            for(xx=0;xx<fxsize;xx++){
              filtval = AREF3(filt->data,z2,yy,xx,fysize,fxsize);
	      if(filtval>SMALLNUM || filtval <(-SMALLNUM)){
                AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) += 
                AREF3(img1->data,z,y+yy-hafy,x+xx-hafx,ysize,xsize) *
                filtval;
              }
            }
          }
        }
      }
    }
  }
  if(verbose)printf("\n");
}

/*********************************************************/
/**	wrapconvolve image				**/
/** Convolves img1 with filter to produce img2.		**/
/** Every plane of img1 is convolved with every plane	**/
/** of filt to produce img2 that has as many z-planes	**/
/** as z of img1 times z of filt.			**/
/*********************************************************/
wrapconvolve_img(img1,filt,img2,verbose)
image_type *img1,*filt,*img2;
int verbose;
{
  register int x,y,wrapx,wrapy,xx,yy,z,z2;
  register float val,filtval;
  int xsize,ysize,zsize,fxsize,fysize,fzsize;
  int hafx,hafy;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR wrapconvolve_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR wrapconvolve_img: img2=NULL\n"); exit(1);}
  if(filt==NULL){printf("ERROR wrapconvolve_img: filt=NULL\n"); exit(1);}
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
        printf("ERROR wrapconvolve: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  /**** wrapconvolve ****/
  for(z=0;z<zsize;z++){
    for(z2=0;z2<fzsize;z2++){
    if(verbose)fprintf(stderr,"%4d    \r",z2);
      for(y=0;y<ysize;y++){
        for(x=0;x<xsize;x++){
          AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) = 0.0;
          for(yy=0;yy<fysize;yy++){
	    wrapy = y+yy-hafy;
	    if(wrapy >= ysize) wrapy -= ysize;
	    if(wrapy < 0)      wrapy += ysize;
            for(xx=0;xx<fxsize;xx++){
	      wrapx = x+xx-hafx;
	      if(wrapx>=xsize) wrapx -= xsize;
	      if(wrapx<0)      wrapx += xsize;
              filtval = AREF3(filt->data,z2,yy,xx,fysize,fxsize);
                AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) += 
                AREF3(img1->data,z,wrapy,wrapx,ysize,xsize) *
                filtval;
	    }
          }
        }
      }
    }
  }
  if(verbose)printf("\n");
}

/*********************************************************/
/**	vconvolve image					**/
/** Convolves img1 with filter to produce img2.		**/
/** This version assumes filt is a vector type.		**/
/** Every plane of img1 is convolved with every plane	**/
/** of filt to produce img2 that has as many z-planes	**/
/** as z of img1 times z of filt.			**/
/*********************************************************/
vconvolve_img(img1,filt,img2)
image_type *img1,*filt,*img2;
{
  register int x,y,xx,yy,z,z2;
  register float filtval;
  int xsize,ysize,zsize,fxsize,fysize,fzsize;
  int hafx,hafy,hafz;
  int *vx,*vy,*vz;
  float *vval;
  int i,vlen;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR vconvolve_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR vconvolve_img: img2=NULL\n"); exit(1);}
  if(filt==NULL){printf("ERROR vconvolve_img: filt=NULL\n"); exit(1);}
  if(filt->type != VECTOR){
    printf("ERROR vconvolve_img: filt type %d must be VECTOR\n",filt->type);
    exit(1);
  }
  if(img1->zsize != 1){
    printf("ERROR vconvolve_img: img1->zsize must be 1\n");
    exit(1);
  }
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;
  fxsize = filt->xsize;
  fysize = filt->ysize;
  fzsize = filt->zsize;
  hafx = fxsize/2;
  hafy = fysize/2;
  hafz = fzsize/2;

  /**** check parameters ****/
  if(img2->xsize != xsize ||
     img2->ysize != ysize ||
     img2->zsize != fzsize*zsize ){
        printf("ERROR vconvolve: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  /**** allocate coords arrays ****/
  vlen = vec_len(filt);
  vx = (int*)malloc(vlen*sizeof(int));
  vy = (int*)malloc(vlen*sizeof(int));
  vz = (int*)malloc(vlen*sizeof(int));
  vval = (float*)malloc(vlen*sizeof(float));

  /**** copy filter vector ****/
  for(i=0;i<vlen;i++){
    vx[i] = *(filt->byte+(i*3)+1) - hafx;
    vy[i] = *(filt->byte+(i*3)+2) - hafy;
    vz[i] = *(filt->byte+(i*3)+3);
    vval[i] = *(filt->data+i);
  }

  /**** vconvolve ****/
  for(y=0;y<ysize;y++){
    for(x=0;x<xsize;x++){
      for(i=0;i<vlen;i++){
	if(INBOUNDS(x+vx[i],y+vy[i],0)){
	  AREF3(img2->data,vz[i],y,x,ysize,xsize) += 
	    AREF3(img1->data,0,y+vy[i],x+vx[i],ysize,xsize) * vval[i];
	}
      }
    }
  }
}


/*********************************************************/
/**	e_convolve image				**/
/** Convolves img1 with filter to produce img2.		**/
/** Does not convolve if img1=except and divides the	**/
/** result by the sum of the filter values used (i.e.	**/
/** the convolution is always normalized).		**/
/** Every plane of img1 is convolved with every plane	**/
/** of filt to produce img2 that has as many z-planes	**/
/** as z of img1 times z of filt.			**/
/*********************************************************/
e_convolve_img(img1,filt,img2,verbose,except)
image_type *img1,*filt,*img2;
int verbose;
float except;
{
  register int x,y,xx,yy,z,z2;
  register float filtval;
  int xsize,ysize,zsize,fxsize,fysize,fzsize;
  int hafx,hafy;
  float denom,img1datum;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR convolve_img: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR convolve_img: img2=NULL\n"); exit(1);}
  if(filt==NULL){printf("ERROR convolve_img: filt=NULL\n"); exit(1);}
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
        printf("ERROR convolve: %s %s size mismatch\n",
				img1->filename,img2->filename);
  exit(1);
  }

  /**** convolve ****/
  for(z=0;z<zsize;z++){
    for(z2=0;z2<fzsize;z2++){
    if(verbose)fprintf(stderr,"%4d    \r",z2);
      for(y=hafy;y<ysize-hafy;y++){
        for(x=hafx;x<xsize-hafx;x++){
          AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) = 0.0;
	  denom = 0.0;
          for(yy=0;yy<fysize;yy++){
            for(xx=0;xx<fxsize;xx++){
              filtval =   AREF3(filt->data,z2,yy,xx,fysize,fxsize);
              img1datum = AREF3(img1->data,z,y+yy-hafy,x+xx-hafx,ysize,xsize);
	      if((img1datum!=except)&&
		  (filtval>SMALLNUM || filtval <(-SMALLNUM))){
                AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) += 
                  img1datum * filtval;
		denom += filtval;
                } /* if */
              } /* for xx */
            } /* for yy */
	  if(denom!=0.0) /* normalize the result */
            AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) /= denom;
	  else
            AREF3(img2->data,z*fzsize+z2,y,x,ysize,xsize) = except;
          } /* for x */
        } /* for y */
      } /* for z2 */
    } /* for z */
  if(verbose)printf("\n");
} /* e_convolve_img */
