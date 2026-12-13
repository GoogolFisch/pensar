
FLAGS="-ggdb -Wall -Wextra"


gcc $FLAGS -c ./pensar-compile-unit.c -o ./pensar.o

gcc $FLAGS ./main.c -o ./a.out


./a.out
