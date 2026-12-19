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
	add $t1, $t1, 1
	li $t2, 1
	
	beginLoop:
		li $v0, 1
		move $a0, $t2
		syscall
		
		li $v0, 4
		la $a0, strTab
		syscall
		 
		add $t2, $t2, 1
		blt $t2, $t1, beginLoop
		
	li $v0, 10
	syscall
.end main