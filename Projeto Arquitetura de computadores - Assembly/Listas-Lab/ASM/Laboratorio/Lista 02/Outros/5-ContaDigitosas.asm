.data
	vetDig: 	.word 		0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	strMsnN: 	.asciiz 	"Digite N: "
	strMsn: 	.asciiz 	"Digite Numero: "
	strTab: 	.asciiz 	"\t"
	strEnter: 	.asciiz 	"\n"
.text
.global main
main:
	li $v0, 4
	la $a0, strMsnN
	syscall
	
	li $v0, 5
	syscall
	move $t1, $v0
	
	li $v0, 4
	la $a0, strMsn
	syscall
	
	li $v0, 5
	syscall
	move $t2, $v0
	
	li $t0, 0
	li $t3, 1
	li $t4, 10
	
	beginLoop:
		move $t5, $t2
		rem $t5, $t5, $t4 
		div $t5, $t5, $t3 
		mul $t5, $t5, 4
		la $t6, vetDig
		add $t6, $t6, $t5
		lw $t7, ($t6)
		add $t7, $t7, 1
		sw $t7, ($t6)
		
		mul $t3, $t3, 10
		mul $t4, $t4, 10
		
		add $t0, $t0, 1
		blt $t0, $t1, beginLoop
	
	li $t0, 0
	la $t1, vetDig

	beginLoop2:
		move $a0, $t0
		li $v0, 1
		syscall
		
		li $v0, 4
		la $a0, strTab
		syscall
		
		lw $a0, ($t1)
		li $v0, 1
		syscall
		
		li $v0, 4
		la $a0, strEnter
		syscall
		
		add $t1, $t1, 4
		add $t0, $t0, 1 
		blt $t0, 10, beginLoop2	
	
	li $v0, 10
	syscall
.end main
