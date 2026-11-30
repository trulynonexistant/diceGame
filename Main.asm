; Craps
; *************

.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword
INCLUDE Irvine32.inc

.data
;printing
bufsize = 80
buffer byte bufsize dup(?), 0

winText byte "Winner!! New Total: $", 0												;21 long
loseText byte "Sorry, you lose!! New Total: $", 0									;30 long
	brokeText byte "You’re Broke!", 0
pushText byte "PUSH!! Total: $", 0													;15 long
mmPrompt byte "(N) for new game, (L) for load account, (Q) to quit: ", 0
	usernamePrompt byte "Please enter your username to access your account: ", 0
	newUsername byte "What would you like your username to be? ", 0		
gmPrompt byte "(P) to play, (S) to save: ", 0
	betPrompt byte "How much will you be betting: $", 0								;31 long
	savePrompt byte "Game saved, (M) to go to main menu, (Q) to quit: ", 0

;dice roll information
total byte 0
Dice1 byte 9, "Die #1: ", 0															;8 long
Dice2 byte 9, "Die #2: ", 0															;8 long
DiceTotal byte 9, "Total: ", 0														;7 long

;for win, loss, or push casetable
CaseTable byte 2
Dword proccess_Lose
EntrySize = ($-CaseTable)
Byte 3
Dword proccess_Lose
Byte 12
Dword proccess_Lose
Byte 7
Dword proccess_Win
Byte 11
Dword proccess_Win
NumberOfEntries = ($-casetable)/EntrySize

;Handles 
filehandle DWORD ?
inHandle Handle ?
outHandle Handle ?

input Dword ?
bytesRead DWORD ?
bytesWritten Dword 0

;file information
username byte 75 dup(?), 0
fileExtention byte ".txt"
fileName byte 80 dup(?), 0

;misc
bet Dword 10
bank Dword 100

.code
main proc
	INVOKE GetStdHandle, STD_OUTPUT_HANDLE
	mov outHandle,eax

	invoke getstdhandle, std_input_handle
	mov inHandle, eax

	call saveMenu

	call randomize

	call gameMenu

conclusion::
	invoke ExitProcess,0
main endp




;------------------------------playing V
;ask the user for how much they would like to bet, or to save and quit
gameMenu proc

	call gameMenuPrompt

	;save value to bet
	;start game
	;jmp conclusion
	ret
gameMenu endp

;simulate rolling of 2 dice 
rollBothDice proc
	call roll
	mov ebx, eax
	call roll
	add ebx, eax
	mov total, al

	call calculateResult
	ret
rollBothDice endp


roll proc						; simulates a roll of a d6
	mov eax, 6
	call randomRange
	inc eax
	ret
roll endp


calculateResult proc
	mov ecx, numberOfEntries	
	mov ebx, offset caseTable

L1:
	cmp al, [ebx]
	jne notEqual

	call near PTR [ebx+1]

notEqual: 
	add ebx, EntrySize
	loop L1

	call proccess_Tie
	ret
calculateResult endp

;if the combined roll value =7 or =11, add bet amount to acount
proccess_Win proc
	;access the file
	;add bet to amount in file

	ret
proccess_Win endp

;if combined roll value =2, =3, =12. subtract bet amount from acount
;if acount becomes <=0 send to bankrupt
proccess_Lose proc
	ret
proccess_Lose endp

; if combined roll does not result in win or lose
proccess_Tie proc
	ret
proccess_Tie endp

;----------------------------------------- saveing V
;when first loading ask if they would like to create new save, load old save, or quit
;if quit isn't selected, end by going to gameMenu
saveMenu proc
	ret
saveMenu endp

;create a new file with inputted name and acount value 100
createSave proc
	ret
createSave endp

;open the inputted acount, if doesn't exist, reprompt
loadSave proc
	ret
loadSave endp

;save current account value to the account file
saveGame proc
	ret
saveGame endp

;---------------------------------------- support procedures

;print lost statement, then return to saveMenu
bankrupt proc

	ret
bankrupt endp

;print the value of the rolled dice
printDice proc
	ret
printDice endp


gameMenuPrompt proc

	INVOKE WriteConsole,
	outHandle,			 
	ADDR gmPrompt,		 
	26,					 
	ADDR bytesWritten,0	 
	ret

	invoke readconsole,
	inHandle,
	addr buffer, 
	bufsize, 
	addr bytesread,
	0

	ret
gameMenuPrompt endp

end main
