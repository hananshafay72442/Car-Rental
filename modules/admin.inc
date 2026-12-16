admin_menu proc
admin_home:
    call draw_screen
    mov dx, offset admin_title
    call print_msg
    call show_cars

    mov dx, offset admin_msg
    call select_car
    cmp al, 0
    je admin_logout

    cmp pending[si], 0
    je no_request
    call draw_screen
    mov dx, offset review_msg
    call print_msg
    call show_bill

    mov dx, offset confirm_msg
    mov bl, '0'
    mov bh, '1'
    call read_digit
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
    call print_msg
    call pause_screen
    jmp admin_home

admin_logout:
    ret
admin_menu endp
