.data 
	const: .float 2
.text
.globl main
main:
	#lendo a base
	li $v0, 6
	syscall
	mov.s $f1, $f0
	
	#lendo a altura
	li $v0, 6
	syscall
	mov.s $f2, $f0
	
	l.s $f3, const
	
	mul.s $f0, $f1, $f2
	div.s $f0, $f0, $f3
 
	li $v0, 2
	mov.s $f12, $f0 
	syscall
	
	li $v0, 10
	syscall
.end main