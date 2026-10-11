; Name: Aditya Kumar
; Roll Number: 2501CS19
; email: aditya_2501cs19@iitp.ac.in
; Declaration of Authorship: I, Aditya Kumar, declare that this code is my own original work.



; bsort.asm
; A complete Bubble Sort algorithm for the IITPSx Architecture
; Sorts an array of numbers in ascending order.

start:
outer_loop:
    ; 1. Reset 'swapped' flag to 0 at the start of each pass
    ldc 0
    ldc swapped
    stnl 0          
    
    ; 2. Reset 'j' index to 0
    ldc 0
    ldc j
    stnl 0          
    
inner_loop:
; 3. Check if j < 4 (since n-1 = 4)
    ldc 4           ; Hardcode the limit to avoid the 'data 5' shift bug
    ldc j
    ldnl 0          ; B = 4, A = j
    sub             ; A = B - A = 4 - j
    brz end_inner   ; If 4 - j == 0, we reached the end
    brlz end_inner
    
    ; 4. Pre-calculate the memory addresses of array[j] and array[j+1]
    ldc array
    ldc j
    ldnl 0
    add             
    ldc addr_j
    stnl 0          ; addr_j = array + j
    
    ldc array
    ldc j
    ldnl 0
    add
    adc 1           
    ldc addr_j_plus_1
    stnl 0          ; addr_j_plus_1 = array + j + 1
    
    ; 5. Load the actual values from those addresses
    ldc addr_j
    ldnl 0          ; A = pointer to array[j]
    ldnl 0          ; A = actual value of array[j] (Double ldnl acts as a pointer dereference!)
    ldc val_j
    stnl 0
    
    ldc addr_j_plus_1
    ldnl 0          ; A = pointer to array[j+1]
    ldnl 0          ; A = actual value of array[j+1]
    ldc val_j_plus_1
    stnl 0
    
    ; 6. Compare val_j and val_j_plus_1
    ldc val_j
    ldnl 0          ; A = val_j
    ldc val_j_plus_1
    ldnl 0          ; B = val_j, A = val_j_plus_1
    sub             ; A = B - A = val_j - val_j_plus_1
    brz no_swap     ; If equal, no swap needed
    brlz no_swap    ; If val_j < val_j_plus_1, no swap needed
    
    ; 7. Swap the values in memory!
    ldc val_j_plus_1
    ldnl 0          ; A = val_j_plus_1
    ldc addr_j
    ldnl 0          ; B = val_j_plus_1, A = addr_j
    stnl 0          ; memory[addr_j] = val_j_plus_1
    
    ldc val_j
    ldnl 0          ; A = val_j
    ldc addr_j_plus_1
    ldnl 0          ; B = val_j, A = addr_j_plus_1
    stnl 0          ; memory[addr_j_plus_1] = val_j
    
    ; 8. Mark that a swap occurred
    ldc 1
    ldc swapped
    stnl 0
    
no_swap:
    ; 9. Increment j (j++)
    ldc j
    ldnl 0
    adc 1
    ldc j
    stnl 0
    br inner_loop
    
end_inner:
    ; 10. If swapped == 1, repeat outer loop; otherwise, array is sorted!
    ldc swapped
    ldnl 0
    brz done        ; If A == 0, no swaps occurred, we are finished.
    br outer_loop
    
done:
    HALT
    
; ==========================================
; MEMORY & VARIABLES
; ==========================================
swapped:       data 0
j:             data 0
addr_j:        data 0
addr_j_plus_1: data 0
val_j:         data 0
val_j_plus_1:  data 0


array:         data 42     ; Index 0
               data 15     ; Index 1
               data 7      ; Index 2
               data 89     ; Index 3
               data 23     ; Index 4