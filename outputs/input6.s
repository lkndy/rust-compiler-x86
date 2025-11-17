.data
print_i64_fmt: .string "%ld \n"
print_i32_fmt: .string "%d \n"
print_f32_fmt: .string "%f \n"
print_bool_fmt: .string "%d \n"
.text
.globl main
.globl doble
doble:
 pushq %rbp
 movq %rsp, %rbp
 subq $16, %rsp
 movq %rdi,-8(%rbp)
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 jmp .end_doble
.end_doble:
leave
ret
.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $0, %rsp
 movq $21, %rax
 mov %rax, %rdi
call doble
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq $0, %rax
 jmp .end_main
.end_main:
leave
ret
.section .note.GNU-stack,"",@progbits
