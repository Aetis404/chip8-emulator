.PHONY: clean All

All:
	@echo "----------Building project:[ chip8 - Debug ]----------"
	@cd "chip8" && "$(MAKE)" -f  "chip8.mk"
clean:
	@echo "----------Cleaning project:[ chip8 - Debug ]----------"
	@cd "chip8" && "$(MAKE)" -f  "chip8.mk" clean
