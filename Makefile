######################################################################
#
#                             CMA Makefile
#
######################################################################
#
# Usage: type "make" to make test versions of everything
#        type "make install" to put things into their permanent places
#
# This Makefile will compile and install code for SunOs or Solaris
# depending on which machine your are running at the time.
#
# You must have $TEMP_PATH before $F_BIN_PATH in your .cshrc $path variable
#
# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 
#  How to customize this file to work for you:
#
#  Set the following variable to your user name:
#
MEMEME		= andy
#
# and modify HEADERS, LIB_SOURCES, LIBRARY, SOURCES, EXEC_SOURCES, 
# SCRIPTS, INSTALLABLES, DOCS, EXTRA_INCLUDES, EXTRA_HEADERS, EXTRA_LIBS
# below.
# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - 

# Installable Headers
# "make" (nothing)
# "make install" will instal these in $F_INC_PATH
# Note: add header files you don't want installed in EXTRA_HEADERS below
#
HEADERS 	= maineye.h

# Library Source Files
# "make" compiles them into $TEMP_PATH
# "make install" does nothing with them
#
LIB_SOURCES 	= 

# Library Name
# "make" compiles this into $TEMP_PATH
# "make install" copies it into $F_LIB_PATH
# Note: add library files that this project uses (but does not create)
# in EXTRA_LIBS below.
#
LIBRARY 	= 

# C Source Files (with out "main()" routines)
# "make" compiles them into $TEMP_PATH
# "make install" does nothing with them.
#
#SOURCES 	= image.c xcode.c
SOURCES 	= image.c

# Executable C Source Files (that DO have "main()" routines)
# "make" compiles them into $TEMP_PATH (using object code from $SOURCES
# and also the $LIBRARY above).
# Note: Add these to $INSTALLABLES below if they should be installed
# for everyone to use.
#
EXEC_SOURCES 	= \
	copy.c \


#	copy.c cutvim.c \

#	addlnoise.c addnoise.c append.c convolve.c copy.c gtrsimg.c \
#	img2eps.c intensity.c linevim.c makebox.c makefilt.c makevim.c \
#	normimg.c plothist.c printimg.c rampline.c sobel.c sobel_hist.c \
#	trsimg.c vim2bim.c vim2math.c fftvim.c chg_img_vals.c histogram.c \
#	read_foreign.c 

NOTINCLUDED	= \
	sumz.c maxz.c checkvim.c img_zoom_nmr.c img_tx_sub.c \
	img_zoom_2.c vim2ps.c img_tx_nmr.c img_zoom.c count.c \
	makecircle.c extract.c blob.c andy_makefilt.c \
	img_zoom_3.c pts2vim.c panelz.c img_tx.c \
	set_points.c padvim.c panelzy.c \
	xcode.c xcode.bak.c image.old.c xdisplay.c xrampscale.c

# Installable Executables
# "make" (nothing)
# "make install" copies them into $F_BIN_PATH and saves the original
# version (if any) in $F_BIN_PATH/old.
#
#INSTALLABLES 	= convolve subtract img2eps addlnoise copy
INSTALLABLES 	= copy 

# Shell Scripts
# "make" copies them into $TEMP_PATH and makes them executable.  Shell
# scripts are assumed to be in this directory named something.sh.  The
# executable versions do not have the suffix ".sh".
# Note: Add these (without the ".sh" suffix) to $INSTALLABLES below if
# they should be installed for everyone to use.
#
SCRIPTS		= sob.sh sobel_test.sh

# Installable Documentation
# "make" (nothing)
# "make install" copies them into $F_DOC_PATH
#
DOCS		= 

# Final Result Location
#
# If running solaris, use "opt/local" path to the final bin, lib,
# include, and doc directories, otherwise use "usr/local".
#
USROPT:sh = if (test `uname -r` = "5.3") then (echo opt) \
	  elif (test `uname -r` = "5.5") then (echo opt) \
	  else 				      (echo usr) fi

# Object Code Location
#
# If running solaris, put object code (*.o) and executables into a
# special solaris subdirectory.
#
SYS:sh =  if (test `uname -r` = "5.3") then (echo "/solaris") \
	elif (test `uname -r` = "5.5") then (echo "/solaris") \
	else                                (echo "") fi

# Paths
#
TEMP_PATH	= /cmas/abyss56/bins/$(MEMEME)$(SYS)
F_INC_PATH	= /$(USROPT)/local/include
F_LIB_PATH	= /$(USROPT)/local/lib
F_BIN_PATH	= /$(USROPT)/local/bin
F_DOC_PATH	= /$(USROPT)/local/doc

# Extras
#
# Add things to the following three variables if they are needed to
# compile the code.  These will not be installed anywhere.
#
EXTRA_INCLUDES	= -I/$(USROPT)/local/include -I/usr/openwin/share/include
EXTRA_HEADERS	= 
EXTRA_LIBS 	= -lX11 -lm

#========================================================================

