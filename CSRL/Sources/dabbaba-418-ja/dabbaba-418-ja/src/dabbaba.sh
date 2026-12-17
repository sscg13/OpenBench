rm *.o

gcc -o dabbaba dabbaba.c -w -s -pipe -O3 -std=c99 -flto -DNDEBUG -fwhole-program

