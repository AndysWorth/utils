/*********************************************************
                                           September, 2009

   fixContourFiles - read in a contour file and two label
    files and some shift arguments and print out a list of
    contour values and label names.  This was written to 
    change contour files by substituting the label numbers
    found in the given label files because the label files
    changed and because NVM changed in the number of bits
    that the contour numbers were shifted.
    						
 *********************************************************/
#include "maineye.h"
#include <stdlib.h>
#include <string.h>

#define SOMESIZE 200
#define	START     1
#define	THENAME   2
#define	THENUMBER 3

typedef struct {
  char name[80];
  int number;
} label_type;

void usage()
{
  fprintf(stderr,"\n");
  fprintf(stderr,"Usage: fixContourFiles  -i fname.buchar \n"
                 "           -rshiftby int -lshiftby int \n"
                 "           -l1 labelFile1.xml -l2 labelFile2.xml \n");
  fprintf(stderr,"\nwhere: \n"
                 "  -i fname.buchar     : the contour file \n"
                 "  -rshiftby int       : the shift for the orig contour file\n"
                 "  -lshiftby int       : the shift for the new contour file\n"
                 "  -l1 labelFile1.xml  : the original label file\n"
		 "  -l2 labelFile2.xml  : the new label file\n");
  fprintf(stderr,"\n");
  exit(-1);
}

/*------------------------------------------------------------------*/
main(argc,argv)
int argc;
char **argv;
{
  image_type *img;
  int intval();
  char *stringval();
  float floatval();
  unsigned short * count;
  register int x,y,z,xsize,ysize,zsize;
  unsigned short newVal,oldVal;
  unsigned short * ucPtr;
  int ii, jj, kk;
  int rshifted, lshifted, rshiftby, lshiftby;
  label_type label1[SOMESIZE], label2[SOMESIZE];
  FILE *fp;
  int lookingFor;
  char * bPtr, *ePtr;
  char line[SOMESIZE];
  int numL1,numL2;
  char fname[256];
  int final;

  if (argc == 0) {
    usage();
  }
  if(!is_arg("-i",argc,argv)) {
    fprintf(stderr,"\nERROR fixContourFiles() "
                   "missing contour file argyment '-i'\n");
    usage();
  }

  /**** check the image ****/
  img = read_img(stringval("-i",argc,argv));

  if(img==NULL){fprintf(stderr,"ERROR addk_img: img=NULL\n"); exit(1);}

  if(img->type != BRAIN) {
    fprintf(stderr,"fixContourFiles() can't do anything but SHORTs so far\n");
    exit(1);
    }

  // read label files
  if(is_arg("-l1",argc,argv)) {
    strcpy(fname,stringval("-l1",argc,argv));
    fp = fopen(fname,"r");
    if (fp) { // then file was read OK
      lookingFor = START;
      numL1=0;
      while(fgets(line, SOMESIZE, fp) != NULL) {
        switch (lookingFor) {
	  case START:
            if (strstr(line,"<Label>")) {
              lookingFor = THENAME;
	    } //found the beginning of a label
	    break;
	  case THENAME:
	    bPtr = strchr(line,'>');
	    bPtr++;
	    ePtr = strrchr(line,'<');
	    *ePtr = 0; // end string
	    strncpy (label1[numL1].name,bPtr,80);
            lookingFor = THENUMBER;
	    break;
	  case THENUMBER:
            sscanf (line, " <Number>%d</Number> ", &(label1[numL1].number));
	    printf("Found '%s' %d\n", 
	           label1[numL1].name,
	           label1[numL1].number);
	    numL1++;
            lookingFor = START;
	    break;
	  default:
            fprintf(stderr,"fixContourFiles() what is this 'lookingFor'?\n");
            exit(1);
	    break;
	} // switch
      } // while
    printf("Found %d labels in %s\n",numL1,fname);
    } // if file opned
    else {
      fprintf(stderr,"readValueMap() can't open L1 file.\n"); 
      exit(1);
    } // file error
  } // reading label file 1

  // read label files
  if(is_arg("-l2",argc,argv)) {
    strcpy(fname,stringval("-l2",argc,argv));
    fp = fopen(fname,"r");
    if (fp) { // then file was read OK
      lookingFor = START;
      numL2=0;
      while(fgets(line, SOMESIZE, fp) != NULL) {
        switch (lookingFor) {
	  case START:
            if (strstr(line,"<Label>")) {
              lookingFor = THENAME;
	    } //found the beginning of a label
	    break;
	  case THENAME:
	    bPtr = strchr(line,'>');
	    bPtr++;
	    ePtr = strrchr(line,'<');
	    *ePtr = 0; // end string
	    strncpy (label2[numL2].name,bPtr,80);
            lookingFor = THENUMBER;
	    break;
	  case THENUMBER:
            sscanf (line, " <Number>%d</Number> ", &(label2[numL2].number));
	    printf("Found '%s' %d\n", 
	           label2[numL2].name,
	           label2[numL2].number);
	    numL2++;
            lookingFor = START;
	    break;
	  default:
            fprintf(stderr,"fixContourFiles() what is this 'lookingFor'?\n");
            exit(1);
	    break;
	} // switch
      } // while
    printf("Found %d labels in %s\n",numL2,fname);
    } // if file opned
    else {
      fprintf(stderr,"readValueMap() can't open L2 file.\n"); 
      exit(1);
    } // file error
  } // reading label file 2


  // get a cleared count to start
  count = calloc (sizeof(unsigned short), 65536);
  if (!count) {
    fprintf(stderr,"readValueMap() can't get memory.\n");
    exit(1);
  } // if mem error

  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;

  // count each value
  ucPtr = (unsigned short *)img->byte;
  for(z=0;z<zsize;z++){
    for(y=0;y<ysize;y++){
      for(x=0;x<xsize;x++){
        oldVal = AREF3(ucPtr,z,y,x,ysize,xsize);
        count[oldVal]++;
      } /* x */
    } /* y */
  } /* z */

  if(!is_arg("-rshiftby",argc,argv)) {
    fprintf(stderr,"readValueMap() -rshiftby is required.\n");
  } // error
  if(!is_arg("-lshiftby",argc,argv)) {
    fprintf(stderr,"readValueMap() -lshiftby is required.\n");
  } // error

  final=0;
  if(is_arg("-final",argc,argv))
    final=1;

  rshiftby = intval("-rshiftby",argc,argv);
  lshiftby = intval("-lshiftby",argc,argv);
  printf("\n");
  printf("\n");
  printf("Shifting right by %d, left by %d\n",
         rshiftby, lshiftby);
  printf(" orig  count   >>           name          new    << \n");
  printf("----- ------- ----- -------------------- ----- -----\n");
  for (ii=0; ii<65536; ii++) {
    if (count[ii] != 0) {
      //printf("%5d\n",ii);
      rshifted = ii >> rshiftby;
      for (jj=0; jj<numL1; jj++) {
	if(label1[jj].number == rshifted)
	  break;
      } // for jj
      for (kk=0; kk<numL2; kk++) {
	if(strcmp(label1[jj].name,label2[kk].name)==0)
	  break;
      } // for kk
      lshifted = label2[kk].number << lshiftby;
      if(final)
        printf("%5d %5d\n", ii, lshifted);
      else
        printf("%5d (%5d) %5d %20s %5d %5d\n",ii,count[ii],rshifted,
                        label1[jj].name, label2[kk].number,lshifted);
    }
  } // for ii

} // main()

