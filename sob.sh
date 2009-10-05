makecircle -o circ.vim -xsize 512 -ysize 512 -radius 236 \
	-xo 256 -yo 256 -value 100
sobel -i circ.vim -o circ.edge.vim -maxmag 2
sobel_hist -i circ.edge.vim -o hist.vim -maxmag 300
ydisplay -i hist.vim
exit

cutvim -i circ.edge.vim -o circ.dir.vim -xo 0 -yo 0 -zo 1 -z 1
histogram -i circ.edge.vim
ydisplay -i circ.dir.vim
ydisplay -i circ.vim -v circ.edge.vim
ydisplay -i circ.edge.vim -v circ.vim
sleep 60; rm circ.vim circ.edge.vim circ.dir.vim 




