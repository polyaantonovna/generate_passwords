run: app
	./generate_passwords1

app: generate_passwords1.c
	clang generate_passwords1.c -lncurses -o generate_passwords1

clean:
	rm -f generate_passwords1