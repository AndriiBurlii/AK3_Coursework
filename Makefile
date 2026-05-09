QEMU := qemu-system-gnuarmeclipse
BOARD := STM32F4-Discovery
MCU := STM32F407VG
ELF := Debug/Burliy_PWM_Dimmer.elf
TCP_ADDR := 1234
UART_PORT := 1235
QEMU_BIN := ~/opt/xPacks/qemu-arm/xpack-qemu-arm-7.2.0-1/bin

.PHONY: check qemu_run qemu qemu_uart qemu_stdio clean_note

check:
	@test -f $(ELF) || (echo "Error: $(ELF) not found. Build project in CubeIDE first or fix ELF path in Makefile."; exit 1)

qemu_run: check
	PATH=$(QEMU_BIN):$$PATH SDL_VIDEODRIVER=x11 SDL_RENDER_DRIVER=software \
	$(QEMU) --verbose --board $(BOARD) --mcu $(MCU) --kernel $(ELF)

qemu: check
	PATH=$(QEMU_BIN):$$PATH SDL_VIDEODRIVER=x11 SDL_RENDER_DRIVER=software \
	$(QEMU) --verbose --board $(BOARD) --mcu $(MCU) --kernel $(ELF) -gdb tcp::$(TCP_ADDR) -S

qemu_uart: check
	PATH=$(QEMU_BIN):$$PATH SDL_VIDEODRIVER=x11 SDL_RENDER_DRIVER=software \
	$(QEMU) --verbose --board $(BOARD) --mcu $(MCU) --kernel $(ELF) -serial tcp::$(UART_PORT),server,nowait

qemu_stdio: check
	PATH=$(QEMU_BIN):$$PATH SDL_VIDEODRIVER=x11 SDL_RENDER_DRIVER=software \
	$(QEMU) --verbose --board $(BOARD) --mcu $(MCU) --kernel $(ELF) -serial stdio

clean_note:
	@echo "Clean/build this project from STM32CubeIDE, then run: make qemu_run"
