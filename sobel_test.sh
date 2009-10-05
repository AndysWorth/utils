makecircle -o circ.vim -xsize 128 -ysize 128 -radius 40 \
	-xo 64 -yo 64 -value 100
sobel -i circ.vim -o circ.edge.vim -maxmag 2
cutvim -i circ.edge.vim -o circ.dir.vim -xo 0 -yo 0 -zo 1 -z 1
histogram -i circ.edge.vim
ydisplay -i circ.dir.vim
ydisplay -i circ.vim -v circ.edge.vim
ydisplay -i circ.edge.vim -v circ.vim
sleep 60; rm circ.vim circ.edge.vim circ.dir.vim 
