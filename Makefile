CC				= gcc
ASM				= nasm
LD				= ld

CFLAGS			= 	-m32 -std=c99 -ffreestanding -fno-builtin \
					-fno-stack-protector -nostdlib -nodefaultlibs \
					-Wall -Wextra -Iincludes

ASMFLAGS		= -f elf32

LDFLAGS			= -m elf_i386 -T linker.ld

SRCS_C			= 	Mandatory/kernel/kernel.c \
					Mandatory/drivers/vga.c
SRCS_ASM		= 	Mandatory/boot/boot.s

OBJS			= $(SRCS_C:.c=.o) $(SRCS_ASM:.s=.o)

KERNEL			= kernel.bin
ISO				= kfs1.iso

SRCS_C_BONUS	= 	Bonus/kernel/kernel.c \
					Bonus/kernel/bonus_demo.c \
					Bonus/drivers/vga.c \
					Bonus/drivers/scroll_and_cursor.c \
					Bonus/drivers/colors.c \
					Bonus/drivers/printk.c \
					Bonus/drivers/keyboard.c \
					Bonus/drivers/screens.c

SRCS_ASM_BONUS	=	Bonus/boot/boot.s

OBJS_BONUS		=	$(SRCS_C_BONUS:.c=.o) $(SRCS_ASM_BONUS:.s=.o)

KERNEL_BONUS	=	bonus_kernel.bin

ISO_BONUS		=	kfs1_bonus.iso

RESET	= \033[0m
BOLD	= \033[1m
GREEN	= \033[32m
CYAN	= \033[36m
YELLOW	= \033[33m
RED		= \033[31m
DIM		= \033[2m

all: $(KERNEL)
iso: $(ISO)

bonus: $(KERNEL_BONUS)
iso_bonus: $(ISO_BONUS)

%.o: %.c
	@printf "  $(DIM)CC$(RESET)   $<\n"
	@$(CC) $(CFLAGS) -c $< -o $@

%.o: %.s
	@printf "  $(DIM)ASM$(RESET)  $<\n"
	@$(ASM) $(ASMFLAGS) $< -o $@

$(KERNEL): $(OBJS)
	@$(LD) $(LDFLAGS) -o $@ $^
	@printf "$(GREEN)$(BOLD)  kernel ->$(RESET) $@\n"

$(KERNEL_BONUS): $(OBJS_BONUS)
	@$(LD) $(LDFLAGS) -o $@ $^
	@printf "$(GREEN)$(BOLD)  kernel ->$(RESET) $@\n"

$(ISO): $(KERNEL)
	@printf "$(CYAN)  building ISO ...$(RESET)\n"
	@mkdir -p iso/boot/grub
	@cp $(KERNEL) iso/boot/kernel.bin
	@echo 'set timeout=0'					 	 > iso/boot/grub/grub.cfg
	@echo 'set default=0'						>> iso/boot/grub/grub.cfg
	@echo 'menuentry "KFS_1"	{ '					>> iso/boot/grub/grub.cfg
	@echo '		multiboot /boot/kernel.bin' 	>> iso/boot/grub/grub.cfg
	@echo '		boot'							>> iso/boot/grub/grub.cfg
	@echo '}'									>> iso/boot/grub/grub.cfg
	@grub-mkrescue -o $(ISO) iso 2>/dev/null
	@printf "$(GREEN)$(BOLD)  ISO    ->$(RESET) $(ISO)\n"

$(ISO_BONUS): $(KERNEL_BONUS)
	@printf "$(CYAN)  building ISO ...$(RESET)\n"
	@mkdir -p iso/boot/grub
	@cp $(KERNEL_BONUS) iso/boot/kernel.bin
	@echo 'set timeout=0'					 	 > iso/boot/grub/grub.cfg
	@echo 'set default=0'						>> iso/boot/grub/grub.cfg
	@echo 'menuentry "KFS_1"	{ '					>> iso/boot/grub/grub.cfg
	@echo '		multiboot /boot/kernel.bin' 	>> iso/boot/grub/grub.cfg
	@echo '		boot'							>> iso/boot/grub/grub.cfg
	@echo '}'									>> iso/boot/grub/grub.cfg
	@grub-mkrescue -o $(ISO_BONUS) iso 2>/dev/null
	@printf "$(GREEN)$(BOLD)  ISO    ->$(RESET) $(ISO_BONUS)\n"

run: $(ISO)
	@printf "$(YELLOW)  booting $(ISO) ...$(RESET)\n"
	@qemu-system-i386 -cdrom $(ISO)

run_bonus: $(ISO_BONUS)
	@printf "$(YELLOW)  booting $(ISO_BONUS) ...$(RESET)\n"
	@qemu-system-i386 -cdrom $(ISO_BONUS)

clean:
	@rm -f $(OBJS) $(OBJS_BONUS) $(KERNEL) $(KERNEL_BONUS)
	@rm -rf iso
	@printf "$(RED)  cleaned$(RESET)\n"

fclean: clean
	@rm -f $(ISO) $(ISO_BONUS)
	@printf "$(RED)  fclean done$(RESET)\n"

re: fclean all

re_bonus: fclean bonus

.PHONY: all bonus run run_bonus clean fclean re_bonus re