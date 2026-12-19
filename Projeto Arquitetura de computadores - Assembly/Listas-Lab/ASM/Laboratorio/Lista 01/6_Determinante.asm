.data
	strA11: .asciiz "Valode de A[1][1]: "
	strA12: .asciiz "Valode de A[1][2]: "
	strA21: .asciiz "Valode de A[2][1]: "
	strA22: .asciiz "Valode de A[2][2]: "
	strDet:	.asciiz "Det = " 
.text
.globl main
main:
	li $v0, 4
	la $a0, strA11
	syscall
	li $v0, 6
	syscall
	mov.s $f1, $f0
	
	li $v0, 4
	la $a0, strA12
	syscall
	li $v0, 6
	syscall
	mov.s $f2, $f0
	
	li $v0, 4
	la $a0, strA21
	syscall
	li $v0, 6
	syscall
	mov.s $f3, $f0
	
	li $v0, 4
	la $a0, strA22
	syscall
	li $v0, 6
	syscall
	mov.s $f4, $f0
	
	mul.s $f5, $f1, $f4
	mul.s $f6, $f2, $f3
	sub.s $f0, $f5, $f6
	
	li $v0, 4
	la $a0, strDet
	syscall
	li $v0, 2
	mov.s $f12, $f0
	syscall
	
	li $v0, 10
	syscall 
.end main