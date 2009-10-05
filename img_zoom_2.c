/* img_zoom_2.c		DNK CMA/MAP  6/16/90

	Performs user selectable zoom (or unzoom) of image data 

*/
# include <stdio.h>
# include <math.h>
# include <ctype.h>
# include <strings.h>
# include <sys/param.h>

#define	INVERT	0		/* 1 = TRUE */

main(argc,argv)
int	argc;
char **argv;
{
	FILE 	*fpi,*fpo;
	int	i,j,k,l,n,rval,rows,cols; 
	short	indata[256][256],*outdata,*sp;
	short   newin[256][256];
	float	avg,std,mx,mn,fact;
	double	zdimin,xdimin,ydimin;
	double	zdimout,xdimout,ydimout;
	float	*floataddr,*fp;
	char	type[5],ifile[MAXPATHLEN],ofile[MAXPATHLEN],head[4096];

	/* check usage and parse command line */
        if ((argc != 5) && (argc!=9)) { 
	  fprintf(stderr,"Usage: img_zoom img_type full_dir input_file output_file [inx iny outx outy]\n");
	  exit(-1);
	}
	strcpy(type,argv[1]); 
	sprintf(ifile,"%s/%s.%s",argv[2],argv[3],argv[1]);
	sprintf(ofile,"%s/%s.img",argv[2],argv[4]);
	if(argc==5){
	  if(strcmp(type,"flt") == 0 || strcmp(type,"img") == 0){
	    fprintf(stdout,"Enter input x spatial resolution\n");
	    scanf("%lf",&xdimin);
	    fprintf(stdout,"Enter input y spatial resolution\n");
	    scanf("%lf",&ydimin);
	  }
	  else {
	    get_vox_dim(type,argv[3],&xdimin,&ydimin,&zdimin);
	    fprintf(stdout,"The input x resolution is x = %lf,y resolution = %lf, slth= %lf\n",
	      xdimin,ydimin,zdimin);
	  }
	  fprintf(stdout,"Enter the desired x resolution:  ");
	  scanf("%lf",&xdimout);
	  fprintf(stdout,"Enter the desired y resolution:  ");
	  scanf("%lf",&ydimout);
	}
	else{
	  xdimin = atof(argv[5]);
	  ydimin = atof(argv[6]);
	  xdimout = atof(argv[7]);
	  ydimout = atof(argv[8]);
	}

	if(INVERT) fprintf(stderr,"INVERT IS ON...\n");
	      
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
    	  rval = fread(floataddr, sizeof(float), rows*cols, fpi);
	  mx = mn = *floataddr;
	  for(fp=floataddr,i=0;i<rows*cols;i++,fp++){
	    if(*fp > mx) mx = *fp;
	    if(*fp < mn) mn = *fp;
	  }
	  mn = (float)(fabs((double)(mn)));
	  /*fact = mn > mx ? (4096.*1.08)/mn:(4096.*1.08)/mx;*/
	  fact = 50000.;
	  fprintf(stderr,"mx = %f, mn = %f, fact=%f\n",mx,mn,fact);
	  for(fp=floataddr,i=0;i<rows;i++){
	    for(j=0;j<cols;j++,fp++){
	      /*indata[(int)(128-(rows/2)+i)][(int)(128-(cols/2)+j)]=*fp*fact;*/
	      indata[(int)(128-(rows/2)+i)][(int)(128-(cols/2)+j)] = 
	 	(int)(((*fp-mn)*32000.)/(mx-mn));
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

	/* do the zoom */
	fprintf(stdout,"\nDoing the zoom from %lfx%lf to %lfx%lf resolution \n",
	  xdimin,ydimin,xdimout,ydimout);
	expand(xdimin,xdimout,ydimin,ydimout,&outdata,indata);

	/* really make sure that there are no zeros (for ged)*/
	if(strcmp(type,"ged")==0 ){
	  for(sp=outdata,i=0;i<256*256;sp++,i++) {
	    if(*sp < 1024) *sp = 1024;
	  }
	}

	/* write the output file */
	if((fpo=fopen(ofile,"w"))==NULL){
	  fprintf(stderr,"Error opening output file %s, bye\n",ofile);
	  exit(-1);
	}

        fwrite(outdata, sizeof(short), 256 * 256, fpo);
	fclose(fpo);
}

expand(resx_in,resx_out,resy_in,resy_out,data_out,data_in)
double	resx_in,resx_out;
double	resy_in,resy_out;
short   data_in[256][256],**data_out;
{
        int     i,j,a0,a1,a2,a3;
	float	fx,fy,nx,ny,ox,oy,inten;

	*data_out = (short *) calloc(256*256,sizeof(short));

        for (i = 0; i < 256; i++){
	  ny = (i-128)*resy_out;
	  oy = ny/resy_in+128;
	  fy = oy - (int)(oy);
          for (j = 0; j < 256; j++) {
	    nx = (j-128)*resx_out;
	    ox = nx/resx_in+128;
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
