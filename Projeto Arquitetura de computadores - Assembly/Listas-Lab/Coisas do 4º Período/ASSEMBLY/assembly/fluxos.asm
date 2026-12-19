section .data
	msg DB "FLUXO ALTERNATIVO"
	msg2 DB "FLUXO PRINCIPAL"
	l_m EQU $ - msg
	l_m2 EQU $ - msg2

section .bss

section .text

global _start

_start:
	mov bl, 8h
	and bl, 8h
	jnz outro
	mov ecx, msg2
	mov edx, l_m2
	mov eax, 4
	mov ebx, 1
	int 0x80	
	mov eax, 1
	mov ebx, 0
	int 0x80	
outro:
	mov ecx, msg
	mov edx, l_m
	mov eax, 4
	mov ebx, 1
	int 0x80			
	mov eax, 1
	mov ebx, 0
	int 0x80



