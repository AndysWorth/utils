/****************************************************************/
/**  xrampscale                                                 **/
/** interactively scales the color map between two bounds      **/
/****************************************************************/

#include <stdio.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
#define CMS_SIZE  256
#define NCOLORS 256
#define FONT	"fixed"

/**** global variables ****/
Display    *display;		/* X server connection */
Window      win;		/* Window ID */
GC          g_context;		/* graphics context to draw with */
XImage *ximg;
Colormap cmap;			/* color map structure */
XColor color[NCOLORS];		/* color map values */
int lobound=0,hibound=255;

/*************************************************************************/
/**	xrampscale							**/
/*************************************************************************/
main(argc,argv)
int argc;
char *argv[];
{
  int xorg=0,yorg=0;
  int redgreen=0,blueyellow=0;
  XEvent event;
  unsigned long eventmask;
  char *disp_name,wintitle[80];


  /**** check for command line args ****/
  strcpy(wintitle,"xrampscale");
  disp_name = (char *)stringval("-d", argc, argv);
  if(is_arg("-xo",argc,argv)) xorg = intval("-xo",argc,argv);
  if(is_arg("-yo",argc,argv)) yorg = intval("-yo",argc,argv);
  if(!is_arg("-xo",argc,argv) && !is_arg("-yo",argc,argv)){
    xorg = yorg = (-1);
  }
  redgreen   = is_arg("-rg",argc,argv);
  if(redgreen) strcat(wintitle," red / green");
  blueyellow = is_arg("-by",argc,argv);
  if(blueyellow) strcat(wintitle," blue / yellow");    

  /**** initialize x window ****/
  init_pixwin(256,50,xorg,yorg,wintitle, disp_name);

  /**** make window sensitive selected events ****/
  eventmask = ExposureMask | PointerMotionMask | ButtonPressMask;
  XSelectInput(display, win, eventmask);
  
  /**** draw ramp in window ****/
  draw_ramp();

  /**** window main loop ****/
  if(fork()==0){
    while (1) {

      /**** get next event ****/
      XNextEvent(display, &event);

      /**** if exposed, repaint window ****/
      if(event.type == Expose && event.xexpose.count == 0) {
	handle_exposure_event(event);
      }

      /**** if mouse action, reset color map ****/
      else if(event.type ==  ButtonPress){
	if(redgreen){
	  if(event.xbutton.button == Button1)stretchrgmap(event,argc,argv);
	  if(event.xbutton.button == Button2)shiftrgmap(event,argc,argv);
	}else if(blueyellow){
	  if(event.xbutton.button == Button1)stretchbymap(event,argc,argv);
	  if(event.xbutton.button == Button2)shiftbymap(event,argc,argv);
	}else{
	  if(event.xbutton.button == Button1)stretchmap(event,argc,argv);
	  if(event.xbutton.button == Button2)shiftmap(event,argc,argv);
	}
      }

    }
  }
}


