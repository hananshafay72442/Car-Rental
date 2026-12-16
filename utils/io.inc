PrintMessage proc
    mov ah, 09h
    int 21h
    ret
PrintMessage endp

PrintCharacter proc
    mov ah, 02h
    int 21h
    ret
PrintCharacter endp

ShowScreenTitle proc
    mov ax, 0003h              ; clear the screen in 80-column text mode
    int 10h
    mov dx, offset screen_title
    call PrintMessage
    mov dx, offset divider_msg
    call PrintMessage
    ret
ShowScreenTitle endp

ReadKeyWithoutEcho proc
read_console_key:
    mov ah, 08h                ; read a key into AL without showing it
    int 21h
    cmp al, 0                  ; DOS returns extended keys in two reads
    jne console_key_done
    mov ah, 08h
    int 21h
    jmp read_console_key
console_key_done:
    ret
ReadKeyWithoutEcho endp

PauseScreen proc
    mov dx, offset continue_msg
    call PrintMessage
    call ReadKeyWithoutEcho
    ret
PauseScreen endp

; dx points to the prompt. bl and bh hold the lowest and highest keys.
ReadDigit proc
    push cx
    mov cx, 0
    call PrintMessage

read_menu_key:
    mov ah, 01h
    int 21h
    cmp al, 0                  ; skip the second byte of an extended key
    jne check_menu_digit
    mov ah, 01h
    int 21h
    jmp read_menu_key

check_menu_digit:
    cmp al, 0dh
    je read_menu_key
    cmp al, bl
    jb invalid_key
    cmp al, bh
    ja invalid_key

    sub al, '0'
    pop cx
    ret

invalid_key:
    cmp cx, 0
    jne read_menu_key
    inc cx
    push dx
    mov dx, offset invalid_msg
    call PrintMessage
    pop dx
    call PrintMessage
    jmp read_menu_key
ReadDigit endp

; al holds the amount in thousands. for example, 12 means Rs. 12,000.
PrintMoney proc
    mov bl, al
    mov dx, offset rs_msg
    call PrintMessage

    cmp bl, 10
    jb print_ones

    ; each subtraction of 10 adds one to the tens digit
    mov dl, '0'
count_tens:
    sub bl, 10
    inc dl
    cmp bl, 10
    jae count_tens
    call PrintCharacter

print_ones:
    mov dl, bl
    add dl, 30h
    call PrintCharacter
    mov dx, offset zeros_msg
    call PrintMessage
    ret
PrintMoney endp
