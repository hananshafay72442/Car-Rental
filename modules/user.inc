user_menu proc
user_home:
    call draw_screen
    mov dx, offset user_title
    call print_msg
    mov dl, account
    add dl, 30h
    call print_char
    call show_cars

    mov dx, offset user_msg
    mov bl, '0'
    mov bh, '2'
    call read_digit
    cmp al, 0
    je user_logout
    mov choice, al

    mov dx, offset car_msg
    call select_car
    cmp al, 0
    je user_home

    cmp choice, 1
    je rent
    call request_return
    jmp user_home

rent:
    call rent_car
    jmp user_home

user_logout:
    ret
user_menu endp

rent_car proc
    cmp renter[si], 0
    jne already_rented

    mov dx, offset days_msg
    mov bl, '0'
    mov bh, '9'
    call read_digit
    cmp al, 0
    je back_to_menu

    mov days[si], al
    mov al, account
    mov renter[si], al
    call draw_screen
    mov dx, offset booked_msg
    call print_msg
    call show_bill
    jmp show_rental_result

already_rented:
    mov dx, offset taken_msg
    call print_msg
show_rental_result:
    call pause_screen
back_to_menu:
    ret
rent_car endp

request_return proc
    mov al, account
    cmp renter[si], al
    jne not_yours
    cmp pending[si], 1
    je already_pending

    ; keep the car rented until the admin receives it
    mov pending[si], 1
    mov dx, offset request_msg
    jmp show_return_result

not_yours:
    mov dx, offset owner_msg
    jmp show_return_result

already_pending:
    mov dx, offset waiting_msg
show_return_result:
    call print_msg
    call pause_screen
    ret
request_return endp
