; al is the selected car id. si is its array index.
select_car proc
    mov bl, '0'
    mov bh, '4'
    call read_digit
    cmp al, 0
    je no_car

    ; car 1 is at index 0, car 2 is at index 1
    mov ah, 0
    mov si, ax
    dec si
no_car:
    ret
select_car endp

print_name proc
    ; each name address takes two bytes, so the offsets are 0, 2, 4, 6
    mov bx, si
    add bx, bx
    mov dx, car_names[bx]
    call print_msg
    ret
print_name endp

show_cars proc
    mov dx, offset header_msg
    call print_msg
    mov bx, offset customer_divider
    cmp account, ADMIN_ACCOUNT
    jne start_car_rows
    mov dx, offset renter_header
    call print_msg
    mov bx, offset divider_msg

start_car_rows:
    push bx                    ; reuse the table divider after the last row
    mov dx, bx
    call print_msg
    mov si, 0
    mov cx, 4

next_car:
    mov dx, offset row_msg
    call print_msg
    mov dx, si
    add dl, '1'
    call print_char
    mov dx, offset gap_msg
    call print_msg
    call print_name

    mov dx, offset rate_gap
    call print_msg
    mov al, rates[si]
    call print_money
    mov dx, offset table_gap
    call print_msg

    cmp renter[si], 0
    je show_free
    mov dx, offset rented_msg
    mov bx, offset rented_renter_gap
    cmp pending[si], 0
    je show_status
    mov dx, offset pending_msg
    mov bx, offset pending_renter_gap

show_status:
    call print_msg
    cmp account, ADMIN_ACCOUNT
    jne finish_row
    mov dx, bx
    call print_msg
    mov dx, offset user_label
    call print_msg
    mov dl, renter[si]
    add dl, 30h
    call print_char
    jmp finish_row

show_free:
    mov dx, offset free_msg
    call print_msg
    cmp account, ADMIN_ACCOUNT
    jne finish_row
    mov dx, offset free_renter_msg
    call print_msg

finish_row:
    inc si
    loop next_car
    pop dx
    call print_msg
    ret
show_cars endp
