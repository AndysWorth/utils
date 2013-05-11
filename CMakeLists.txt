#---------------------------------------------------------------------
# utils/CMakeLists.txt (top level)                        09 June 2009
#
#               Andrew J. Worth
#               andy@neuromorphometrics.com
#
#               Neuromorphometrics, Inc.
#               22 Westminster Street
#               Somerville, MA  02144-1630  USA
#
#               http://neuromorphometrics.com
#
#               See file "LICENSE.txt" for licensing information
#
#********************************************************************
#                                                                   *
#       (c) Copyright 2009      Neuromorphometrics, Inc.            *
#                      All rights reserved                          *
#                                                                   *
#********************************************************************/

# why 2.6?  It's just the current version
cmake_minimum_required(VERSION 2.6)

#---------------------------------------------------------------------
#
# The name of the game is 'UTILS'!
#
project (UTILS)

#---------------------------------------------------------------------
#
#   Put all executables in the 'bin' subdirectory of the build
#      and make user turn on advanced options to change this.
#
set (LIBRARY_OUTPUT_PATH
  ${UTILS_BINARY_DIR}/bin
  CACHE PATH
  "Single directory for all libraries."
  )

set (EXECUTABLE_OUTPUT_PATH
  ${UTILS_BINARY_DIR}/bin
  CACHE PATH
  "Single directory for all executables."
  )

mark_as_advanced (
  LIBRARY_OUTPUT_PATH
  EXECUTABLE_OUTPUT_PATH
  )

#---------------------------------------------------------------------
#
#   build UTILS execuable
#

SET (CMAKE_OSX_ARCHITECTURES=ppc;i386)

add_library (util_lib image.c )
# xcode.c

# list of all .c files in this directory that we want to compile:
set (FILES
  copy
  cutvim
  plothist
  histogram
  printpoint
  makevim
  set_points
  fixContourFiles
  imagediff
  read_foreign
  )

foreach (FILE ${FILES})
  add_executable (${FILE} ${FILE}.c)
  target_link_libraries (${FILE} util_lib)
  install (TARGETS ${FILE} DESTINATION /Users/andy/Development/bin/andy/)

endforeach (FILE)

