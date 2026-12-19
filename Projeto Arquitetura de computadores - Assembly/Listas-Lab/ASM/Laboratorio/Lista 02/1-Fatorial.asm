.data
	strMsn: .asciiz "Digite N:"
.text
.global main
main:
	li $v0, 4
	la $a0, strMsn
	syscall
	
	li $v0, 5
	syscall
	
	move $t1, $v0
	li $t0, 1
	
	beginLoop:
		mul $t0, $t0, $t1
		sub $t1, $t1, 1
		bgt $t1, 0, beginLoop
	
	move $a0, $t0
	li $v0, 1
	syscall
	
	li $v0, 10
	syscall
.end main