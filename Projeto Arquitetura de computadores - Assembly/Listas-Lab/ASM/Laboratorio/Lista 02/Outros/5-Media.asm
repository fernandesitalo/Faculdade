.data
	strMsnN: .asciiz "Digite N:"
	strMsnB: .asciiz "Valor["
	strMsnC: .asciiz "] = "
	strMsnM: .asciiz "Media = "
.text
.global main
main:
	li $v0, 4
	la $a0, strMsnN
	syscall
	
	li $v0, 5
	syscall
	
	move $t1, $v0
	
	li $t0, 0
	li $t3, 0
	
	beginLoop:
		li $v0, 4
		la $a0, strMsnB
		syscall		
		
		li $v0, 1
		move $a0, $t0
		syscall
		
		li $v0, 4
		la $a0, strMsnC
		syscall		
		
		li $v0, 5
		syscall
		
		move $t2, $v0
		
		add $t3, $t2, $t3	
		add $t0, $t0, 1
		blt $t0, $t1, beginLoop
		
	div $t3, $t3, $t1
			
	li $v0, 4
	la $a0, strMsnM
	syscall
	
	li $v0, 1
	move $a0, $t3
	syscall
	
	li $v0, 10
	syscall
.end main