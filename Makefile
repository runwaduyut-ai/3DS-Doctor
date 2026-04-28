TARGET = miniapp

all:
	arm-none-eabi-gcc main.c -o $(TARGET).elf -I$(DEVKITPRO)/libctru/include -L$(DEVKITPRO)/libctru/lib -lctru -specs=3dsx.specs -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
	3dsxtool $(TARGET).elf $(TARGET).3dsx --smdh=$(TARGET).smdh

clean:
	rm -f *.elf *.3dsx *.smdh