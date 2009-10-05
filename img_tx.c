/* img_tx.c		DNK CMA/MAP  6/16/90

	Performs user selectable x and y spatial translation of image data 

*/
# include <stdio.h>
# include <ctype.h>
# include <strings.h>

main(argc,argv)
int	argc;
char **argv;
{
	FILE 	*fpi,*fpo;
	int	i,j,k,n,rval,xtx,ytx,rows,cols; 
	short	indata[256][256],*outdata,*sp,sbkg;
	double	zdimin,xdimin,ydimin;
	double	zdimout,xdimout,ydimout;
	char	type[5],ifile[100],ofile[100],dir[15];
	float	*infdata,*outfdata,*fp,fbkg;

	fbkg = 0.;
	sbkg = nint(fbkg);

	/* check usage and parse command line */
        if (argc != 5) { 
	  fprintf(stderr,"Usage: img_tx img_type dir input_file output_file \n");
	  exit(-1);
	}
	strcpy(type,argv[1]); 
	strcpy(dir,argv[2]); 
	sprintf(ifile,"/data/%s/%s.%s",dir,argv[3],type);
	if(strcmp(type,"flt")==0) sprintf(ofile,"/data/%s/%s.flt",dir,argv[4]);
	else sprintf(ofile,"/data/%s/%s.img",dir,argv[4]);

        for(i=0;i<256;i++){
          for(j=0;j<256;j++){
            indata[i][j] = sbkg;
          }
        }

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
          infdata = (float *)malloc(rows*cols*sizeof(float));
          outfdata = (float *)calloc(rows*cols,sizeof(float));
	  for(fp=outfdata,i=0;i<256*256;fp++,i++) {
	    *fp = fbkg;
	  }
	  rval = fread(infdata,sizeof(float),rows*cols,fpi);
	}
	else { 
	  fprintf(stdout,"Invalid type %s, must be img, flt or ged, bye.\n",type);
	  exit(-1);
	}
	fclose(fpi);

	/* get translation amounts */
	fprintf(stdout,"Enter the desired X translation: \n");
	scanf("%d",&xtx);
	fprintf(stdout,"\nEnter the desired Y translation: \n");
	scanf("%d",&ytx);
	
	/* do the translation */
	fprintf(stdout,"\nDoing the translation with delta x = %d and delta y = %d\n",xtx,ytx);
	if(strcmp(type,"flt")==0){
	  for(fp=infdata,i=0;i<rows;i++){
	    for(j=0;j<cols;j++,fp++){
	      if(j+xtx < cols && j+xtx > 0) {
		*(outfdata+((i+ytx)*cols)+j+xtx) =*fp; 
	      }
	    }
	  }
	}
	else expand(xtx,ytx,&outdata,indata);

#ifdef NOTDEF
	/* really make sure that there are no zeros (for ged)*/
	/*if(strcmp(dir,"ged")==0 ){*/
	  for(sp=outdata,i=0;i<256*256;sp++,i++) {
	    /*if(*sp < 1024) *sp = 1024;*/
	    if(*sp < 1024) *sp = sbkg;
	  }
	/*}*/
#endif NOTDEF

	/* write the output file */
	if((fpo=fopen(ofile,"w"))==NULL){
	  fprintf(stderr,"Error opening output file %s, bye\n",ofile);
	  exit(-1);
	}
	if(strcmp(type,"flt")==0){
	  rewind(fpo);
          rval = fwrite(&rows, sizeof(int), 1, fpo);
          fseek(fpo, 128, 0);
          fwrite(&cols, sizeof(int), 1, fpo);
          fseek(fpo, 512, 0);
          rval = fwrite(outfdata, sizeof(float), rows*cols, fpo);
	}
	else{
        fwrite(outdata, sizeof(short), 256 * 256, fpo);
	}
	fclose(fpo);
}

expand(xtx,ytx,data_out,data_in)
int	xtx,ytx;
short   data_in[256][256],**data_out;
{
        int     i,j,a0,a1,a2,a3;
	int	nx,ny;
	short	inten;

	*data_out = (short *) calloc(256*256,sizeof(short));

        for (i=0;i<256;i++){
          for (j=0;j<256;j++){
	    *(*data_out+(j)+(i)*256) = 9457;
	  }
	}


        for (i=0;i<256;i++){
	  ny = i-ytx;
          for (j=0;j<256;j++){
	    nx = j-xtx;
	  
	    /* range check */
	    if((nx < 0) || (nx > 255) || 
	       (ny < 0) || (ny > 255)) { /* out of range */ 
	      inten=0;
	    }
	    else {
	      inten =data_in[ny][nx];
	    }
	    *(*data_out+(j)+(i)*256) = inten;
          }
	}
}
