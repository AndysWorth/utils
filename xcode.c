
#include "maineye.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
#include <stdlib.h>

#define FONT	"fixed"
#define NCOLORS 256

/**** hints structure- tells window manager how to handle window ****/
XWMHints	xwmh = {
    (InputHint|StateHint),	/* flags */
    False,			/* input */
    NormalState,		/* initial_state */
    0,				/* icon pixmap */
    0,				/* icon window */
    0, 0,			/* icon location */
    0,				/* icon mask */
    0,				/* Window group */
};

/**** global variables ****/
Display    *display;		/* X server connection */
Window      win;		/* Window ID */
GC          g_context;		/* graphics context to draw with */
Colormap cmap;			/* color map structure */
XColor color[NCOLORS];		/* color map values */
XImage *ximg;

/*********************************************************/
/**	display image					**/
/** displays the image in the graphics window		**/
/*********************************************************/
display_img(img)
image_type *img;
{

  /**** image variables ****/
  int x,y,z,xsize,ysize,zsize,winxsize;
  int winxorg,winyorg,iwin,i;

  /**** special x variables ****/
  XEvent      event;		/* Event received */
  unsigned long eventmask;
  
  /**** initialize image variables ****/
  if(img==NULL){printf("ERROR display: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  winxsize = xsize*zsize;
  if(winxsize > 1024) winxsize = 1024;

  /**** fork new process ****/
  if(fork() == 0){

    /**** initialize x window ****/
    init_pixwin(winxsize, ysize, img->filename, NULL);

    /**** make window sensitive selected events ****/
    eventmask = ExposureMask | PointerMotionMask | ButtonPressMask;
    XSelectInput(display, win, eventmask);

    /**** draw image in window ****/
    draw_image(img);

    /**** window main loop ****/
    while (1) {

      /**** get next event ****/
      XNextEvent(display, &event);

      /**** if expose, repaint window ****/
      if (event.type == Expose && event.xexpose.count == 0) {
        XPutImage(display, win, g_context, ximg, 0, 0, 0, 0, winxsize, ysize);
      }

      /**** if right mouse, kill window ****/
      else if(event.type ==  ButtonPress && event.xbutton.button == Button3){
	goto quit;
      }

    }
  quit:;
  }
}

/*********************************************************/
/**	xdisplay image					**/
/** displays the image in the graphics window on	**/
/** and on specified display				**/
/*********************************************************/
xdisplay_img(img,display_name)
image_type *img;
char display_name[];
{

  /**** image variables ****/
  int x,y,z,xsize,ysize,zsize,winxsize;
  int winxorg,winyorg,iwin,i,textcount;
  char text[10];
  float scale;

  /**** special x variables ****/
  XEvent      event;		/* Event received */
  unsigned long eventmask;
  
  /**** initialize image variables ****/
  if(img==NULL){printf("ERROR display: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  winxsize = xsize*zsize;
  winxorg = winyorg = -1;
  scale = (img->maxval-img->minval)/255.0;

  /**** fork new process ****/
  if(fork() == 0){

    /**** initialize x window ****/
    init_pixwin(winxsize,ysize,winxorg,winyorg,img->filename,display_name);

    /**** make window sensitive selected events ****/
    eventmask = ExposureMask|PointerMotionMask|ButtonPressMask|KeyPressMask ;
    XSelectInput(display, win, eventmask);

    /**** draw image in window ****/
    draw_image(img);

    /**** window main loop ****/
    while (1) {

      /**** get next event ****/
      XNextEvent(display, &event);

      switch(event.type){

      /**** repaint window on exposure event ****/
      case Expose:
	if(event.xexpose.count == 0)
	  XPutImage(display,win,g_context,ximg,0,0,0,0,winxsize,ysize);
	break;

      case ButtonPress:
	
	/**** if left mouse, print pixval ****/
	if(event.xbutton.button == Button1){
	  x = event.xbutton.x%xsize;
	  y = event.xbutton.y;
	  z = event.xbutton.x/xsize;
	  if(zsize == 1){
	    if(img->type == BYTE){
	      printf("\n(%3d,%3d) = %d",x,y,
		     AREF3(img->byte,z,y,x,ysize,xsize));
	    }else if(img->type == IMAGE || img->type == FILTER){
	      printf("\n(%3d,%3d) = %f (%3d)",x,y,
		AREF3(img->data,z,y,x,ysize,xsize)*scale+img->minval,
		(int)AREF3(img->data,z,y,x,ysize,xsize));
	    }
	  }else{
	    if(img->type == BYTE){
	      printf("\n(%3d,%3d,%3d) = %d",x,y,z,
		     AREF3(img->byte,z,y,x,ysize,xsize));
	    }else if(img->type == IMAGE || img->type == FILTER){
	      printf("\n(%3d,%3d,%3d) = %f (%3d)",x,y,z,
		     AREF3(img->data,z,y,x,ysize,xsize)*scale+img->minval,
		     (int)AREF3(img->data,z,y,x,ysize,xsize));
	    }
	  }
	  
	  /**** if right mouse, kill window ****/
	}else if(event.xbutton.button == Button3)
	  exit(0);
	break;
	
      case KeyPress:
        textcount = XLookupString(&event, text, 10, 0, 0);
	if(textcount==1){
	  if(text[0] == 'c') check_img(img,"xdisplay");
	  if(text[0] == 'h') histo_img(img);
	}
        break;

      }
    }

  quit:;
  }
}

/*********************************************************/
/**	xdisplayat image				**/
/** displays the image in the graphics window on	**/
/** and on specified display				**/
/*********************************************************/
xdisplayat_img(img,display_name,winxorg,winyorg)
image_type *img;
char display_name[];
int winxorg,winyorg;
{

  /**** image variables ****/
  int x,y,z,xsize,ysize,zsize,winxsize;
  int iwin,i,textcount;
  char text[10];

  /**** special x variables ****/
  XEvent      event;		/* Event received */
  unsigned long eventmask;
  
  /**** initialize image variables ****/
  if(img==NULL){printf("ERROR display: img=NULL\n"); exit(1);}
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  winxsize = xsize*zsize;
  if(winxsize > 1024) winxsize = 1024;

  /**** fork new process ****/
  if(fork() == 0){

    /**** initialize x window ****/
    init_pixwin(winxsize,ysize,winxorg,winyorg,img->filename,display_name);

    /**** make window sensitive selected events ****/
    eventmask = ExposureMask | PointerMotionMask | ButtonPressMask;
    XSelectInput(display, win, eventmask);

    /**** draw image in window ****/
    draw_image(img);

    /**** window main loop ****/
    while (1) {

      /**** get next event ****/
      XNextEvent(display, &event);

      switch(event.type){

      /**** repaint window on exposure event ****/
      case Expose:
	if(event.xexpose.count == 0)
	  XPutImage(display,win,g_context,ximg,0,0,0,0,winxsize,ysize);
	break;

      case ButtonPress:
	
	/**** if left mouse, print pixval ****/
	if(event.xbutton.button == Button1){
	  x = event.xbutton.x%xsize;
	  y = event.xbutton.y;
	  z = event.xbutton.x/xsize;
	  if(zsize == 1){
	    if(img->type == BYTE){
	      printf("\n(%3d,34d) = %d",x,y,
		     AREF3(img->byte,z,y,x,ysize,xsize));
	    }else if(img->type == IMAGE || img->type == FILTER){
	      printf("\n(%3d,%3d) = %f",x,y,
		     AREF3(img->data,z,y,x,ysize,xsize));
	    }
	  }else{
	    if(img->type == BYTE){
	      printf("\n(%3d,%3d,%3d) = %d",x,y,z,
		     AREF3(img->byte,z,y,x,ysize,xsize));
	    }else if(img->type == IMAGE || img->type == FILTER){
	      printf("\n(%3d,%3d,%3d) = %f",x,y,z,
		     AREF3(img->data,z,y,x,ysize,xsize));
	    }
	  }
	  
	  /**** if right mouse, kill window ****/
	}else if(event.xbutton.button == Button3)
	  exit(0);
	break;
	
      case KeyPress:
        textcount = XLookupString(&event, text, 10, 0, 0);
        if(textcount==1 && text[0] == 'c') check_img(img,"xdisplay");
        break;

      }
    }

  quit:;
  }
}

/*************************************************************************/
/**	init_pixwin							**/
/** initializes an x window						**/
/*************************************************************************/
init_pixwin(win_xsize,win_ysize,win_xorg,win_yorg,title,display_name)
int win_xsize,win_ysize,win_xorg,win_yorg;
char title[],display_name[];
{
  /**** local variables ****/
  XFontStruct *fontstruct;	/* Font descriptor */
  unsigned long fg, bg;		/* forground & background colors */
  unsigned long bw;		/* Border width */
  int depth;			/* #bits per pixel */
  unsigned int class;		/* InputOutput or inputOnly ... */
  Visual *visual;		/* struct defining window properties */
  unsigned long valuemask;	/* mask for attributes */
  XSetWindowAttributes attrib;	/* window attributes */
  XGCValues   gcv;		/* Struct for creating graphics context  */
  XSizeHints  xsh;		/* Size hints for window manager */
  char *geomSpec;		/* Window geometry string */
  int screen;			/* screen number */
  Status status;		/* return status for various calls */
  char dname[80];		/* name of display */

  /**** color map local variables ****/
  Bool contig;			/* flag for XAllocColorCells */
  unsigned long planemask[1];	/* color map plane mask */
  unsigned int nplanes;		/* number of planes */
  unsigned long pixels[256];	/* map values of planes */

  /**** visuals variables ****/
  XVisualInfo vTemplate;	/* template of the visual we want */
  XVisualInfo *visualList;	/* list of XVisualInfo structs that match */
  long vinfo_mask;		/* mask of template elements to be matched */
  int visualsMatched;		/* number of visuals that match */
  XVisualInfo *vinfo;		/* visual info struct */

  /**** other variables ****/
  int i;
  
  /**** open display ****/
  display = XOpenDisplay(display_name);
  if (display == NULL) {
    fprintf(stderr, "ERROR init_xwin: can't open %s\n",
	    XDisplayName(display_name));
    exit(1);
  }
  screen = DefaultScreen(display);
  
  /**** load font ****/
  if ((fontstruct = XLoadQueryFont(display, FONT)) == NULL) {
    fprintf(stderr, "ERROR init_xwin: display %s doesn't know font %s\n",
	    DisplayString(display), FONT);
    exit(1);
  }
  
  /**** select window colors for border, background, foreground ****/
  bg = BlackPixel(display, screen);	/* background */
  fg = WhitePixel(display, screen);	/* forground  */
  bw = 1;				/* border width */
  depth = 8;				/* bits / pixel */
  
  /**** set window position and size hints ****/
  /****
  Note: xsh.flags PPosition means the  window manager always positions
  the window, whereas USPosition means user  specified xsh.x and xsh.y
  always position the window.
  ****/
  if(win_xorg < 0 || win_yorg < 0) xsh.flags = ( PPosition | PSize);
  else 				   xsh.flags = (USPosition | PSize);
  xsh.x = win_xorg;
  xsh.y = win_yorg;
  xsh.height = win_ysize;
  xsh.width  = win_xsize;
  
  /**** get a visual with required properties ****/
  vinfo = (XVisualInfo*)malloc(sizeof(XVisualInfo));
  status = XMatchVisualInfo(display, screen, depth, PseudoColor, vinfo);
  if (status == 0){
    printf("ERROR init_xwin: can't get 'visual' required properties\n");
    exit(1);
  }
  visual = vinfo->visual;

  /**** create color map using visual ****/
  cmap = XCreateColormap(display, RootWindow(display, screen),
			 visual, AllocAll);

  /**** create window ****/
  valuemask = CWBackPixel | CWBitGravity | CWColormap;
  attrib.background_pixel = BlackPixel(display,screen);
  attrib.bit_gravity = CenterGravity;
  attrib.colormap = cmap;
  win = XCreateWindow(display, RootWindow(display, screen),
		      xsh.x, xsh.y, xsh.width, xsh.height,
		      bw, vTemplate.depth, InputOutput, visual,
		      valuemask, &attrib);

  /**** set standard properties for window managers ****/
  XSetStandardProperties(display, win, title, title, None, 
			 NULL, None, &xsh);
  XSetWMHints(display, win, &xwmh);
  
  /**** load color map ****/
  for(i=0;i<NCOLORS;i++){
    color[i].flags = DoRed | DoGreen | DoBlue;
    color[i].pixel = (unsigned short)i;
    color[i].red =   (unsigned short)(i<<8);
    color[i].green = (unsigned short)(i<<8);
    color[i].blue =  (unsigned short)(i<<8);
  }
  XStoreColors(display, cmap, color, NCOLORS);

  /**** create the GC for text ****/
  gcv.font = fontstruct->fid;
  gcv.foreground = fg;
  gcv.background = bg;
  gcv.function = GXcopy;
  gcv.plane_mask = AllPlanes;
  g_context = XCreateGC(display,win,
	(GCFont|GCForeground|GCBackground|GCFunction|GCPlaneMask),&gcv);
  
  /**** map window to make it visible ****/
  XMapWindow(display, win);

  /**** create image for the window ****/
  ximg = XCreateImage(display, visual, 8, ZPixmap, 0, 
    (unsigned char *)malloc(win_xsize*win_ysize*sizeof(unsigned char)),
    win_xsize, win_ysize, 8, 0);
}

/*************************************************************************/
/**	draw_image							**/
/*************************************************************************/
draw_image(img)
image_type *img;
{
  int x,y,z,xsize,ysize,zsize;
  unsigned char *winptr;
  
  /**** initialize ****/
  xsize = img->xsize;
  ysize = img->ysize;
  zsize = img->zsize;
  winptr = (unsigned char *)ximg->data;
  
  /**** set graphics context function ****/
  XSetFunction(display,g_context,GXcopy);
  
  /**** if not byte then read from data ****/
  if(img->type == IMAGE || img->type == FILTER){
    for(y=0;y<ysize;y++){
      for(z=0;z<zsize;z++){
        for(x=0;x<xsize;x++){
	  *winptr++ = (unsigned char)AREF3(img->data,z,y,x,ysize,xsize);
	}
	*(winptr-1) = (unsigned char)0; /**** vertical bars ****/
      }
    }
    
  /**** else read from byte ****/
  }else if(img->type == BYTE){
    for(y=0;y<ysize;y++){
      for(z=0;z<zsize;z++){
        for(x=0;x<xsize;x++){
	  *winptr++ = (unsigned char)AREF3(img->byte,z,y,x,ysize,xsize);
	}
	*(winptr-1) = (unsigned char)0; /**** vertical bars ****/
      }
    }
  }      
}  

