ShowAdminMenu proc
admin_home:
    call ShowScreenTitle
    mov dx, offset admin_title
    call PrintMessage
    call ShowCars

    mov dx, offset admin_msg
    mov bl, '0'
    mov bh, '2'
    call ReadDigit
    cmp al, 0
    je admin_logout
    cmp al, 1
    je review_return
    call AddCar
    jmp admin_home

review_return:
    call SelectCar
    cmp al, 0
    je admin_home

    cmp pending[si], 0
    je no_request
    call ShowScreenTitle
    mov dx, offset review_msg
    call PrintMessage
    call ShowBill

    mov dx, offset confirm_msg
    mov bl, '0'
    mov bh, '1'
    call ReadDigit
    cmp al, 0
    je admin_home

    ; clear only the car that was handed back
    mov days[si], 0
    mov renter[si], 0
    mov pending[si], 0
    mov dx, offset returned_msg
    jmp show_admin_result

no_request:
    mov dx, offset no_request_msg
show_admin_result:
    call PrintMessage
    call PauseScreen
    jmp admin_home

admin_logout:
    ret
ShowAdminMenu endp

AddCar proc
    cmp car_count, max_cars
    jae fleet_full

    call ShowScreenTitle
    mov dx, offset add_title
    call PrintMessage

    ; car_count is the index of the first unused car
    mov ah, 0
    mov al, car_count
    mov si, ax
    call GetCarNameAddress
    mov di, dx
    call ReadCarName
    cmp bx, 0
    je cancel_car

    mov dx, offset price_msg
    mov bl, '0'
    mov bh, '9'
    call ReadDigit
    cmp al, 0
    je cancel_car

    ; make the car visible only after both entries are complete
    mov rates[si], al
    inc car_count
    mov dx, offset added_msg
    call PrintMessage
    mov dl, car_count
    add dl, '0'
    call PrintCharacter
    call PauseScreen
cancel_car:
    ret

fleet_full:
    mov dx, offset full_msg
    call PrintMessage
    call PauseScreen
    ret
AddCar endp

; di points to the next name slot. bx counts the characters entered.
ReadCarName proc
    mov dx, offset vehicle_msg
    call PrintMessage
    mov bx, 0

next_letter:
    call ReadKeyWithoutEcho
    cmp al, 1bh
    je cancel_name
    cmp al, 08h
    je erase_letter
    cmp al, 0dh
    je finish_name
    cmp al, ' '
    jb next_letter
    cmp al, '~'
    ja next_letter
    cmp al, '$'                ; DOS treats this as the end of a string
    je next_letter
    cmp bx, name_width
    jae next_letter
    cmp bx, 0
    jne save_letter
    cmp al, ' '
    je next_letter

save_letter:
    mov [di + bx], al
    mov dl, al
    call PrintCharacter
    inc bx
    jmp next_letter

erase_letter:
    cmp bx, 0
    je next_letter
    dec bx
    mov dx, offset erase_msg
    call PrintMessage
    jmp next_letter

finish_name:
    cmp bx, 0
    je next_letter
    ; pad short names so the rate column stays aligned
    mov cx, bx
pad_name:
    cmp bx, name_width
    je name_done
    mov byte ptr [di + bx], ' '
    inc bx
    jmp pad_name
name_done:
    mov bx, cx
    ret

cancel_name:
    mov bx, 0
    ret
ReadCarName endp
