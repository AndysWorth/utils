/*********************************************************/
/**	vim2math.c					**/
/** prints a vim (or other) in a form that mathmatica	**/
/**  can use: {{v11, v12, ...},{v21, v22, ...},...}	**/
/**							**/
/**	-i file		input image file		**/
/**	-n name		name of variable = {{...	**/
/**							**/
/**	-z num		do it for this z dimension	**/
/**	-l num		max # of #s to print in 1 line	**/
/**	-F fstring	format to print float #s with	**/
/**							**/
/*********************************************************/

/*.........................................................
usage:

% vim2math -i mypicture.vim -n datalist > data.math
% math
...
In[1]:= << data.math ;
In[2]:= ListContourPlot[datalist]
In[2]:= ListDensityPlot[datalist]
In[2]:= ListPlot3D[datalist]
In[3]:= Display["!psfix > data.ps",%2]
% lpr data.ps
.........................................................*/

#include "maineye.h"

#define MAXPRLINE 5
int max_per_line, z;
char formatstr[20];
char var_name[40];

main(argc,argv)
int argc;
char **argv;
{
  image_type *img1;
  int intval();
  char *stringval();
  float floatval();

  img1 = read_img(stringval("-i",argc,argv));

  /**** process image ****/
  process_img(img1,argc,argv);

  if(is_arg("-d",argc,argv)) display_img( img1);

  z=0;
  if(is_arg("-z",argc,argv)) z = intval("-z",argc,argv);

  max_per_line = MAXPRLINE;
  if(is_arg("-l",argc,argv)) max_per_line = intval("-l",argc,argv);

  strcpy(formatstr,"4.2");
  if(is_arg("-F",argc,argv)) strcpy(formatstr,stringval("-F",argc,argv));

  strcpy(var_name,"pic");
  if(is_arg("-n",argc,argv)) strcpy(var_name,stringval("-n",argc,argv));

  fprintf(stderr,"Using variable name: %s\n",var_name);

  /**** print the image ****/
  printmath(img1);

}

/*************************************************************************/
/**	printmath							**/
/*************************************************************************/
printmath(img1)
image_type *img1;
{
  int x,y,xsize,ysize,zsize,num_printed;

  char fmtstr[20];
  
  /**** initialize ****/
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  sprintf(fmtstr,"%%%sf",formatstr);
  
  printf("%s = {\n",var_name);

  /**** if not byte then read from data ****/
  if(img1->type == IMAGE || img1->type == FILTER){
    for(y=ysize-1;y>=0;y--){
      printf("{");
      num_printed=0;
      for(x=0;x<xsize;x++){
	  printf(fmtstr,AREF3(img1->data,z,y,x,ysize,xsize));
	  if(x<xsize-1) printf(", ");
	  num_printed++;
	  if(num_printed>=max_per_line) {
	    printf("\n");
            num_printed=0;
	    } /* if lots printed */
        } /* for x */
      if(y>0) printf("},\n");
      else printf("}");
      } /* for y */
    
  /**** else read from byte ****/
  }else if(img1->type == BYTE){
    for(y=ysize-1;y>=0;y--){
      printf("{");
      num_printed=0;
      for(x=0;x<xsize;x++){
	  printf("%d",AREF3(img1->byte,z,y,x,ysize,xsize));
	  if(x<xsize-1) printf(", ");
	  num_printed++;
	  if(num_printed>=max_per_line) {
	    printf("\n");
            num_printed=0;
	    } /* if lots printed */
        } /* for x */
      if(y<ysize-1) printf("},\n");
      else printf("}");
      } /* for y */
  }  
  printf("}\n");
}  
