show_bill proc
    mov dx, offset name_msg
    call print_msg
    call print_name

    mov dx, offset renter_msg
    call print_msg
    mov dl, renter[si]
    add dl, 30h
    call print_char

    mov dx, offset daily_msg
    call print_msg
    mov al, rates[si]
    call print_money

    mov dx, offset duration_msg
    call print_msg
    mov dl, days[si]
    add dl, 30h
    call print_char

    mov dx, offset total_msg
    call print_msg

    ; add the daily rate once for each rental day
    mov ch, 0
    mov cl, days[si]
    mov al, 0
calculate_rent:
    add al, rates[si]
    loop calculate_rent

    call print_money
    ret
show_bill endp
