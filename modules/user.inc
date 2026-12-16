ShowUserMenu proc
user_home:
    call ShowScreenTitle
    mov dx, offset user_title
    call PrintMessage
    mov dl, account
    add dl, 30h
    call PrintCharacter
    call ShowCars

    mov dx, offset user_msg
    mov bl, '0'
    mov bh, '2'
    call ReadDigit
    cmp al, 0
    je user_logout
    mov choice, al

    mov dx, offset car_msg
    call SelectCar
    cmp al, 0
    je user_home

    cmp choice, 1
    je rent
    call RequestReturn
    jmp user_home

rent:
    call RentCar
    jmp user_home

user_logout:
    ret
ShowUserMenu endp

RentCar proc
    cmp renter[si], 0
    jne already_rented

    mov dx, offset days_msg
    mov bl, '0'
    mov bh, '9'
    call ReadDigit
    cmp al, 0
    je back_to_menu

    mov days[si], al
    mov al, account
    mov renter[si], al
    call ShowScreenTitle
    mov dx, offset booked_msg
    call PrintMessage
    call ShowBill
    jmp show_rental_result

already_rented:
    mov dx, offset taken_msg
    call PrintMessage
show_rental_result:
    call PauseScreen
back_to_menu:
    ret
RentCar endp

RequestReturn proc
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
    call PrintMessage
    call PauseScreen
    ret
RequestReturn endp
