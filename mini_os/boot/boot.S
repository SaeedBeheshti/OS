.set MAGIC, 0x1BADB002
.set FLAGS, 0x00000000
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot,"a"
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .text
.global _start
.extern kernel_main

_start:
    cli
    mov $stack_top, %esp
    mov $0, %ebp
    call kernel_main

halt_loop:
    hlt
    jmp halt_loop

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .note.GNU-stack,"",@progbits
