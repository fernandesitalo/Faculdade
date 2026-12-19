.data 
	strDinh:	.asciiz "Dinheiro: " 
	str100: 	.asciiz " notas de 100.\n"
	str50: 		.asciiz " notas de 50.\n"
	str10: 		.asciiz " notas de 10.\n"
	str5: 		.asciiz " notas de 5.\n"
	str1: 		.asciiz " notas de 1.\n"
.text
.globl main
main:
	li $v0, 4
	la $a0, strDinh
	syscall 
	li $v0, 5
	syscall
	move $t1, $v0 
		
	divu $t2, $t1, 100 # $t2 = d/100
	rem $t8, $t1, 100  # $t8 = d % 100
	divu $t3, $t8, 50  # $t3 = $t8/50
	rem $t8, $t8, 50   # $t8 = $t8 % 50
	divu $t4, $t8, 10  # $t4 = $t8 / 10
	rem $t8, $t8, 10   # $t8 = $t4 % 10
	divu $t5, $t8, 5   # $t5 = $t8 / 5
	rem $t8, $t8, 5    # $t8 = $t8 % 5
	divu $t6, $t8, 1   # $t6 = $t8 / 1
	  
	
	# $f2 $f3 $f4 $f5 $f6 - IMPRESSÃO
	li $v0, 1
	move $a0, $t2 
	syscall
	li $v0, 4
	la $a0, str100
	syscall
	
	li $v0, 1
	move $a0, $t3 
	syscall
	li $v0, 4
	la $a0, str50
	syscall
		
	li $v0, 1
	move $a0, $t4 
	syscall
	li $v0, 4
	la $a0, str10
	syscall
	
	li $v0, 1
	move $a0, $t5 
	syscall
	li $v0, 4
	la $a0, str5
	syscall
	
	li $v0, 1
	move $a0, $t6 
	syscall
	li $v0, 4
	la $a0, str1
	syscall
	
	li $v0, 10
	syscall
.end main