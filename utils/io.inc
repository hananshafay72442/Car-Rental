print_msg proc
    mov ah, 09h
    int 21h
    ret
print_msg endp

print_char proc
    mov ah, 02h
    int 21h
    ret
print_char endp

; dx points to the prompt. bl and bh hold the lowest and highest keys.
read_digit proc
ask_again:
    call print_msg
    mov ah, 01h
    int 21h
    cmp al, 0dh
    je ask_again
    cmp al, bl
    jb invalid_key
    cmp al, bh
    ja invalid_key

    sub al, 30h
    ret

invalid_key:
    push dx
    mov dx, offset invalid_msg
    call print_msg
    pop dx
    jmp ask_again
read_digit endp

; al holds the amount in thousands. for example, 12 means Rs. 12,000.
print_money proc
    mov bl, al
    mov dx, offset rs_msg
    call print_msg

    cmp bl, 10
    jb print_ones

    ; each subtraction of 10 adds one to the tens digit
    mov dl, '0'
count_tens:
    sub bl, 10
    inc dl
    cmp bl, 10
    jae count_tens
    call print_char

print_ones:
    mov dl, bl
    add dl, 30h
    call print_char
    mov dx, offset zeros_msg
    call print_msg
    ret
print_money endp
