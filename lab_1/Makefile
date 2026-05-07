CFLAGS=-Wall -Wextra -Werror -g
ASAN=-fsanitize=address,undefined
MSAN=-fsanitize=memory
STATIC=--analyze -Xanalyzer -analyzer-output=html

CC=gcc

asan:
	$(CC) -c lab_1.c -o proc.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/matrix_lib.c -o matrix_lib.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/line_lib.c -o line_lib.o $(CFLAGS) $(ASAN)
	$(CC) proc.o lib.o matrix_lib.o line_lib.o -o bin_asan $(ASAN)

msan:
	$(CC) -c lab_1.c -o proc.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/matrix_lib.c -o matrix_lib.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/line_lib.c -o line_lib.o $(CFLAGS) $(MSAN)
	$(CC) proc.o lib.o matrix_lib.o line_lib.o -o bin_asan $(MSAN)

valgrind:
	$(CC) -c lab_1.c -o proc.o $(CFLAGS)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS)
	$(CC) -c lib/matrix_lib.c -o matrix_lib.o $(CFLAGS)
	$(CC) -c lib/line_lib.c -o line_lib.o $(CFLAGS)
	$(CC) proc.o lib.o matrix_lib.o line_lib.o -o bin_asan 

clean:
	rm  *.o
	rm bin*


