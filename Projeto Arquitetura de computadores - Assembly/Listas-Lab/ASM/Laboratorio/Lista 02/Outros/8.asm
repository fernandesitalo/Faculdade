.data
	strN: 		.asciiz 	"Digite valor: "
	vetAlgo: 	.asciiz 	"I", "IV", "V", "IX", "X", "XL", "L", "XC", "C", "CD", "D", "CM", "M"
	vetNum: 	.word 		1, 4, 5, 9, 10, 40, 50, 90, 100, 400, 500, 900, 1000
.text
.global main
main:
	li $v0, 4
	la $a0, strN
	syscall
	
	li $v0, 5
	syscall
	move $t0, $v0 
	
	li $t1, 12
	li $t5, 30
			
	beginLoop:
		la $t3, vetNum
		mul $t6, $t1, 4
		add $t3, $t3, $t6
		lw $t4, ($t3)
		bgt $t0, $t4, maiorIgual
		beq $t0, $t4, maiorIgual
		j caseElse
		maiorIgual:
			la $t6, vetAlgo
			add $t3, $t5, $t6
			li $v0, 4
			la $a0, ($t3)
			syscall
			sub $t0, $t0, $t4
			j fim
		caseElse:
			rem $t7, $t1, 2
			beq $t7, 0, sub2
			j caseElse2
			sub2:
				sub $t5, $t5, 3
				j continue
			caseElse2:
				sub $t5, $t5, 2
				j continue
			continue:	
			sub $t1, $t1, 1
			j fim 
		fim:
			bgt $t0, 0, beginLoop 	
			
	li $v0, 10
	syscall
	
.end main
