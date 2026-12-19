.data 
.text
.globl main
main:
	#lendo x
	li $v0, 5
	syscall
	move $t1, $v0
	
	#lendo y
	li $v0, 5
	syscall
	move $t2, $v0
	
	li $t3, 1
	sllv $t3, $t3, $t2
	mul $t0, $t3, $t1 
	
	li $v0, 1
	move $a0, $t0 
	syscall
	
	li $v0, 10
	syscall
.end main