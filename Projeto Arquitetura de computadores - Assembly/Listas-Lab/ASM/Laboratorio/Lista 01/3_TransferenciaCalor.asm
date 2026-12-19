#Exercício 03
#A seguinte fórmula é usada para determinar o calor transferido através de uma substância plana, 
#como uma parede, com seus dois lados mantidos em temperaturas diferentes: 
#Onde: q é a transferência de calor. k é a condutividade térmica da substância
#em Watts/m ° C. T2 é a temperatura mais alta de um lado da substância em ° C.
#T1 é a temperatura mais baixa do outro lado da parede em ° C.  d é a espessura 
#da substância em metros. Escrever um programa que permita ao usuário fornecer os
#valores para os parâmetros k, T1, T2 e d e em seguida calcule e escreva o valor de q.

.data
	strK: 	.asciiz		"Valor de K: "
	strT1:	.asciiz		"Valor de T1(Menor valor): "
	strT2:	.asciiz		"Valor de T2 (Maior valor): "
	strD:	.asciiz		"Valor de d: "
	strQ:	.asciiz		"Q = "
	fltInv:	.float 		-1
.text
.globl main
main:
	#k#####################
	li $v0, 4
	la $a0, strK
	syscall
	
	li $v0, 6
	syscall
	mov.s $f1, $f0
	#k#####################
	
	#T1#####################
	li $v0, 4
	la $a0, strT1
	syscall
	
	li $v0, 6
	syscall
	mov.s $f2, $f0
	#T1#####################
	
	#T2#####################
	li $v0, 4
	la $a0, strT2
	syscall
	
	li $v0, 6
	syscall
	mov.s $f3, $f0
	#T2#####################
	
	#D#####################
	li $v0, 4
	la $a0, strD
	syscall
	
	li $v0, 6
	syscall
	mov.s $f4, $f0
	#D#####################
	
	#calc##################
	sub.s $f0, $f3, $f2
	div.s $f0, $f0, $f4
	mov.s $f12, $f0
	mul.s $f1, $f1, $f5
	mul.s $f0, $f0, $f1
	#calc##################
	
	li $v0, 4
	la $a0, strQ
	syscall
	mov.s $f12, $f0
	li $v0, 2
	syscall	
				
	li $v0, 10
	syscall 	
.end main 