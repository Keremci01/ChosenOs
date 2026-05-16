all: myos.bin

boot.o: boot.asm
	nasm -f elf32 boot.asm -o boot.o

kernel.o: kernel.c
	gcc -m32 -ffreestanding -c kernel.c -o kernel.o

myos.bin: boot.o kernel.o linker.ld
	ld -m elf_i386 -T linker.ld -o myos.bin boot.o kernel.o

run: myos.bin
	qemu-system-i386 -kernel myos.bin

clean:
	rm -f *.o myos.bin