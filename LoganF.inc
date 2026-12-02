; LoganF
; Craps library

.data
;printing
bufsize = 80
buffer byte bufsize dup(0), 0
entr byte 0Dh, 0Ah

winText byte "Winner!! New ", 0		
loseText byte "Sorry, you lose!! New ", 0			
brokeText byte "You're Broke!", 0
pushText byte "PUSH!! ", 0
mmPrompt byte "(N) for new game, (L) for load account, (Q) to quit (CAPS): ", 0
usernamePrompt byte "Please enter your username to access your account, or (Q) to quit (CAPS): ", 0
newUser byte "What would you like your username to be? ", 0	
gmPrompt byte "(P) to play, (S) to save and go to main menu (CAPS): ", 0
betPrompt byte "How much will you be betting (1 - amount in bank): ", 0				
savePrompt byte "Game saved, (M) to go to main menu, (Q) to quit (CAPS): ", 0

;dice roll information
DiceText byte "Dice rolled a ", 0											
Total byte "Total: ", 0	
totalVal Dword ?

;menu prompt case tables
Menuinput byte 16 DUP(?)

MainTable byte 'N'
Dword createSave
MEntrySize = ($-MainTable)
byte 'L'
Dword loadSave
byte 'Q'
Dword quit
MNumberOfEntries = ($-Maintable)/MEntrySize

GameTable byte 'P'
Dword play
GEntrySize  = ($-GameTable)
byte 'S'
Dword saveGame
GNumberOfEntries = ($-Gametable)/GEntrySize

SaveTable byte 'M'
Dword mainMenu
SEntrySize  = ($-SaveTable)
byte 'Q'
Dword quit
SNumberOfEntries = ($-SaveTable)/SEntrySize

;Handles 
filehandle DWORD ?
outHandle Handle ?
inHandle Handle ?
bytesRead DWORD ?
bytesWritten Dword 0

;misc
username byte bufsize dup(0), 0
bet Dword 10
bank Dword 100
DeleteFileA PROTO, lpFileName:PTR BYTE
len Dword ?



.code
;----------------------------------------- saveing V
;when first loading ask if they would like to create new save, load old save, or quit
;if quit isn't selected, end by going to gameMenu
mainMenu proc
again:
	mov ecx, offset mmPrompt
	mov len, 60
	call menuPrompt

	mov ecx, MNumberOfEntries	
	mov ebx, offset MainTable	
	mov al, MenuInput
	
parse:							
	cmp al, [ebx]
	jne NotEqual

	call near PTR [ebx+1]
	jmp en
NotEqual:
	add ebx, Gentrysize
	loop parse

	jmp again
en:
	ret
mainMenu endp

;create a new file with inputted name and acount value 100
createSave proc
redo:
	mov ecx, offset newUser
	mov len, 41
	call usernameInput

	invoke CreateFile,	
	addr username,
	Generic_Read OR GENERIC_WRITE,	
	DO_NOT_SHARE,
	NULL,
	Create_New,
	FILE_ATTRIBUTE_NORMAL,
	0 

	cmp eax, INVALID_HANDLE_VALUE
	je redo		

	mov filehandle, eax	

	Invoke setfilepointer,filehandle,0,0,File_Begin
	mov bank, 100
	INVOKE WriteFile,
	filehandle,
	addr bank, 
	4,
	ADDR bytesWritten,
	0 
	ret
createSave endp

;open the inputted acount, if doesn't exist, reprompt
loadSave proc
redo:
	mov ecx, offset usernamePrompt
	mov len, 74
	call usernameInput

	mov ebx, offset username
	cmp [ebx], byte ptr 'Q'
	jne notQuit
	cmp [ebx+1], byte ptr 0
	je leav

