all: payload.bin
payload.bin: near.inc jump.inc supplies.inc catchup.inc carry.inc landing.inc group.inc doors.inc rally.inc pause.inc coop.c roster.inc cast.inc
	clang -target mips-unknown-elf -EB -march=mips3 -mabi=32 -mno-abicalls -G0 -fno-pic -Os -ffreestanding -fno-builtin -c coop.c -o coop.o
	mips-linux-gnu-ld -Ttext 0x80770000 -Tdata 0x80774e00 --section-start=.near=0x80774220 --section-start=.spots=0x80774640 --section-start=.catchup=0x80774b20 --section-start=.rodata=0x80774a00 -e update coop.o -o coop.elf
	mips-linux-gnu-objcopy -O binary -j .text -j .near -j .spots -j .catchup -j .data -j .rodata coop.elf payload.bin
	mips-linux-gnu-nm coop.elf > symbols
