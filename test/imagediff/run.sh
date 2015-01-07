#! /bin/csh -f
#
#  run.sh - runs test
#

echo rm testImage1.bushort \
   testImage1.hdr \
   testImage1b.bushort \
   testImage1b.hdr \
   testImage2.bushort \
   testImage2.hdr \
   testImage2b.bushort \
   testImage2b.hdr \
   testImage3.bushort \
   testImage3.hdr
rm testImage1.bushort \
   testImage1.hdr \
   testImage1b.bushort \
   testImage1b.hdr \
   testImage2.bushort \
   testImage2.hdr \
   testImage2b.bushort \
   testImage2b.hdr \
   testImage3.bushort \
   testImage3.hdr

# create first test image:
echo makevim -img -o testImage1.bushort -v 0 -x 100 -y 100 -z 2
makevim -img -o testImage1.bushort -v 0 -x 100 -y 100 -z 2

# add some values to it:
echo set_points -i testImage1.bushort -o testImage1b.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1000 \
	-x4 99 -y4 99 -z4 1 -v4 10001
set_points -i testImage1.bushort -o testImage1b.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1000 \
	-x4 99 -y4 99 -z4 1 -v4 10001

echo " "
echo changeLabels show testImage1b.bushort 100 100 2
changeLabels show testImage1b.bushort 100 100 2

# create second test image:
echo makevim -img -o testImage2.bushort -v 0 -x 100 -y 100 -z 2
makevim -img -o testImage2.bushort -v 0 -x 100 -y 100 -z 2

# add some values to it:
echo set_points -i testImage2.bushort -o testImage2b.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1001 \
	-x4 99 -y4 99 -z4 1 -v4 10002
set_points -i testImage2.bushort -o testImage2b.bushort \
	-x1 0 -y1 0 -z1 0 -v1 1 \
	-x2 0 -y2 0 -z2 1 -v2 10 \
	-x3 1 -y3 1 -z3 1 -v3 1001 \
	-x4 99 -y4 99 -z4 1 -v4 10002

echo " "
echo changeLabels show testImage2b.bushort 100 100 2
changeLabels show testImage2b.bushort 100 100 2

# Get diffs:
echo " "
echo ../../../utils-build/bin/imagediff -save1 \
   -lfname labels.txt -ofname out.csv \
   -i1 testImage1b.bushort -i2 testImage2b.bushort -o testImage3.bushort 
../../../utils-build/bin/imagediff -save1 \
   -lfname labels.txt -ofname out.csv \
   -i1 testImage1b.bushort -i2 testImage2b.bushort -o testImage3.bushort 

echo " "
echo changeLabels show testImage3.bushort 100 100 2
changeLabels show testImage3.bushort 100 100 2
echo " "

# print results
echo printpoint -i testImage3.bushort -c 0 -r 0 -s 0
printpoint -i testImage3.bushort -c 0 -r 0 -s 0
echo printpoint -i testImage3.bushort -c 0 -r 0 -s 1
printpoint -i testImage3.bushort -c 0 -r 0 -s 1
echo printpoint -i testImage3.bushort -c 1 -r 1 -s 1
printpoint -i testImage3.bushort -c 1 -r 1 -s 1
echo printpoint -i testImage3.bushort -c 99 -r 99 -s 1
printpoint -i testImage3.bushort -c 99 -r 99 -s 1

echo " "
echo rm testImage3.bushort \
   testImage3.hdr
rm testImage3.bushort \
   testImage3.hdr

# Get diffs:
echo " "
echo ../../../utils-build/bin/imagediff -save2 \
   -i1 testImage1b.bushort -i2 testImage2b.bushort -o testImage3.bushort 
../../../utils-build/bin/imagediff -save2 \
   -i1 testImage1b.bushort -i2 testImage2b.bushort -o testImage3.bushort 

echo " "
echo changeLabels show testImage3.bushort 100 100 2
changeLabels show testImage3.bushort 100 100 2
echo " "

# print results
echo printpoint -i testImage3.bushort -c 0 -r 0 -s 0
printpoint -i testImage3.bushort -c 0 -r 0 -s 0
echo printpoint -i testImage3.bushort -c 0 -r 0 -s 1
printpoint -i testImage3.bushort -c 0 -r 0 -s 1
echo printpoint -i testImage3.bushort -c 1 -r 1 -s 1
printpoint -i testImage3.bushort -c 1 -r 1 -s 1
echo printpoint -i testImage3.bushort -c 99 -r 99 -s 1
printpoint -i testImage3.bushort -c 99 -r 99 -s 1
echo " "
echo " done. "
