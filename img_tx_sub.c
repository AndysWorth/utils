/* img_tx_sub.c		DNK CMA/MAP  2/5/93

	Subroutine to Perform user selectable x and y spatial 
translation of image data 

int rows    number of rows in the image
int cols    number of columns in the image
short *in   pointer to rows x cols short in the image
short *out  pointer to rows x cols short - output

*/

int translate_short(int rows, int cols, short *in, short *out, int x, int y)
{
	int	i,j,k,ny,nx;
	short	*i1,*o1,inten;

	i1 = in;
	o1 = out;

	/* do the translation */

        for (i=0;i<rows;i++){
          for (j=0;j<cols;j++){
 	    nx = j-x;
	    ny = i-y;
	  
	    /* range check */
	    if((nx < 0) || (nx > cols-1) || 
	       (ny < 0) || (ny > rows-1)) { /* out of range */ 
	      inten=0;
	    }
	    else {
	      inten = *(i1+nx+ny*cols);
	    }
	    *(out+(j)+(i)*cols) = inten;
          }
	}

	return(0);
}

int contour_short(int rows, int cols, short *in, short *out, int cval)
{
	int	i,j,k;
	short	*i1,*o1;

	i1 = in;
	o1 = out;

	/* output array must be pre zeroed */
	for(o1=out,i=0;i<rows*cols;i++,o1++) *o1 = 0;
	o1 = out;

	/* do the contour */
        for (i=0;i<rows-1;i++){
          for (j=0;j<cols-1;j++,i1++,o1++){
	    if(*i1 == cval) *o1 = 1;

	    else if (*i1 < cval){
	      if(*(i1+1) > cval ){
	        if(fabs((double)(*i1-cval)) < fabs((double)(*(i1+1)-cval))){
	         *o1 = 1;
	        }
	        else *(o1+1) = 1;
	      }
	      if (*(i1+cols) > cval){
	        if(fabs((double)(*i1-cval)) < fabs((double)(*(i1+cols)-cval))){
	          *o1 = 1;
	        }
	        else *(o1+cols) = 1;
	      }
	    }

	    else{	/* *i1 > cval,by definition */
	      if(*(i1+1) < cval ){
	        if(fabs((double)(*i1-cval)) < fabs((double)(*(i1+1)-cval))){
	          *o1 = 1;
	        }
	        else *(o1+1) = 1;
	      }
	      if (*(i1+cols) < cval){
	        if(fabs((double)(*i1-cval)) < fabs((double)(*(i1+cols)-cval))){
	          *o1 = 1;
	        }
	        else *(o1+cols) = 1;
	      }
	    }
	  }
	}

	return(0);
}
