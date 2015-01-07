#! /bin/csh -fe
#
#  run.sh - runs test
#

# create a test image:
echo makevim -img -o testImage.bushort -v 0 -x 100 -y 100 -z 20
makevim -img -o testImage.bushort -v 0 -x 100 -y 100 -z 20

# Set a sagittal slice to a value of 1.0
echo copy -i testImage.bushort -o testImageOut.bushort \
        -box \
	-xmin 0 -ymin 0 -zmin 10 \
	-xmax 100 -ymax 100 -zmax 11 \
        -value 2.0 
copy -i testImage.bushort -o testImageOut.bushort \
        -box \
	-xmin 0 -ymin 0 -zmin 10 \
	-xmax 100 -ymax 100 -zmax 11 \
        -value 2.0 

# Add coronal slices to a value of 2.0
echo copy -i testImageOut.bushort -o testImageOut1.bushort \
        -box \
	-xmin 50 -ymin 0 -zmin 0 \
	-xmax 50 -ymax 100 -zmax 100 \
        -value 1.0 
copy -i testImageOut.bushort -o testImageOut1.bushort \
        -box \
	-xmin 50 -ymin 0 -zmin 0 \
	-xmax 50 -ymax 100 -zmax 100 \
        -value 1.0 

# Add axial slices with a value of 3.0
echo copy -i testImageOut1.bushort -o testImageOut2.bushort \
        -box \
	-xmin 0 -ymin 30 -zmin 0 \
	-xmax 100 -ymax 40 -zmax 20 \
        -value 3.0 
copy -i testImageOut1.bushort -o testImageOut2.bushort \
        -box \
	-xmin 0 -ymin 30 -zmin 0 \
	-xmax 100 -ymax 40 -zmax 20 \
        -value 3.0 

