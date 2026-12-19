#Exercício 01
#Escrever, compilar e executar um programa MIPS para calcular e escrever a resistência de um circuito em série constituído por 12 
#resistores de 56 ohm, 20 resistores de 39 ohm, 32 resistores de 27 ohm e 27 resistores de 15 ohms. A resistência total de um 
#circuito em série é a soma de todas as resistências individuais. 

.data
#variaveis
	strMns: 	.asciiz "Resistencia equivalente: "
	intRestEqui:	.word 0
.text
.globl main
main:
	#$t1 = 12 * 56
	li $t8, 12
	li $t9, 56 
	mul $t1, $t8, $t9
	
	#$t2 = 20 * 39
	li $t8, 20
	li $t9, 39  
	mul $t2, $t8, $t9
	
	#$t3 = 32 * 27
	li $t8, 32
	li $t9, 27  
	mul $t3, $t8, $t9
	
	#$t4 = 27 * 15
	li $t8, 27
	li $t9, 15  
	mul $t4, $t8, $t9
	
	# $t0 = $t1 + $t2
	add $t0, $t1, $t2
	# $t0 = $t0 + $t3
	add $t0, $t0, $t3
	# $t0 = $t0 + $t4
	add $t0, $t0, $t4
	
	sw $t0, intRestEqui
	
	#Print mns
	li $v0, 4
	la $a0, strMns
	syscall
	
	#print intRestEqui
	li $v0, 1
	lw $a0, intRestEqui
	syscall 
	
	li $v0, 10
	syscall
	
.end main	