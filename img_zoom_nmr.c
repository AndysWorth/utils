/* img_zoom.c		DNK CMA/MAP  6/16/90

	Performs user selectable zoom (or unzoom) of image data 

*/
# include <stdio.h>
# include <math.h>
# include <ctype.h>
# include <strings.h>
# include <sys/param.h>

#define	INVERT	0		/* 1 = TRUE */
#define	ROTATE	0		/* 1 = TRUE */
#define	SWAP  	0		/* 1 = TRUE */
#define	SCALE  	1		/* 1 = TRUE */

main(argc,argv)
int	argc;
char **argv;
{
	FILE 	*fpi,*fpo;
	int	i,j,k,l,n,rval,rows=256,cols=256; 
	int	ix,iy;
	short	indata[256][256],*outdata,*sp;
	short   newin[256][256];
	float	avg,std,mx,mn,fact;
	double	zdimin,xdimin,ydimin;
	double	zdimout,xdimout,ydimout;
	float	*floataddr,*fp,*fpt,*floattemp,*outfdata;
	char	type[5],ifile[MAXPATHLEN],ofile[MAXPATHLEN],head[4096];

	/* check usage and parse command line */
        if ((argc != 4) && (argc != 6)) { 
	  fprintf(stderr,"Usage: img_zoom img_type input_file output_file [orig_scale new_scale]\n");
	  exit(-1);
	}
	strcpy(type,argv[1]); 
	sprintf(ifile,"%s.%s",argv[2],argv[1]);
	sprintf(ofile,"%s.img",argv[3]);

	if(argc==4){
	  /* display input spatial resolution and get output spatial resolution */
	  if(strcmp(type,"flt") == 0 || strcmp(type,"img") == 0){
	    fprintf(stdout,"Enter input inplane spatial resolution\n");
	    scanf("%lf",&xdimin);
	  }
	  else {
	    get_vox_dim(type,argv[3],&xdimin,&ydimin,&zdimin);
	  }
	  fprintf(stdout,"Enter the desired inplane resolution:  ");
	  scanf("%lf",&xdimout);
	}
	else{
	  xdimin = atof(argv[4]);
	  xdimout = atof(argv[5]);
	}

	/* report */
	fprintf(stdout,"The input spatial resolution is %lf\n",xdimin);
	fprintf(stdout,"The output spatial resolution is %lf\n",xdimout);

	if(INVERT) fprintf(stderr,"INVERT IS ON...\n");
	if(ROTATE) fprintf(stderr,"ROTATE IS ON...\n");
	if(SWAP) fprintf(stderr,"L/R SWAP IS ON...\n");
	if(SCALE) fprintf(stderr,".FLT RESCALE TO MAX RANGE IS ON...\n");
        else fprintf(stderr,".FLT RESCALE TO MAX RANGE IS OFF...\n");

	/* open input image file */
	if((fpi=fopen(ifile,"r")) == NULL){
	  fprintf(stdout,"Error opening file %s\n",ifile);
	  exit(-1);
	}

	/* load data */
	if(strcmp(type,"ged") == 0){
	  fprintf(stdout,"Reading ged file %s\n",ifile);
	  fseek(fpi, 14336, 0);
	  rval = fread(indata, sizeof(short), 256*256, fpi);
	}
	else if(strcmp(type,"img") == 0){ 
	  fprintf(stdout,"Reading img file %s\n",ifile);
	  rval = fread(indata,sizeof(short),256*256,fpi);
	}
	else if(strcmp(type,"flt") == 0){ 
	  fprintf(stdout,"Reading flt file %s\n",ifile);
	  rewind(fpi);
     	  fread(&rows, sizeof(int), 1, fpi);
     	  fseek(fpi, 128, 0);
     	  fread(&cols, sizeof(int), 1, fpi);
     	  fseek(fpi, 512, 0);
	  floataddr = (float *)calloc(rows*cols,sizeof(float));
	  if(floataddr==(float *)NULL){
	    fprintf(stderr,"calloc error, bye\n");
	    exit(-1);
	  }
	  floattemp = (float *)calloc(rows*cols,sizeof(float));
	  if(floattemp==(float *)NULL){
	    fprintf(stderr,"calloc error, bye\n");
	    exit(-1);
	  }
    	  rval = fread(floataddr, sizeof(float), rows*cols, fpi);
	  mx = mn = *floataddr;
	  for(fp=floataddr,i=0;i<rows*cols;i++,fp++){
	    if(*fp > mx) mx = *fp;
	    if(*fp < mn) mn = *fp;
	  }
	  /*mn = (float)(fabs((double)(mn)));*/
	  /*fact = mn > mx ? (4096.*1.08)/mn:(4096.*1.08)/mx;*/
	  fact = 50000.;
	  /*mx = 100.;
	  mn = 0.;*/
	  fprintf(stderr,"mx = %f, mn = %f, fact=%f\n",mx,mn,fact);
	  for(fp=floataddr,i=0;i<rows;i++){
	    for(j=0;j<cols;j++,fp++){
	      ix = (int)(128-(rows/2.)+i);
	      iy = (int)(128-(cols/2.)+j);
	      if(ix > 255) ix = 255;
	      else if(ix < 0) ix = 0;
	      if(iy > 255) iy = 255;
	      else if(iy < 0) iy = 0;
	      if(SCALE) indata[ix][iy] = nint((double)(((*fp-mn)/(mx-mn))*32000.));
	      else indata[ix][iy] = nint(*fp);
	    }
	  }
	}
	else { 
	  fprintf(stdout,"Invalid type %s, must be img, flt or ged, bye.\n",type);
	  exit(-1);
	}
	fclose(fpi);


	if(INVERT){
	  /* swap top to bottom */
	  for(i=0,k=255;i<256;i++,k--){
	    for(j=0;j<256;j++){
	      newin[i][j] = indata[k][j];
	    }
	  }
	  for(i=0;i<256;i++){
	    for(j=0;j<256;j++){
	      indata[i][j] = newin[i][j];
	    }
	  }
	}
	if(ROTATE){
	  fpt = floattemp;
	  for(i=0;i<256;i++){
	    for(j=0;j<256;j++,fpt++){
	      if(strcmp(type,"flt")==NULL) *fpt = *(floataddr+j*cols + i);
	      else newin[j][i] = indata[i][j];
	    }
	  }
	  fp = floataddr; 
	  fpt = floattemp; 
	  for(i=0;i<256;i++){
	    for(j=0;j<256;j++,fp++,fpt++){
	      if(strcmp(type,"flt")==NULL) *fp = *fpt;
	      else indata[i][j] = newin[i][j];
	    }
	  }
	}
	if(SWAP){
	/* swap left to right */
	for(i=0;i<256;i++){
	  for(j=0,l=255;j<256;j++,l--){
	    newin[i][j] = indata[i][l];
	  }
	}
	for(i=0;i<256;i++){
	  for(j=0;j<256;j++){
	    indata[i][j] = newin[i][j];
	  }
	}
	}

	/* do the zoom */
#ifdef NOTDEF
	fprintf(stdout,"\nDoing the zoom from %lf to %lf inplane resolution \n",
	  xdimin,xdimout);
	if(strcmp(type,"flt")==NULL){
	  expandf(xdimin,xdimout,&outfdata,floataddr);
	}
	else expand(xdimin,xdimout,&outdata,indata);
#endif NOTDEF
	expand(xdimin,xdimout,&outdata,indata);

#ifdef NOTDEF
	/* really make sure that there are no zeros (for ged)*/
	if(strcmp(type,"ged")==0 ){
	  for(sp=outdata,i=0;i<256*256;sp++,i++) {
	    if(*sp < 1024) *sp = 1024;
	  }
	}
#endif NOTDEF

	/* write the output file */
	if((fpo=fopen(ofile,"w"))==NULL){
	  fprintf(stderr,"Error opening output file %s, bye\n",ofile);
	  exit(-1);
	}
#ifdef NOTDEF
	if(strcmp(type,"flt")==NULL){
          rval = fwrite(&rows, sizeof(int), 1, fpo);
          fseek(fpo, 128, 0);
          fwrite(&cols, sizeof(int), 1, fpo);
          fseek(fpo, 512, 0);
          fwrite(outfdata, sizeof(float), 256 * 256, fpo);
	}
	else
#endif NOTDEF
        fwrite(outdata, sizeof(short), 256 * 256, fpo);
	fclose(fpo);
}

