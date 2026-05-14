CFLAGS=-Wall -Wextra -Werror -g
ASAN=-fsanitize=address,undefined
MSAN=-fsanitize=memory
STATIC=--analyze -Xanalyzer -analyzer-output=html

CC=gcc

asan:
	$(CC) -c lab_3a.c -o lab_3a.o $(CFLAGS) $(ASAN)
	$(CC) -c libs/input_table.c -o input.o $(CFLAGS) $(ASAN)
	$(CC) -c libs/lib.c -o lib.o $(CFLAGS) $(ASAN)
	$(CC) -c libs/table.c -o table.o $(CFLAGS) $(ASAN)
	$(CC) lab_3a.o input.o lib.o table.o -o bin_asan $(ASAN)

msan:
	$(CC) -c lab_3a.c -o lab_3a.o $(CFLAGS) $(MSAN)
	$(CC) -c libs/input_table.c -o input.o $(CFLAGS) $(MSAN)
	$(CC) -c libs/lib.c -o lib.o $(CFLAGS) $(MSAN)
	$(CC) -c libs/table.c -o table.o $(CFLAGS) $(MSAN)
	$(CC) lab_3a.o input.o lib.o table.o -o bin_msan $(MSAN)

valgrind:
	$(CC) -c lab_3a.c -o lab_3a.o $(CFLAGS)
	$(CC) -c libs/input_table.c -o input.o $(CFLAGS)
	$(CC) -c libs/lib.c -o lib.o $(CFLAGS)
	$(CC) -c libs/table.c -o table.o $(CFLAGS)
	$(CC) lab_3a.o input.o lib.o table.o -o bin_valgrind

clean:
	rm  *.o
	rm v_bin*


