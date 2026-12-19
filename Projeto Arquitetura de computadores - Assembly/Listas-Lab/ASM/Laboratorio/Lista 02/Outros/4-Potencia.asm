.data
	strMsnA: .asciiz "Digite A:"
	strMsnB: .asciiz "Digite B:"
.text
.global main
main:
	li $v0, 4
	la $a0, strMsnA
	syscall
	
	li $v0, 5
	syscall
	
	move $t1, $v0
	
	li $v0, 4
	la $a0, strMsnB
	syscall
	
	li $v0, 5
	syscall
	
	move $t2, $v0
	
	li $t3, 0
	li $t0, 1
	
	beginLoop:
		mul $t0, $t1, $t0	
		add $t3, $t3, 1
		blt $t3, $t2, beginLoop
		
	li $v0, 1
	move $a0, $t0
	syscall
	
	li $v0, 10
	syscall
.end main