#include <stdio.h>
#include <math.h>
#define BIGNUM 32767.0		/** for rand()				**/
#define SMALLNUM 0.001		/** insignificant filter value		**/
#define MAPOFFSET 0		/** color map offset			**/
#define PI	3.1415928
#define HIVAL 255
#define LOVAL 0
#define TRUE 1
#define FALSE 0
#define EPS 0.0000001
#define FAS(A,B) fargset("-A",&A,B,argc,argv)
#define DAS(A,B) dargset("-A",&A,(double) B,argc,argv)
#define IAS(A,B) iargset("-A",&A,B,argc,argv)

/*************************************************************************/
/** the macro AREF references the element (Y,X) in an			**/
/** array, so AREF(array,y,x,xsize) == array[y][x].			**/
/**									**/
/** The macro AREF3 references a 3 dimensional array, 			**/
/** so AREF3(array,z,y,x,ysize,xsize) == array[z][y][x].		**/
/*************************************************************************/
#define AREF(A,Y,X,XSIZE) *((A)+(XSIZE)*(Y)+(X)) 
#define AREF3(A,Z,Y,X,YSIZE,XSIZE) *((A)+(Z)*(XSIZE)*(YSIZE)+(XSIZE)*(Y)+(X)) 

/*************************************************************************/
/** the macro INBOUNDS checks the values  of X,Y,Z to ensure that they	**/
/** are  within the bounds  0,0,0 and xsize,ysize,zsize.   This  macro	**/
/** assumes that the variables xsize,  ysize  and zsize are defined in	**/
/** the code using it.							**/
/*************************************************************************/
#define INBOUNDS(X,Y,Z) ((X)>=0) && ((X)<xsize) &&			\
  			((Y)>=0) && ((Y)<ysize) &&			\
			((Z)>=0) && ((Z)<zsize)

/*************************************************************************/
/** image and filter data structure					**/
/*************************************************************************/
#define IMAGE	1  // floating point (uses *data below)
#define FILTER	2  // floating point (uses *data below)
#define BYTE	3  // 1 byte int (uses *byte below)
#define BRAIN	10  /* MGH-CMA MR Image = 256*256*16 (.img) */
#define SSHORT	11  /* signed short (.bshort) */
  /* BRAIN is not equivilent to a BYTE file but this pointer is stored in
     the "byte" field below */
#define VECTOR	4
typedef struct {
  char filename[80];
  char comment[80];
  int type;
  int xsize;
  int ysize;
  int zsize;
  float *data;
  unsigned char *byte;
  float maxval,minval;
} image_type;

image_type *read_img(),*make_img(),*appendpic(),*append_img();




