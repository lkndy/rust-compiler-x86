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
 subq $104, %rsp
 movq $100, %rax
 movq %rax, -32(%rbp)
 movsd $99.99, %xmm0
 movq %rax, 0(%rbp)
 movq $5, %rax
 movq %rax, 0(%rbp)
 movq $1, %rax
 movq %rax, 0(%rbp)
 movq -32(%rbp), %rax
 pushq %rax
 movq $50, %rax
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
 movsd $2, %xmm0
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, 0(%rbp)
 movq 0(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq -32(%rbp), %rax
 pushq %rax
 movq $50, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_0
 movsd $0.9, %xmm0
 jmp end_cond_1
else_0:
 movsd $1, %xmm0
end_cond_1:
 movq %rax, -56(%rbp)
 movq -56(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq -56(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, -64(%rbp)
 movq -64(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 cmpq $0, %rax
 je else_2
 movq -32(%rbp), %rax
 pushq %rax
 movq $0, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_4
 movq $1, %rax
 jmp end_cond_5
else_4:
 movq $0, %rax
end_cond_5:
 jmp end_cond_3
else_2:
 movq $1, %rax
 negq %rax
end_cond_3:
 movq %rax, -72(%rbp)
 movq -72(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq 0(%rbp), %rax
 pushq %rax
 movq $10, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setl %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_6
 movq $1, %rax
 jmp end_cond_7
else_6:
 movq $0, %rax
end_cond_7:
 movq %rax, -80(%rbp)
 movq -80(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq -32(%rbp), %rax
 pushq %rax
 movq $100, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_8
 movq 0(%rbp), %rax
 pushq %rax
 movsd $0.8, %xmm0
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 jmp end_cond_9
else_8:
 movq 0(%rbp), %rax
 pushq %rax
 movsd $0.95, %xmm0
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
end_cond_9:
 movq %rax, -88(%rbp)
 movq -88(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq -32(%rbp), %rax
 pushq %rax
 movq $50, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_10
 movq -32(%rbp), %rax
 pushq %rax
 movq $10, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 jmp end_cond_11
else_10:
 movq -32(%rbp), %rax
 pushq %rax
 movq $5, %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
end_cond_11:
 movq %rax, -96(%rbp)
 movq -96(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movl $0, %eax
 call printf@PLT
 movq -32(%rbp), %rax
 pushq %rax
 movq 0(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movl $0, %eax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_12
 movq -32(%rbp), %rax
 jmp end_cond_13
else_12:
 movq 0(%rbp), %rax
end_cond_13:
 movq %rax, -104(%rbp)
 movq -104(%rbp), %rax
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