expand(res_in,res_out,data_out,data_in)
double	res_in,res_out;
short   data_in[256][256],**data_out;
{
        int     i,j,a0,a1,a2,a3;
	float	fx,fy,nx,ny,ox,oy,inten;

	*data_out = (short *) calloc(256*256,sizeof(short));

#ifdef NOTDEF
        for (i = 0; i < 256; i++){
          for (j = 0; j < 256; j++) {
	    *(*data_out+(j)+(i)*256) = 9457;
	  }
	}
#endif NOTDEF




        for (i = 0; i < 256; i++){
	  ny = (i-128)*res_out;
	  oy = ny/res_in+128;
	  fy = oy - (int)(oy);
          for (j = 0; j < 256; j++) {
	    nx = (j-128)*res_out;
	    ox = nx/res_in+128;
	    fx = ox - (int)(ox);
	  
	    /* range check */
	    if((ox < 0.) || (ox > 255.) || 
	       (oy < 0.) || (oy > 255.)) { /* out of range */ 
	      inten = 0.;
	    }
	    else {
	      a0 = data_in[(int)(oy)][(int)(ox)];
	      a1 = data_in[(int)(oy+1)][(int)(ox)] - a0;
	      a2 = data_in[(int)(oy)][(int)(ox+1)] - a0;
	      a3 = data_in[(int)(oy+1)][(int)(ox+1)]-a0-a1-a2;
	      inten =a0+(fy*a1)+(fx*a2)+(fx*fy*a3);
	    }
	    *(*data_out+(j)+(i)*256) = (short)(inten+.5);
          }
	}
}

expandf(res_in,res_out,data_out,data_in)
double  res_in,res_out;
float   data_in[256][256],**data_out;
{
        int     i,j,a0,a1,a2,a3;
        float   fx,fy,nx,ny,ox,oy,inten,*fp;
 
        *data_out = (float *) calloc(256*256,sizeof(float));
	for(i=0,fp=*data_out;i<256*256;i++,fp++) *fp = 0.0;
 
        for (i = 0; i < 256; i++){
          ny = (i-128)*res_out;
          oy = ny/res_in+128;
          fy = oy - (int)(oy);
          for (j = 0; j < 256; j++) {
            nx = (j-128)*res_out;
            ox = nx/res_in+128;
            fx = ox - (int)(ox);
        
            /* range check */
            if((ox < 0.) || (ox > 255.) ||
               (oy < 0.) || (oy > 255.)) { /* out of range */
              inten = 0.0;
            }
            else {
              a0 = data_in[(int)(oy)][(int)(ox)];
              a1 = data_in[(int)(oy+1)][(int)(ox)] - a0;
              a2 = data_in[(int)(oy)][(int)(ox+1)] - a0;
              a3 = data_in[(int)(oy+1)][(int)(ox+1)]-a0-a1-a2;
              inten =a0+(fy*a1)+(fx*a2)+(fx*fy*a3);
            }
            *(*data_out+(j)+(i)*256) = (float)(inten);
          }
        }
}
