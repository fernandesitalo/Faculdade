section .bss
	numero resb 100
	tamNumero equ $- numero
	
section .data
	mensagem db "Digite um Numero: ",endl
	tamMensagem equ $- mensagem
	
	MsgPar db "É par!",endl
	tamMsgPar equ $- MsgPar
	
	MsgImpar db "É impar!",endl
	tamMsgImpar equ $- MsgImpar	
	


endl equ 10		; constante 



global main

main:

	; -------------- impressão da mensagem --------
	mov ebx,1
	mov eax,4
	mov edx,tamMensagem
	mov ecx,mensagem
	int 0x80
	
	
	; ---------------- leitura do Numero -----------
	mov edx,tamNumero
	mov ecx,numero
	mov ebx,0
	mov eax,3
	int 0x80
	
	
	
	
	;qtd de caracteres digitados estará em eax
	
	
	
	; pega o ultimo digito do numero digitado
	sub eax,2					; 				
	jl main	
	
	mov esi,numero				; se negativo, chama a main
	add esi,eax					; move o valor de eax para esi .: copia
	mov ebx,2					; divisor
	mov edx,0					; dividendo 1
	mov eax,[esi]				; dividendo 2
	div ebx						; efetua divisao
	
	cmp edx,0					; comapara com zero o resto da divisao
	

	
	jz PAR						; se é 0, entao e par
	jmp IMPAR					; se nao e impar

	
	
	
	PAR:
		mov ecx,MsgPar
		mov edx,tamMsgPar
		
	IMPAR:
		mov ecx,MsgImpar
		mov edx,tamMsgImpar
	
	
	mov ebx,1
	mov eax,4	
	int 0x80
	
	mov ebx, 0
	mov eax,1							; Serviço (exit), de paramentro 1
	int 0x80							; Executa ação prevista(exit)
