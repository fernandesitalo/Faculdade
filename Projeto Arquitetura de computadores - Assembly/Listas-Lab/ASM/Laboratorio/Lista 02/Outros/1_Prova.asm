.data 
	pi: .float 3.14
.text
.globl main
main:
	li $v0, 6
	syscall
	
	l.s $f1, pi
	
	mul.s $f0, $f0, $f0
	mul.s $f0, $f0, $f1
 
	li $v0, 2
	mov.s $f12, $f0 
	syscall
	
	li $v0, 10
	syscall
.end main