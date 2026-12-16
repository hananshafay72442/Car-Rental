Login proc
    mov account, 0

choose_role:
    call ClearTypedCode
    call ShowScreenTitle
    mov dx, offset login_header
    call PrintMessage
    mov dx, offset divider_msg
    call PrintMessage
    mov dx, offset login_rows
    call PrintMessage
    mov dx, offset divider_msg
    call PrintMessage
    mov dx, offset exit_row
    call PrintMessage

    mov dx, offset login_msg
    mov bl, '0'
    mov bh, '2'
    call ReadDigit
    cmp al, 0
    je login_done

    call ReadAccountId
    cmp choice, 0
    je choose_role

    call GetAccountIndex
    mov al, failed_pin_attempts[bx]
    cmp al, max_pin_attempts
    jae locked_account

    mov dx, offset pin_msg
    mov cx, 4
    mov bl, '*'
    call ReadCode
    cmp si, 4
    jne choose_role

    mov bx, offset user1_pin
    cmp choice, 1
    je check_pin
    mov bx, offset user2_pin
    cmp choice, 2
    je check_pin
    mov bx, offset admin_pin

check_pin:
    call CodeMatches
    cmp al, 0
    je wrong_pin

    call ClearTypedCode
    call GetAccountIndex
    mov failed_pin_attempts[bx], 0
    mov al, choice
    mov account, al
login_done:
    ret

wrong_pin:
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
    call ClearTypedCode
    call PrintMessage
    call PauseScreen
    jmp choose_role
Login endp

; al is the selected role. choice becomes the matching account number.
ReadAccountId proc
    mov choice, 1
    mov dx, offset user_id_msg
    cmp al, 1
    je enter_id
    mov choice, 3
    mov dx, offset admin_id_msg

enter_id:
    mov cx, 3
    mov bl, 0
    call ReadCode
    cmp si, 3
    jne cancel_id

    mov bx, offset admin_id
    cmp choice, 3
    je check_id

    mov bx, offset user1_id
    call CodeMatches
    cmp al, 1
    je id_done
    mov choice, 2
    mov bx, offset user2_id

check_id:
    call CodeMatches
    cmp al, 1
    je id_done
    mov dx, offset bad_id_msg
    call PrintMessage
    call PauseScreen
cancel_id:
    mov choice, 0
id_done:
    ret
ReadAccountId endp

; compare cx digits with the ID or PIN at bx. al = 1 for a match.
CodeMatches proc
    mov si, 0
check_digit:
    mov al, typed_code[si]
    cmp al, [bx + si]
    jne different_code
    inc si
    cmp si, cx
    jb check_digit
    mov al, 1
    ret
different_code:
    mov al, 0
    ret
CodeMatches endp

GetAccountIndex proc
    mov bh, 0
    mov bl, choice
    dec bx
    ret
GetAccountIndex endp

ClearTypedCode proc
    mov si, 0
    mov cx, 4
clear_digit:
    mov typed_code[si], 0
    inc si
    loop clear_digit
    ret
ClearTypedCode endp

; cx is the digit count. bl is 0 for an ID or '*' for a PIN.
ReadCode proc
    call PrintMessage
    mov si, 0
next_digit:
    call ReadKeyWithoutEcho
    cmp al, 1bh
    je code_done
    cmp al, 08h
    je erase_digit
    cmp al, '0'
    jb next_digit
    cmp al, '9'
    ja next_digit

    mov typed_code[si], al
    mov dl, al
    cmp bl, 0
    je display_digit
    mov dl, bl
display_digit:
    call PrintCharacter
    inc si
    cmp si, cx
    jb next_digit
code_done:
    ret

erase_digit:
    cmp si, 0
    je next_digit
    dec si
    mov typed_code[si], 0
    mov dx, offset erase_msg
    call PrintMessage
    jmp next_digit
ReadCode endp

; al holds the user account number stored in account or renter.
PrintUserId proc
    mov dx, offset user1_id
    cmp al, 1
    je display_id
    mov dx, offset user2_id
display_id:
    call PrintMessage
    ret
PrintUserId endp
