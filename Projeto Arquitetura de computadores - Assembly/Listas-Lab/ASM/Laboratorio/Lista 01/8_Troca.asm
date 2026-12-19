.data
	strA:	.asciiz	"A: "
	strB:	.asciiz "\nB: "
	intA:	.word 0
	intB:	.word 0
.text
.globl main
main:
	li $v0, 4
	la $a0, strA
	syscall
	li $v0, 5
	syscall
	sw $v0, intA   

	li $v0, 4
	la $a0, strB
	syscall
	li $v0, 5
	syscall
	sw $v0, intB

	lw $t1, intA
	lw $t2, intB
	sw $t1, intB
	sw $t2, intA
	
	li $v0, 4
	la $a0, strA
	syscall
	li $v0, 1
	lw $a0, intA
	syscall
	
	li $v0, 4
	la $a0, strB
	syscall
	li $v0, 1
	lw $a0, intB
	syscall
		
	li $v0, 10
	syscall
.end main