#! /bin/csh -fe
#
#  run.sh - runs test
#

# create a test image:
echo makevim -img -o testImage.bushort -v 0 -x 100 -y 100 -z 2
makevim -img -o testImage.bushort -v 0 -x 100 -y 100 -z 2

# add some values to it:
echo set_points -i testImage.bushort -o testImage2.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1000 \
	-x4 99 -y4 99 -z4 1 -v4 10001
set_points -i testImage.bushort -o testImage2.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1000 \
	-x4 99 -y4 99 -z4 1 -v4 10001

# make old->new map file:
if ( -e themap ) then
  rm themap
  touch themap
endif
echo "1 2" >> themap
#echo "10 20" >> themap
echo "1000 2000" >> themap
echo "10001 20002" >> themap

# now change those values to something else:
copy -i testImage2.bushort -map themap -o testImage3.bushort 
