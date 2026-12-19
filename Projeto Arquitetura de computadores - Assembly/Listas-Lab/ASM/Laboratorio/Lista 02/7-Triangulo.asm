.data
	strN: 		.asciiz 	"Digite N: "
	strTab: 	.asciiz 	"\t"
	strEnter: 	.asciiz 	"\n"
.text
.global main
main:
	li $v0, 4
	la $a0, strN
	syscall
	
	li $v0, 5
	syscall
	move $t0, $v0 
	
	li $t1, 1
	move $t5, $t0
	add $t5, $t5, 1
	
	beginLoop1:
		move $t2, $t1
		sub $t2, $t2, 1
		mul $t2, $t2, $t1
		add $t2, $t2, 2
		div $t2, $t2, 2
		
		move $t3, $t2
		move $t4, $t2
		add $t4, $t4, $t1
		
		beginLoop2:
			li $v0, 1
			move $a0, $t3
			syscall
			
			li $v0, 4
			la $a0, strTab
			syscall	
			
			add $t3, $t3, 1
			blt $t3, $t4, beginLoop2
			
		li $v0, 4
		la $a0, strEnter
		syscall
		
		add $t1, $t1, 1
		blt $t1, $t5, beginLoop1 	
				
	li $v0, 10
	syscall
	
.end main
