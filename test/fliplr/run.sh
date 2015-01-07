#! /bin/csh -f
#
#  run.sh - runs test
#

if ( -e o.bfloat ) then
  echo rm o.bfloat
  rm o.bfloat
endif

echo copy -i i.bfloat -fliplr -o o.bfloat
copy -i i.bfloat -fliplr -o o.bfloat

echo " "
echo " done. "
