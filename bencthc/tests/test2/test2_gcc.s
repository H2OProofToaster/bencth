	.file	"test2.c"
# GNU C17 (Ubuntu 13.3.0-6ubuntu2~24.04.1) version 13.3.0 (x86_64-linux-gnu)
#	compiled by GNU C version 13.3.0, GMP version 6.3.0, MPFR version 4.2.1, MPC version 1.3.1, isl version isl-0.26-GMP

# GGC heuristics: --param ggc-min-expand=100 --param ggc-min-heapsize=131072
# options passed: -mtune=generic -march=x86-64 -O0 -fasynchronous-unwind-tables -fstack-protector-strong -fstack-clash-protection -fcf-protection
	.text
	.globl	main
	.type	main, @function
main:
.LFB0:
	.cfi_startproc
	endbr64	
	pushq	%rbp	#
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp	#,
	.cfi_def_cfa_register 6
# test2.c:5:   foo = 1 + 1; //foo = 2
	movl	$2, -8(%rbp)	#, foo
# test2.c:7:   foo = foo * 5; //foo = 10
	movl	-8(%rbp), %edx	# foo, tmp84
	movl	%edx, %eax	# tmp84, tmp85
	sall	$2, %eax	#, tmp85
	addl	%edx, %eax	# tmp84, tmp86
	movl	%eax, -8(%rbp)	# tmp86, foo
# test2.c:9:   int bar = 2;
	movl	$2, -4(%rbp)	#, bar
# test2.c:11:   foo = foo - bar; //foo = 8
	movl	-4(%rbp), %eax	# bar, tmp87
	subl	%eax, -8(%rbp)	# tmp87, foo
# test2.c:13:   return foo / bar; //return 4
	movl	-8(%rbp), %eax	# foo, tmp90
	cltd
	idivl	-4(%rbp)	# bar
# test2.c:14: }
	popq	%rbp	#
	.cfi_def_cfa 7, 8
	ret	
	.cfi_endproc
.LFE0:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