/*************************************************************************/
/**	shiftmap							**/
/** shifts linear mapping to follow mouse				**/
/*************************************************************************/
shiftmap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i,hafspan;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;

  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button2Mask){

    /**** compute bounds from mouse ****/
    hafspan = (hibound-lobound)/2;
    if(x<hafspan) x=hafspan;
    if(x+hafspan>255) x=255-hafspan;
    lobound = x-hafspan;
    hibound = x+hafspan;
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red = color[i].green = color[i].blue = 0;
    }
    for(i=lobound; i<hibound; i++){
      color[i].red = color[i].green = color[i].blue =
	(i-lobound)*255/(hibound-lobound)<<8;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red = color[i].green = color[i].blue = 255<<8;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	stretchmap							**/
/**  stretches linear mapping from lowbound to highbound		**/
/*************************************************************************/
stretchmap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;
  
  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button1Mask){

    /**** move lower bound ****/
    if(abs(x-lobound)<abs(x-hibound)){
      lobound = x;
      if(lobound<0)lobound=0;
      if(lobound>hibound)lobound=hibound;
      
      /**** move higher bound ****/
    }else{
      hibound = x;
      if(hibound<lobound)hibound=lobound;
      if(hibound>255)hibound=255;
    }
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red = color[i].green = color[i].blue = 0;
    }
    for(i=lobound; i<hibound; i++){
      color[i].red = color[i].green = color[i].blue =
	(i-lobound)*255/(hibound-lobound)<<8;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red = color[i].green = color[i].blue = 255<<8;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	shiftrgmap							**/
/** shifts linear mapping to follow mouse				**/
/*************************************************************************/
shiftrgmap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i,hafspan,hafpoint;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;

  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button2Mask){

    /**** compute bounds from mouse ****/
    hafspan = (hibound-lobound)/2;
    if(x<hafspan) x=hafspan;
    if(x+hafspan>255) x=255-hafspan;
    lobound = x-hafspan;
    hibound = x+hafspan;
    hafpoint = lobound + hafspan;
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red   = 0;
      color[i].green = 255<<8;
      color[i].blue  = 0;
    }
    for(i=lobound; i<hafpoint; i++){
      color[i].red   = 0;
      color[i].green = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].blue  = 0;
    }
    for(i=hafpoint; i<hibound; i++){
      color[i].red   = (i-hafpoint)*255/(hibound-hafpoint)<<8;
      color[i].green = 0;
      color[i].blue  = 0;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red = 255<<8;
      color[i].green = 0;
      color[i].blue = 0;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	stretchrgmap							**/
/**  stretches linear mapping from lowbound to highbound		**/
/*************************************************************************/
stretchrgmap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i,hafspan,hafpoint;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;
  
  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button1Mask){

    /**** move lower bound ****/
    if(abs(x-lobound)<abs(x-hibound)){
      lobound = x;
      if(lobound<0)lobound=0;
      if(lobound>hibound)lobound=hibound;
      
      /**** move higher bound ****/
    }else{
      hibound = x;
      if(hibound<lobound)hibound=lobound;
      if(hibound>255)hibound=255;
    }
    hafspan  = (hibound-lobound)/2;
    hafpoint = lobound + hafspan;
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red   = 0;
      color[i].green = 255<<8;
      color[i].blue  = 0;
    }
    for(i=lobound; i<hafpoint; i++){
      color[i].red   = 0;
      color[i].green = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].blue  = 0;
    }
    for(i=hafpoint; i<hibound; i++){
      color[i].red   = (i-hafpoint)*255/(hibound-hafpoint)<<8;
      color[i].green = 0;
      color[i].blue  = 0;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red = 255<<8;
      color[i].green = 0;
      color[i].blue = 0;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	shiftbymap							**/
/** shifts linear mapping to follow mouse				**/
/*************************************************************************/
shiftbymap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i,hafspan,hafpoint;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;

  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button2Mask){

    /**** compute bounds from mouse ****/
    hafspan = (hibound-lobound)/2;
    if(x<hafspan) x=hafspan;
    if(x+hafspan>255) x=255-hafspan;
    lobound = x-hafspan;
    hibound = x+hafspan;
    hafpoint = lobound + hafspan;
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red   = 255<<8;
      color[i].green = 255<<8;
      color[i].blue  = 0;
    }
    for(i=lobound; i<hafpoint; i++){
      color[i].red   = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].green = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].blue  = 0;
    }
    for(i=hafpoint; i<hibound; i++){
      color[i].red   = 0;
      color[i].green = 0;
      color[i].blue  = (i-hafpoint)*255/(hibound-hafpoint)<<8;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red   = 0;
      color[i].green = 0;
      color[i].blue  = 255<<8;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	stretchbymap							**/
/**  stretches linear mapping from lowbound to highbound		**/
/*************************************************************************/
stretchbymap(event,argc,argv)
XEvent event;
int argc;
char *argv[];
{
  int x,y,i,hafspan,hafpoint;
  Window root, child;
  int root_x, root_y;
  unsigned int key_buttons;
  
  /**** if motion or button  and in window and button 1 pressed ****/
  while((event.type == MotionNotify	||
	 event.type == ButtonPressMask)	&& 
     XQueryPointer(display, event.xmotion.window, &root,
		   &child, &root_x, &root_y, &x, &y, &key_buttons) &&
     key_buttons & Button1Mask){

    /**** move lower bound ****/
    if(abs(x-lobound)<abs(x-hibound)){
      lobound = x;
      if(lobound<0)lobound=0;
      if(lobound>hibound)lobound=hibound;
      
      /**** move higher bound ****/
    }else{
      hibound = x;
      if(hibound<lobound)hibound=lobound;
      if(hibound>255)hibound=255;
    }
    hafspan  = (hibound-lobound)/2;
    hafpoint = lobound + hafspan;
    
    /**** load the color map ****/
    for(i=0; i<lobound; i++){
      color[i].red   = 255<<8;
      color[i].green = 255<<8;
      color[i].blue  = 0;
    }
    for(i=lobound; i<hafpoint; i++){
      color[i].red   = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].green = (hafpoint-i)*255/(hafpoint-lobound)<<8;
      color[i].blue  = 0;
    }
    for(i=hafpoint; i<hibound; i++){
      color[i].red   = 0;
      color[i].green = 0;
      color[i].blue  = (i-hafpoint)*255/(hibound-hafpoint)<<8;
    }
    for(i=hibound; i<CMS_SIZE; i++){
      color[i].red   = 0;
      color[i].green = 0;
      color[i].blue  = 255<<8;
    }
    /**** make color zero = red ****/
    if(is_arg("-r",argc,argv)) color[0].red =   (unsigned short)(255<<8);

    /**** make color zero = white ****/
    if(is_arg("-w",argc,argv)){
      color[0].red =     (unsigned short)(255<<8);
      color[0].green =   (unsigned short)(255<<8);
      color[0].blue =    (unsigned short)(255<<8);
    }

    /**** display color map ****/
    XStoreColors(display, cmap, color, NCOLORS);

    /**** get next event ****/
    XNextEvent(display, &event);
  }
}

/*************************************************************************/
/**	handle exposure event						**/
/** responds to exposure event by refreshing the window			**/
/*************************************************************************/
handle_exposure_event(event)
XEvent event;
{
      
  /**** draw ramp image ****/
  XPutImage(display, win, g_context, ximg, 0, 0, 0, 0, 256, 50);
}

/*************************************************************************/
/**	draw_ramp							**/
/*************************************************************************/
draw_ramp()
{
  int i,j;

  /**** set graphics context function ****/
  XSetFunction(display,g_context,GXcopy);

  /**** paint the ramp ****/
  for(j=0;j<50;j++){
    for(i=0;i<256;i++){
      XPutPixel(ximg, i, j, (unsigned long)i);
    }
  }

}

