assembler:    main.o code.o data.o file.o op_code.o pass_one.o pass_two.o symbol.o
	    	gcc -g -ansi -pedantic -Wall main.o code.o data.o file.o op_code.o pass_one.o pass_two.o symbol.o -o assembler
main.o:     main.c main.h macro.h pass_one.h pass_two.h file.h
	    	gcc -c -ansi -pedantic -Wall main.c -o main.o
code.o:     code.c code.h macro.h symbol.h op_code.h
	    	gcc -c -ansi -pedantic -Wall code.c -o code.o
data.o:     data.c data.h macro.h
	    	gcc -c -ansi -pedantic -Wall data.c -o data.o
file.o:     file.c file.h
	    	gcc -c -ansi -pedantic -Wall file.c -o file.o
op_code.o:  op_code.c op_code.h macro.h
		gcc -c -ansi -pedantic -Wall op_code.c -o op_code.o
pass_one.o: pass_one.c pass_one.h pass.h
	    	gcc -c -ansi -pedantic -Wall pass_one.c -o pass_one.o
pass_two.o: pass_two.c pass_two.h pass.h
	    	gcc -c -ansi -pedantic -Wall pass_two.c -o pass_two.o
symbole.o:  symbol.c symbol.h macro.h
	    	gcc -c -ansi -pedantic -Wall symbol.c -o symbol.o
