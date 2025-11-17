.data
print_i64_fmt: .string "%ld \n"
print_i32_fmt: .string "%d \n"
print_f32_fmt: .string "%f \n"
print_bool_fmt: .string "%d \n"
.text
.globl main
.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $32, %rsp
 movsd $3.14, %xmm0
 movq %rax, 0(%rbp)
 movsd $2.5, %xmm0
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 movq %rax, %rdx
 sarq $63, %rdx
 idivq %rcx
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movsd $1, %xmm0
 pushq %rax
 movsd $2, %xmm0
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setl %al
 movzbq %al, %rax
 movq %rax, -32(%rbp)
 movq -32(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 movq %rax, -32(%rbp)
 movq -32(%rbp), %rax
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
