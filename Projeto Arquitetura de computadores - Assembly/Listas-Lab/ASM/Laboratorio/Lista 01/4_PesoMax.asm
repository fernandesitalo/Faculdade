.data
	strS: 	.asciiz	"Valor de S: "
	strI:	.asciiz "Valor de I: "
	strD:	.asciiz "Valor de D: "
	strH:	.asciiz	"Valor de H: "
	strL: 	.asciiz "L = "
	fltDiv:	.float 2
.text
.globl main
main:
	li $v0, 4
	la $a0, strS
	syscall
	li $v0, 6
	syscall
	mov.s $f1, $f0
	
	li $v0, 4
	la $a0, strI
	syscall
	li $v0, 6
	syscall
	mov.s $f2, $f0
	
	li $v0, 4
	la $a0, strD
	syscall
	li $v0, 6
	syscall
	mov.s $f3, $f0
	
	li $v0, 4
	la $a0, strH
	syscall
	li $v0, 6
	syscall
	mov.s $f4, $f0

	###################
	# 	$f1 = S
	#	$f2 = I
	#	$f3 = D
	#	$f4 = H
	###################
	l.s $f5, fltDiv
	div.s $f4, $f4, $f5
	mul.s $f5, $f1, $f2
	mul.s $f6, $f3, $f4
	div.s $f0, $f5, $f6 

	li $v0, 4
	la $a0, strL
	syscall
	li $v0, 2
	mov.s $f12, $f0
	syscall
	
	li $v0, 10
	syscall
.end main