notQuit:
	invoke CreateFile,
	addr username,
	Generic_Read OR GENERIC_WRITE,	
	DO_NOT_SHARE,
	NULL,
	OPEN_EXISTING,
	FILE_ATTRIBUTE_NORMAL,
	0 


	cmp eax, INVALID_HANDLE_VALUE
	je redo		

	mov filehandle, eax	

	Invoke setfilepointer,filehandle,0,0,File_Begin

	iNVOKE ReadFile,
	filehandle,
	ADDR bank,			 
	4,	 		 
	ADDR bytesRead, 0
	jmp after

leav:
	call quit
after:

	ret
loadSave endp

;save current account value to the account file
saveGame proc
	Invoke setfilepointer,filehandle,0,0,File_Begin

	INVOKE WriteFile,
	filehandle,
	ADDR bank, 
	4,
	ADDR bytesWritten,0 

	invoke CloseHandle, filehandle
again:	
	mov ecx, offset savePrompt
	mov len, 56
	call menuPrompt

	mov ecx, SNumberOfEntries	
	mov ebx, offset SaveTable	
	mov al, MenuInput
	
parse:							
	cmp al, [ebx]
	jne NotEqual

	call near PTR [ebx+1]
	jmp en
NotEqual:
	add ebx, Gentrysize
	loop parse

	jmp again
en:
	ret
saveGame endp


;------------------------------playing V
;ask the user if they want to play, or to save 
gameMenu proc
again:
	mov ecx, offset gmPrompt
	mov len, 53
	call MenuPrompt

	mov ecx, GNumberOfEntries	
	mov ebx, offset GameTable	
	mov al, MenuInput
	
parse:							
	cmp al, [ebx]
	jne NotEqual

	call near PTR [ebx+1]
	jmp en
NotEqual:
	add ebx, Gentrysize
	loop parse

	jmp again
en:
	ret
gameMenu endp

;make your bet, roll dice twice, & calculate the total
play proc
	;bet makeing
	call betInput

	call roll
	mov totalval, eax
	call roll
	add totalval, eax
	mov eax, totalval
	call totalPrint
	call calculateResult
	ret
play endp


roll proc						; simulates a roll of a d6
	mov eax, 6
	call randomRange
	inc eax
	call printDice
	ret
roll endp


calculateResult proc

	cmp totalVal, 7
	je win
	cmp totalVal, 11
	je win
	cmp totalVal, 2
	je lose
	cmp totalVal, 3
	je lose
	cmp totalVal, 12
	je lose
	
	call proccess_Tie
	jmp done
win:  
	call proccess_Win
	jmp done
lose:
	call proccess_Lose
done:
	ret
calculateResult endp

;if the combined roll value =7 or =11, add bet amount to acount
proccess_Win proc
	mov eax, bet
	add bank, eax

	mov eax, lightgreen + (black * 16)
	call setTextColor

	INVOKE WriteConsole,
	outHandle,			 
	ADDR winText,		 
	13,					 
	ADDR bytesWritten,0	 

	mov eax, bank
	call totalprint

	ret
proccess_Win endp

;if combined roll value =2, =3, =12. subtract bet amount from acount
;if acount becomes <=0 send to bankrupt
proccess_Lose proc
	mov eax, bet
	sub bank, eax

	mov eax, red + (black * 16)
	call setTextColor

	INVOKE WriteConsole,
	outHandle,			 
	ADDR loseText,		 
	22,					 
	ADDR bytesWritten,0	 

	mov eax, bank
	call totalprint

	cmp bank, 0
	jg re
	call bankrupt
re:
	ret
proccess_Lose endp

; if combined roll does not result in win or lose
proccess_Tie proc

	mov eax, cyan + (black * 16)
	call setTextColor

	INVOKE WriteConsole,
	outHandle,			 
	ADDR pushText,		 
	7,					 
	ADDR bytesWritten,0	 

	call newLine
	ret
proccess_Tie endp

;---------------------------------------- Prompts

