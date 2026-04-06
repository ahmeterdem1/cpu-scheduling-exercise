COMPILER := gcc
CFLAGS := -Iinclude
OBJECTS := bin/main.o bin/scheduling.o bin/cpu.o bin/process.o

bin/main: $(OBJECTS)
	$(COMPILER) $(OBJECTS) $(CFLAGS) -o bin/main

bin/process.o: src/process.c include/*.h
	$(COMPILER) -c src/process.c $(CFLAGS) -o bin/process.o

bin/cpu.o: src/cpu.c include/*.h
	$(COMPILER) -c src/cpu.c $(CFLAGS) -o bin/cpu.o

bin/scheduling.o: src/scheduling.c include/*.h
	$(COMPILER) -c src/scheduling.c $(CFLAGS) -o bin/scheduling.o

bin/main.o: src/main.c include/*.h
	$(COMPILER) -c src/main.c $(CFLAGS) -o bin/main.o

run: bin/main
	./bin/main

.PHONY: clean

clean:
	rm -f ./bin/*.o ./bin/main
