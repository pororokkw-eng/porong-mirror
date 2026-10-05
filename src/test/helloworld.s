.global _start

.section .data
msg:
	.ascii "Hello, world!\n"
	len = . - msg
.section .text
_start:
	movq $1, %rax
	movq $1, %rdi
	leaq msg(%rip), %rsi
	movq $len, %rdx
	syscall

	movq $60, %rax
	movq $0, %rdi
	syscall
