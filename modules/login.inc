login proc
    mov account, 0

choose_account:
    call draw_screen
    mov dx, offset login_msg
    mov bl, '0'
    mov bh, '0' + ACCOUNT_COUNT
    call read_digit
    cmp al, 0
    je login_done
    mov choice, al

    mov dx, offset pin_msg
    call read_pin
    cmp si, PIN_LENGTH
    jne cancel_login

    call selected_pin
    call pin_matches
    jne wrong_pin

    call clear_typed_pin
    call selected_account_index
    mov failed_pin_attempts[bx], 0
    mov al, choice
    mov account, al
login_done:
    ret

wrong_pin:
    call clear_typed_pin
    call selected_account_index
    inc failed_pin_attempts[bx]
    cmp failed_pin_attempts[bx], MAX_PIN_ATTEMPTS
    jb show_wrong_pin

    mov failed_pin_attempts[bx], 0
    mov dx, offset cooldown_msg
    call print_msg
    call wait_for_pin_retry
    jmp choose_account

show_wrong_pin:
    mov dx, offset wrong_msg
    call print_msg
    call pause_screen
    jmp choose_account

cancel_login:
    call clear_typed_pin
    jmp choose_account
login endp

; Convert the selected account number to a zero-based index in BX.
selected_account_index proc
    xor bx, bx
    mov bl, choice
    dec bx
    ret
selected_account_index endp

; Return a pointer to the selected account's four-byte PIN in BX.
selected_pin proc
    call selected_account_index
    shl bx, 1
    mov bx, account_pins[bx]
    ret
selected_pin endp

wait_for_pin_retry proc
    call read_minute_clock
    mov bx, ax
check_retry_clock:
    int 28h                    ; yield to DOS while waiting
    call read_minute_clock
    sub ax, bx
    jnc check_retry_delay
    add ax, 6000               ; account for a minute boundary
check_retry_delay:
    cmp ax, PIN_COOLDOWN_SECONDS * 100
    jb check_retry_clock

    xor bx, bx                 ; standard input handle
    mov ax, 4400h              ; get device information
    int 21h
    jc retry_ready
    and dl, 81h                ; character device with the standard input bit
    cmp dl, 81h
    jne retry_ready
    mov ax, 0c00h              ; discard queued console keys
    int 21h
retry_ready:
    ret
wait_for_pin_retry endp

; Return the number of hundredths of a second into the current minute.
read_minute_clock proc
    mov ah, 2ch
    int 21h
    mov al, dh
    mov ah, 100
    mul ah
    xor dh, dh
    add ax, dx
    ret
read_minute_clock endp

; Compare all four bytes. ZF is set only when both words match.
pin_matches proc
    mov ax, word ptr typed_pin
    xor ax, [bx]
    mov dx, word ptr typed_pin[2]
    xor dx, [bx+2]
    or ax, dx
    ret
pin_matches endp

clear_typed_pin proc
    mov word ptr typed_pin, 0
    mov word ptr typed_pin[2], 0
    ret
clear_typed_pin endp

; DX points to the prompt. SI returns the number of digits entered.
read_pin proc
    call clear_typed_pin
    call print_msg
    mov si, 0

next_digit:
    call read_key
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
    cmp si, PIN_LENGTH
    jb next_digit
pin_done:
    ret

erase_digit:
    cmp si, 0
    je next_digit
    dec si
    mov typed_pin[si], 0
    mov dx, offset erase_msg
    call print_msg
    jmp next_digit
read_pin endp
