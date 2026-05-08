CFLAGS=-Wall -Wextra -Werror -g
ASAN=-fsanitize=address,undefined
MSAN=-fsanitize=memory
STATIC=--analyze -Xanalyzer -analyzer-output=html

CC=clang

list_asan:
	$(CC) -c lab_2.c -o lab.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/list_que_lib.c -o que.o $(CFLAGS) $(ASAN)
	$(CC) lab_2.o lib.o recep.o airport.o pass.o que.o -o l_bin_asan $(ASAN)

list_valgrind:
	$(CC) -c lab_2.c -o lab_2.o $(CFLAGS)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS)
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS)
	$(CC) -c lib/list_que_lib.c -o que.o $(CFLAGS)
	$(CC) lab_2.o lib.o airport.o recep.o pass.o que.o -o l_bin_valgrind

list_msan:
	$(CC) -c lab_2.c -o lab_2.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/list_que_lib.c -o que.o $(CFLAGS) $(MSAN)
	$(CC) lab_2.o lib.o airport.o recep.o pass.o que.o -o l_bin_msan $(MSAN)

vec_asan:
	$(CC) -c lab_2.c -o lab_2.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS) $(ASAN)	
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS) $(ASAN)
	$(CC) -c lib/vector_que_lib.c -o que.o $(CFLAGS) $(ASAN)
	$(CC) lab_2.o lib.o airport.o recep.o pass.o que.o -o v_bin_asan $(ASAN)

vec_valgrind:
	$(CC) -c lab_2.c -o lab_2.o $(CFLAGS)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS)
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS)
	$(CC) -c lib/vector_que_lib.c -o que.o $(CFLAGS)
	$(CC) lab_2.o lib.o airport.o recep.o pass.o que.o -o v_bin_valgrind

vec_msan:
	$(CC) -c lab_2.c -o lab_2.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/lib.c -o lib.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/airport_lib.c -o airport.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/reception_lib.c -o recep.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/passenger_lib.c -o pass.o $(CFLAGS) $(MSAN)
	$(CC) -c lib/vector_que_lib.c -o que.o $(CFLAGS) $(MSAN)
	$(CC) lab_2.o lib.o airport.o recep.o pass.o que.o -o v_bin_msan $(MSAN)

clean:
	rm -rf *.o
	rm v_bin*
	rm l_bin*


