default:
	gcc src/main.c -o build/Solver -static
release:
	gcc src/main.c -o build/Solver -g -O3 -ffast-math -DNDEBUG -static
dev:
	gcc src/main.c -o build/Solver -g -O2 -fno-omit-frame-pointer -DNDEBUG -static
debug:
	gcc src/main.c -o build/Solver -fsanitize=address,undefined -fsanitize-recover=address -fno-omit-frame-pointer -g -O0
