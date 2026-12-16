Login proc
    mov account, 0

choose_account:
    call ShowScreenTitle
    mov dx, offset login_msg
    mov bl, '0'
    mov bh, '3'
    call ReadDigit
    cmp al, 0
    je login_done
    mov choice, al

    call GetAccountIndex
    mov al, failed_pin_attempts[bx]
    cmp al, max_pin_attempts
    jae locked_account

    call ReadPin
    cmp si, 4
    jne cancel_login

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

    call ClearTypedPin
    call GetAccountIndex
    mov failed_pin_attempts[bx], 0
    mov al, choice
    mov account, al
login_done:
    ret

wrong_pin:
    call ClearTypedPin
    call GetAccountIndex
    inc failed_pin_attempts[bx]
    mov al, failed_pin_attempts[bx]
    cmp al, max_pin_attempts
    jae locked_account
    mov dx, offset wrong_msg
    jmp show_login_message

locked_account:
    mov dx, offset locked_msg

show_login_message:
    call PrintMessage
    call PauseScreen
    jmp choose_account

cancel_login:
    call ClearTypedPin
    jmp choose_account
Login endp

; Account numbers start at 1, so subtract 1 for the array index.
GetAccountIndex proc
    mov bh, 0
    mov bl, choice
    dec bx
    ret
GetAccountIndex endp

ClearTypedPin proc
    mov si, 0
    mov cx, 4
clear_pin_digit:
    mov typed_pin[si], 0
    inc si
    loop clear_pin_digit
    ret
ClearTypedPin endp

ReadPin proc
    mov dx, offset pin_msg
    call PrintMessage
    mov si, 0

next_digit:
    call ReadKeyWithoutEcho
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
    call PrintCharacter
    inc si
    cmp si, 4
    jb next_digit
pin_done:
    ret

erase_digit:
    cmp si, 0
    je next_digit
    dec si
    mov typed_pin[si], 0
    mov dx, offset erase_msg
    call PrintMessage
    jmp next_digit
ReadPin endp
