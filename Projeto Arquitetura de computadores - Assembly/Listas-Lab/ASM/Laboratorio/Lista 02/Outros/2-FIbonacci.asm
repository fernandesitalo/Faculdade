.data
	strMsn: .asciiz "Digite N:"
	strTab: .asciiz "\t"
.text
.global main
main:
	li $v0, 4
	la $a0, strMsn
	syscall
	
	li $v0, 5
	syscall
	
	move $t1, $v0
	li $t2, 1
	li $t3, 1
	
	li $t0, 1
	li $t4, 1
	
	li $v0, 1
	move $a0, $t4
	syscall
	li $v0, 4
	la $a0, strTab
	syscall
		
	
	beginLoop:
		beq $t1, 1, end
		li $v0, 1
		move $a0, $t4
		syscall
		li $v0, 4
		la $a0, strTab
		syscall
		
		blt $t0, 1, end 
		add $t4, $t2, $t3
		move $t2, $t3
		move $t3, $t4
		
		end:
		add $t0, $t0, 1
		blt $t0, $t1, beginLoop
	
	li $v0, 10
	syscall
.end main