# Source to object name translations
#
OBJECTS		= $(SOURCES:%.c=$(TEMP_PATH)/%.o)
EXEC_OBJECTS	= $(EXEC_SOURCES:%.c=$(TEMP_PATH)/%)
LIB_OBJECTS 	= $(LIB_SOURCES:%.c=$(TEMP_PATH)/%.o)
TEST_LIB	= $(LIBRARY:%=$(TEMP_PATH)/%)
CSH_OBJECTS	= $(SCRIPTS:%.sh=$(TEMP_PATH)/%)
EXECUTABLES 	= $(INSTALLABLES:%=$(F_BIN_PATH)/%)
FINAL_LIB 	= $(LIBRARY:%=$(F_LIB_PATH)/%)
FINAL_HDR 	= $(HEADERS:%=$(F_INC_PATH)/%)
FINAL_DOCS	= $(DOCS:%=$(F_DOC_PATH)/%)

# Compiler
#
# if running solaris, use "gcc" else use "cc"
#
CC:sh 		= if (test `uname -r` = "5.3") then (echo "gcc -traditional") \
		elif (test `uname -r` = "5.5") then (echo "gcc -traditional") \
		else                                (echo cc) fi

# Flags
#
CFLAGS 		= -g $(EXTRA_INCLUDES)
CPPFLAGS	=
LDFLAGS		= -L/$(USROPT)/local/lib

#
# make library and standalone routines
#
all: $(LIB_OBJECTS) $(TEST_LIB) $(OBJECTS) $(EXEC_OBJECTS) $(CSHOBJS)

$(LIB_OBJECTS): $(HEADERS) $(EXTRA_HEADERS) $$(@F:.o=.c)
	@echo "Compiling library source code file:" $(@F:.o=.c)
	@$(CC) $(CFLAGS) $(CPPFLAGS) \
		-c $(@F:.o=.c) -o $@

$(TEST_LIB): $(HEADERS) $(EXTRA_HEADERS) $(LIB_OBJECTS) 
	@echo "Creating library:" $(@F)
	@ar rv $(TEST_LIB) $(LIB_OBJECTS) 
	@ranlib $(TEST_LIB) 

$(OBJECTS): $(HEADERS) $(EXTRA_HEADERS) $$(@F:.o=.c)
	@echo "Compiling source code file:" $(@F:.o=.c)
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $(@F:.o=.c) -o $@

$(EXEC_OBJECTS): $(HEADERS) $(EXTRA_HEADERS) $(OBJECTS) $(TEST_LIB) $$(@F).c
	@echo "Compiling:" $(@F)
	@$(CC) $(CFLAGS) $(CPPFLAGS) $(LDFLAGS) $(OBJECTS) \
		$(@F).c -o $@ $(TEST_LIB) $(EXTRA_LIBS)

$(CSHOBJS): $$(@F).sh
	@echo "Making script executable:" $@
	@cp $(@F).sh $@
	@chmod 700 $@

#
# copy local (test) versions for everyone to use
#
install: $(FINAL_HDR) $(FINAL_LIB) $(EXECUTABLES)
	@echo " "
	@echo "Don't forget to add a short description of these commands"
	@echo "to the file: /usr/local/doc/cma.commands."
	@echo " "

$(FINAL_HDR): $(HEADERS)
	@echo "Installing header:" $(@F)
	@cp $(@F) $@

$(FINAL_LIB): $(TEMP_PATH)/$$(@F)
	@echo "Installing library:" $(@F)
	@cp $(TEMP_PATH)/$(@F) $@

$(EXECUTABLES): $(TEMP_PATH)/$$(@F)
	@echo "Installing:" $(@F)
	@touch $@
	@mv $@ $(TEMP_PATH)/old/$(@F)
	@cp $(TEMP_PATH)/$(@F) $@
	@chmod 755 $@

echo:
	@echo "echoing variables:"
	@echo MEMEME $(MEMEME)
	@echo USROPT $(USROPT)
	@echo SYS $(SYS)
	@echo CC $(CC)
	@echo CFLAGS $(CFLAGS)
	@echo CPPFLAGS $(CPPFLAGS)
	@echo LDFLAGS $(LDFLAGS)
	@echo " "
	@echo HEADERS $(HEADERS)
	@echo LIB_SOURCES $(LIB_SOURCES)
	@echo LIBRARY $(LIBRARY)
	@echo SOURCES $(SOURCES)
	@echo EXEC_SOURCES $(EXEC_SOURCES)
	@echo SCRIPTS $(SCRIPTS)
	@echo INSTALLABLES $(INSTALLABLES)
	@echo DOCS $(DOCS)
	@echo " "
	@echo EXTRA_INCLUDES $(EXTRA_INCLUDES)
	@echo EXTRA_HEADERS $(EXTRA_HEADERS)
	@echo EXTRA_LIBS $(EXTRA_LIBS)
	@echo " "
	@echo TEMP_PATH $(TEMP_PATH)
	@echo F_INC_PATH $(F_INC_PATH)
	@echo F_LIB_PATH $(F_LIB_PATH)
	@echo F_BIN_PATH $(F_BIN_PATH)
	@echo F_DOC_PATH $(F_DOC_PATH)
	@echo OBJECTS $(OBJECTS)
	@echo EXEC_OBJECTS $(EXEC_OBJECTS)
	@echo LIB_OBJECTS $(LIB_OBJECTS)
	@echo TEST_LIB $(TEST_LIB)
	@echo CSH_OBJECTS $(CSH_OBJECTS)
	@echo EXECUTABLES $(EXECUTABLES)
	@echo FINAL_LIB $(FINAL_LIB)
	@echo FINAL_HDR $(FINAL_HDR)
	@echo FINAL_DOCS $(FINAL_DOCS)
