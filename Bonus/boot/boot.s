MAGIC           equ 0x1BADB002
FLAGS           equ 0x00000003
CHECKSUM        equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .text
global _start
extern kernel_main

_start:
    cli
    mov esp, stack_top
	push	ebx
	push	eax
    call kernel_main
    hlt

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .note.GNU-stack noalloc noexec nowrite progbits
