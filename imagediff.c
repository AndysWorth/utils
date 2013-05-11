#include "maineye.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

extern char *stringval();

void usage() { fprintf(stderr,"\
									\n\
Usage: imagediff {args in any order}					\n\
									\n\
	- compares two images.                                  	\n\
									\n\
Required arguments:							\n\
									\n\
-i1 imagename 	input image						\n\
-i2 imagename	input image						\n\
- o imagename	output image						\n\
									\n\
Optional arguments:							\n\
									\n\
-save1          output image will have img1's value if not different    \n\
		 (this is the default)					\n\
-save2          output image will have img2's value if not different    \n\
-lfname labelfile text file giving names for voxel values		\n\
                 (if present, a csv file will be sved)			\n\
-ofname outputFileName name of .csv output file				\n\
                 (-lfname must be given also)				\n\
									\n\
The labelfile must look like this:					\n\
#No. Label Name:                            R   G   B   A		\n\
									\n\
0   Unknown                                 0   0   0   0		\n\
1   Left-Cerebral-Exterior                  70  130 180 0		\n\
2   Left-Cerebral-White-Matter              245 245 245 0		\n\
3   Left-Cerebral-Cortex                    205 62  78  0		\n\
...									\n\
									\n");
 exit(2); } /* usage */

main(argc,argv)
int argc;
char **argv;
{
  image_type *img1,*img2;
  char *labelFileName, *outputFileName;

  if ( (argc <= 7) || (argc > 12) ) {
    printf("ERROR imagediff: argc = %d expecting 7-9\n",argc);
    usage();
    exit(-1);
    }
  else {
    img1 = read_img(stringval("-i1",argc,argv));
    img2 = read_img(stringval("-i2",argc,argv));
    if(is_arg("-lfname",argc,argv)) 
      labelFileName = (char *)strdup(stringval("-lfname",argc,argv));
    else
      labelFileName = 0;
    if(is_arg("-ofname",argc,argv)) 
      outputFileName = strdup(stringval("-ofname",argc,argv));
    else
      outputFileName = 0;
  
    /**** process ONLY IMAGE 1 as required ****/
    //process_img(img1,argc,argv);

    do_it(img1,img2,labelFileName,outputFileName);

    /**** write output ****/
    if(is_arg("-o",argc,argv)) {
      if(is_arg("-save1",argc,argv)) {
        sprintf(img1->filename,"%s",stringval("-o",argc,argv));
        write_img(img1);
        }
      else if(is_arg("-save2",argc,argv)) {
        sprintf(img2->filename,"%s",stringval("-o",argc,argv));
        write_img(img2);
        }
      else {
        sprintf(img1->filename,"%s",stringval("-o",argc,argv));
        write_img(img1);
        }
      } // if
    } /* else */
}

/*********************************************************

  do_it

 *********************************************************/
