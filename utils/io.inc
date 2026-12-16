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

draw_screen proc
    push ds
    mov ax, 0600h              ; clear the 80x25 text window
    mov bh, 07h
    xor cx, cx
    mov dx, 184fh
    int 10h
    mov ah, 02h                ; put the cursor at the top left
    xor bh, bh
    xor dx, dx
    int 10h
    pop ds
    mov dx, offset screen_title
    call print_msg
    mov dx, offset divider_msg
    call print_msg
    ret
draw_screen endp

read_key proc
read_console_key:
    mov ah, 08h
    int 21h
    cmp al, 0                  ; DOS returns extended keys in two reads
    jne console_key_done
    mov ah, 08h
    int 21h
    jmp read_console_key
console_key_done:
    ret
read_key endp

pause_screen proc
    mov dx, offset continue_msg
    call print_msg
    call read_key
    ret
pause_screen endp

; dx points to the prompt. bl and bh hold the lowest and highest keys.
read_digit proc
    push cx
    xor cx, cx
    call print_msg
read_menu_key:
    call read_key
    cmp al, 0dh
    je read_menu_key
    cmp al, bl
    jb invalid_key
    cmp al, bh
    ja invalid_key

    push dx
    push ax
    mov dl, al
    call print_char
    pop ax
    pop dx
    sub al, '0'
    pop cx
    ret

invalid_key:
    jcxz show_invalid_key
    jmp read_menu_key
show_invalid_key:
    inc cx
    push dx
    mov dx, offset invalid_msg
    call print_msg
    pop dx
    call print_msg
    jmp read_menu_key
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
