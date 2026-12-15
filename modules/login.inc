login proc
    mov account, 0

choose_account:
    mov dx, offset login_msg
    mov bl, '0'
    mov bh, '3'
    call read_digit
    cmp al, 0
    je login_done
    mov choice, al

    call read_pin
    cmp si, 4
    jne choose_account

    ; bx points to the pin for the selected account
    mov bx, offset user1_pin
    cmp choice, 1
    je check_pin
    mov bx, offset user2_pin
    cmp choice, 2
    je check_pin
    mov bx, offset admin_pin

check_pin:
    mov si, 0
    mov cx, 4
check_digit:
    mov al, typed_pin[si]
    cmp al, [bx + si]
    jne wrong_pin
    inc si
    loop check_digit

    mov al, choice
    mov account, al
login_done:
    ret

wrong_pin:
    mov dx, offset wrong_msg
    call print_msg
    jmp choose_account
login endp

read_pin proc
    mov dx, offset pin_msg
    call print_msg
    mov si, 0

next_digit:
    mov ah, 08h                ; read a key without displaying it
    int 21h
    cmp al, 1bh                ; escape cancels this login
    je pin_done
    cmp al, 08h                ; backspace removes the last digit
    je erase_digit
    cmp al, '0'
    jb next_digit
    cmp al, '9'
    ja next_digit

    mov typed_pin[si], al
    mov dl, '*'
    call print_char
    inc si
    cmp si, 4
    jb next_digit
pin_done:
    ret

erase_digit:
    cmp si, 0
    je next_digit
    dec si
    mov dx, offset erase_msg
    call print_msg
    jmp next_digit
read_pin endp
