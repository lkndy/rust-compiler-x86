.data
print_i64_fmt: .string "%ld \n"
print_i32_fmt: .string "%d \n"
print_f32_fmt: .string "%f \n"
print_bool_fmt: .string "%d \n"
.text
.globl main
.globl suma
suma:
 pushq %rbp
 movq %rsp, %rbp
 subq $48, %rsp
 movq %rdi,-8(%rbp)
 movq %rsi,-16(%rbp)
 movq %rdx,-24(%rbp)
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 jmp .end_suma
.end_suma:
leave
ret
.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $0, %rsp
 movq $1, %rax
 mov %rax, %rdi
 movq $2, %rax
 mov %rax, %rsi
 movq $3, %rax
 mov %rax, %rdx
call suma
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
