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
	

	li $t7, 19
	la $t3, vetAlgo
	add $t3, $t3, 30
	li $v0, 4
	la $a0, ($t3)
	syscall
			
	li $v0, 10
	syscall
	
.end main
