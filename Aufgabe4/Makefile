default:
	gcc src/main.c -o build/Petanque -Ideps/include -Ldeps/lib -lcpstd -lfreetype -lglad -lglfw3 -lm -lbz2 -lpng16 -lz
release:
	gcc src/main.c -o build/Petanque -Ideps/include -Ldeps/lib -lcpstd -lfreetype -lglad -lglfw3 -lm -lbz2 -lpng16 -lz -g -O3 -ffast-math -DNDEBUG
dev:
	gcc src/main.c -o build/Petanque -Ideps/include -Ldeps/lib -lcpstd -lfreetype -lglad -lglfw3 -lm -lbz2 -lpng16 -lz -g -O2 -fno-omit-frame-pointer -DNDEBUG
debug:
	gcc src/main.c -o build/Petanque -Ideps/include -Ldeps/lib -lcpstd -lfreetype -lglad -lglfw3 -lm -lbz2 -lpng16 -lz -fsanitize=address,undefined -fsanitize-recover=address -fno-omit-frame-pointer -g -O0
