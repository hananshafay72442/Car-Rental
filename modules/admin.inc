ShowAdminMenu proc
admin_home:
    call ShowScreenTitle
    mov dx, offset admin_title
    call PrintMessage
    call ShowCars

    mov dx, offset admin_msg
    call SelectCar
    cmp al, 0
    je admin_logout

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
