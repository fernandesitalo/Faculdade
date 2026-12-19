section .data
	msg DB "Alocado 16 KB", 0xa
	l_msg equ $ - msg
		
section .bss

section .text

global _start
	
_start:
	mov eax, 45 ; Interrupção de alocação de memória
	mov ebx, 16384 ; Alocação de 16 KB
	int 0x80

	mov eax, 4
	mov ebx, 1
	mov ecx, msg
	mov edx, l_msg
	int 0x80

	jmp sair
sair:
	mov eax, 1
	mov ebx, 0
	int 0x80
