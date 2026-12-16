; al is the selected car id. si is its array index.
SelectCar proc
    mov dx, offset car_msg
    mov bl, '0'
    mov bh, car_count
    add bh, '0'
    call ReadDigit
    cmp al, 0
    je no_car

    ; car 1 is at index 0, car 2 is at index 1
    mov ah, 0
    mov si, ax
    dec si
no_car:
    ret
SelectCar endp

GetCarNameAddress proc
    ; each name address takes two bytes
    mov bx, si
    add bx, bx
    mov dx, car_names[bx]
    ret
GetCarNameAddress endp

PrintCarName proc
    call GetCarNameAddress
    call PrintMessage
    ret
PrintCarName endp

ShowCars proc
    mov dx, offset header_msg
    call PrintMessage
    mov bx, offset customer_divider
    cmp account, 3
    jne start_car_rows
    mov dx, offset renter_header
    call PrintMessage
    mov bx, offset divider_msg

start_car_rows:
    push bx                    ; reuse the table divider after the last row
    mov dx, bx
    call PrintMessage
    mov si, 0
    mov ch, 0
    mov cl, car_count

next_car:
    mov dx, offset row_msg
    call PrintMessage
    mov dx, si
    add dl, '1'
    call PrintCharacter
    mov dx, offset gap_msg
    call PrintMessage
    call PrintCarName

    mov dx, offset rate_gap
    call PrintMessage
    mov al, rates[si]
    call PrintMoney
    mov dx, offset table_gap
    call PrintMessage

    cmp renter[si], 0
    je show_free
    mov dx, offset rented_msg
    mov bx, offset rented_renter_gap
    cmp pending[si], 0
    je show_status
    mov dx, offset pending_msg
    mov bx, offset pending_renter_gap

show_status:
    call PrintMessage
    cmp account, 3
    jne finish_row
    mov dx, bx
    call PrintMessage
    mov dx, offset user_label
    call PrintMessage
    mov al, renter[si]
    call PrintUserId
    jmp finish_row

show_free:
    mov dx, offset free_msg
    call PrintMessage
    cmp account, 3
    jne finish_row
    mov dx, offset free_renter_msg
    call PrintMessage

finish_row:
    inc si
    loop next_car
    pop dx
    call PrintMessage
    ret
ShowCars endp
