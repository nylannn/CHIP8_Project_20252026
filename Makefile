.PHONY: clean All

All:
	@echo "==========Building project:[ CHIP8_Project_20252026 - Debug ]=========="
	@cd "CHIP8_Project_20252026" && "$(MAKE)" -f  "CHIP8_Project_20252026.mk"
clean:
	@echo "==========Cleaning project:[ CHIP8_Project_20252026 - Debug ]----------"
	@cd "CHIP8_Project_20252026" && "$(MAKE)" -f  "CHIP8_Project_20252026.mk" clean
