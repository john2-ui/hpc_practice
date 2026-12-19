.text
.p2align 2
.global elf_step
.type elf_step,%function
elf_step:
 add x0,x0,#7
 ret
.size elf_step,.-elf_step
.section .note.GNU-stack,"",@progbits