do_it(img1,img2,labelFileName,outputFileName)
image_type *img1,*img2;
char *labelFileName,*outputFileName;
{

  register int x,y,z;
  int xsize,ysize,zsize;
  unsigned short v1,v2;
  unsigned short *tmp1ShortPtr;
  unsigned short *tmp2ShortPtr;
  unsigned short *endShortPtr;

  /**** initialize ****/
  if(img1==NULL){printf("ERROR imagediff: img1=NULL\n"); exit(1);}
  if(img2==NULL){printf("ERROR imagediff: img2=NULL\n"); exit(1);}
  xsize = img1->xsize;
  ysize = img1->ysize;
  zsize = img1->zsize;

  /**** check parameters ****/
  if(img2->xsize != xsize ||
     img2->ysize != ysize ||
     img2->zsize != zsize ){
        printf("ERROR imagediff: %s %s size mismatch\n",
                                img1->filename,img2->filename);
  exit(1);
  }

  // ------------------------------------------------------------
  // save .csv file with voxel counts and names
  if(outputFileName != 0) {

    //printf("IN imagediff: starting count\n");

    // ----------------------------------------------------------
    // Count occurance of voxel values, overlap statistics
    long all1Labels[65536];
    long all2Labels[65536];
    long sameLabel[65536];
    char* allNames[65536];
    int ii;
    for (ii=0; ii<65536; ii++) {
      all1Labels[ii] = 0;
      all2Labels[ii] = 0;
      sameLabel[ii]  = 0;
      allNames[ii]   = 0;
    } // for ii

    //printf("IN imagediff: doing count\n");

    unsigned short *s1Ptr = (unsigned short *)img1->byte;
    unsigned short *endPtr = s1Ptr + xsize*ysize*zsize;
    unsigned short *s2Ptr = (unsigned short *)img2->byte;
    while (s1Ptr < endPtr) {
      all1Labels[*s1Ptr]++;
      all2Labels[*s2Ptr]++;
      if(*s1Ptr == *s2Ptr) {
        sameLabel[*s1Ptr]++;
      }
      s1Ptr++;
      s2Ptr++;
    } // while

    //printf("IN imagediff: done with main count loop\n");

    // If label file was given, open it
    FILE * lf;
    if(labelFileName != 0) {
      //printf("IN imagediff: label file Name is not zero, it is\n%s\n",
      //labelFileName);
      if(!(lf = fopen(labelFileName, "rb"))) {
        (void)fprintf(stderr,"ERROR reading file \"%s\"\n%s\n",
                        labelFileName,strerror(errno));
        exit(-1);
      } // if error
      char line[80];
      int lineNum=0;
      //printf("IN imagediff: reading lines\n");
      while(fgets(line, 80, lf) != NULL) {
        int val;
        char roiname[80];
	if (lineNum>3) { // skip lines 0 and 1
	  int numAssigned;
          //printf("IN imagediff: going to read line %d\n",lineNum);
          numAssigned = sscanf(line, "%d %s", &val,roiname);
          //printf("IN imagediff: got val %d roiname %s\n",val,roiname);
          allNames[val] = strdup(roiname);
          //printf("IN imagediff: read line %d, assinged %d, val %d, roiname %s\n",
	   //     lineNum,numAssigned,val,roiname);
	  }
        lineNum++;
      } // while
      //printf("IN imagediff: done reading lines\n");
      fclose(lf);
      //printf("IN imagediff: done closing\n");
    } // if label file given

    //printf("IN imagediff: opening output file for count\n");

    // Open output file 
    FILE * of;
    if(!(of = fopen(outputFileName, "w"))) {
      (void)fprintf(stderr,"ERROR opening output file \"%s\"\n%s\n",
                        outputFileName,strerror(errno));
      exit(-1);
    } // if error

    fprintf(of,"ROI name,vox#,a=# in %s,b=# in %s,a-b,(a-b)/a,# a=b,Dice's\n", img1->filename, 
                                             img2->filename);
    int cvsline=2;
    for(ii=0; ii<65536; ii++) {
      if(allNames[ii]!=0) { // if there is a name
        if( (all1Labels[ii]!=0) || (all2Labels[ii]!=0)) {
          fprintf(of,"%s,%d,%ld,%ld,=C%d-D%d,=E%d/C%d,%ld,=2*G%d/(C%d+D%d)\n",
	            allNames[ii],ii,
	            all1Labels[ii],all2Labels[ii],
	            cvsline,cvsline,cvsline,cvsline,
		    sameLabel[ii], cvsline,cvsline,cvsline);
	cvsline++;
        }  // if at least 1 number is non-zero
	//else
        //  printf("ERROR #!=0: %s, %ld, %ld\n",allNames[ii],
	//                              all1Labels[ii],all2Labels[ii]);
      } // if there is a name
      else { // no name, check for #s without name
        if( (all1Labels[ii]!=0) || (all2Labels[ii]!=0))
          printf("ERROR no name: %s, %ld, %ld\n",allNames[ii],
	                              all1Labels[ii],all2Labels[ii]);
      } // else no name
    } // for ii

    fclose(of);

  } // if saving output csv file

  // ------------------------------------------------------------
  // zero out any voxel that is the same
  tmp1ShortPtr = (unsigned short *)img1->byte;
  endShortPtr = tmp1ShortPtr + xsize*ysize*zsize;
  tmp2ShortPtr = (unsigned short *)img2->byte;
  while (tmp1ShortPtr < endShortPtr) {
    v1 = *tmp1ShortPtr;
    v2 = *tmp2ShortPtr;
    if (v1 == v2) {
      *tmp1ShortPtr = 0;
      *tmp2ShortPtr = 0;
    } // if
    tmp1ShortPtr++;
    tmp2ShortPtr++;
  } // while

    //printf("IN imagediff: done doing it\n");

} // do_it