; asks for input for menu prompts, saves input into Menuinput
menuPrompt proc
	pushad
	call newLine
	popad

	mov eax, white + (black * 16)
	call setTextColor

	INVOKE WriteConsole,
	outHandle,			 
	ecx,		 
	len,					 
	ADDR bytesWritten,0	 

	invoke readconsole,
	inHandle,
	addr Menuinput, 
	16, 
	addr bytesread,
	0

	invoke FlushConsoleInputBuffer, inHandle

	ret
menuPrompt endp

; asks for a username and takes in a username
usernameInput proc
	pushad
	call newLine
	popad

	INVOKE WriteConsole,
	outHandle,			 
	ecx,		 
	len,					 
	ADDR bytesWritten,0	 

	invoke readconsole,
	inHandle,
	addr username, 
	bufSize, 
	addr bytesread,
	0
	;remove carrige reture line function from end of username so it can be found
	mov edi, offset username
	mov ecx, bytesRead
	sub ecx, 2
	mov byte ptr [edi+ecx], 0

	invoke FlushConsoleInputBuffer, inHandle
	ret
usernameInput endp

;asks user for amount to bet, converts input into number, and saves to bet
betInput proc
again:
	INVOKE WriteConsole,
	outHandle,			 
	addr betPrompt,		 
	51,					 
	ADDR bytesWritten,0	 

	invoke readconsole,
	inHandle,
	addr buffer, 
	bufSize, 
	addr bytesread,
	0

	call asciiToNum

	cmp eax, 1
	jl again
	cmp eax, bank
	jg again

	mov bet, eax

	invoke FlushConsoleInputBuffer, inHandle
	call newLine

	ret
betInput endp


; -------------------------------------------------------support functions
;eax contains total for this
totalPrint proc
	push eax

	INVOKE WriteConsole,
	outHandle,			 
	ADDR Total,		 
	7,					 
	ADDR bytesWritten,0	 

	pop eax
	call numToAscii
	ret
totalPrint endp

;print the value of the rolled dice
;eax contains total for this
printDice proc
	push eax
	INVOKE WriteConsole,
	outHandle,			 
	ADDR DiceText,		 
	14,					 
	ADDR bytesWritten,0	 
	pop eax
	call numtoAscii

	ret
printDice endp


newLine proc
INVOKE WritecONSOLE,
outHandle,
ADDR entr, 
2,
ADDR bytesWritten,
0 
ret
newLine endp

;converts numbers to a printable ascii by adding '0' to each digit
numToAscii proc
	pushad
	mov ecx, 0
	mov ebx, 10
	mov edi, OFFSET buffer

L1:
	mov edx, 0
	div ebx
	add dl, '0'
	push edx
	inc ecx
	cmp eax, 0
	jne L1

L2: 
	pop edx
	mov [edi], dl
	inc edi
	loop L2

	mov ecx, edi
	sub ecx, offset buffer

	INVOKE WriteConsole,
	outHandle,
    ADDR buffer,
    ecx,               
    ADDR bytesWritten,
    0

	call newLine
	popad
	ret
numToAscii endp

asciiToNum proc
	mov esi, offset buffer
	mov eax, 0
L1:
	movzx ebx, byte ptr [esi]
	cmp bl, '0'
	jb en
	cmp bl, '9'
	ja en

	sub bl, '0'
	mov edx, eax
	mov ecx, 9		
mulLoop:
	add eax, edx
	loop mulLoop
	add eax, ebx
	inc esi
	jmp L1
en:
	ret
asciiToNum endp


;take the handles from main and store them in library
passOut proc
	mov outHandle, eax
	ret
passOut endp

passIn proc
	mov inHandle, eax
	ret
passIn endp

;print lost statement, then return to saveMenu
bankrupt proc
	invoke closeHandle, filehandle
	invoke DeleteFileA, addr username

	INVOKE WriteConsole,
	outHandle,			 
	ADDR brokeText,		 
	13,					 
	ADDR bytesWritten,
	0

	CALL newLine
	jmp start
	ret
bankrupt endp

quit proc
	jmp conclusion
	ret
quit endp
