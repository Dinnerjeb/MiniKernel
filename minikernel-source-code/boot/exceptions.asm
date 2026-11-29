; ============================================================================
; Exception Handler Wrapper'ları (Assembly)
; Her biri kayıtları korur, C'deki exception_common'u çağırır
; ============================================================================

global exception_handler_0
global exception_handler_1
global exception_handler_2
global exception_handler_3
global exception_handler_4
global exception_handler_5
global exception_handler_6
global exception_handler_7
global exception_handler_8
global exception_handler_9
global exception_handler_10
global exception_handler_11
global exception_handler_12
global exception_handler_13
global exception_handler_14
global exception_handler_15
global exception_handler_16
global exception_handler_17
global exception_handler_18
global exception_handler_19

extern exception_common

%macro EXC_WRAPPER 1
exception_handler_%1:
    push %1                                         ; Exception numarasını push et
    call exception_common                           ; C handler'ı çağır
    add esp, 4                                      ; Stack'i temizle
    hlt                                             ; Dur
    jmp $
%endmacro

EXC_WRAPPER 0   ; Divide By Zero
EXC_WRAPPER 1   ; Debug
EXC_WRAPPER 2   ; NMI
EXC_WRAPPER 3   ; Breakpoint
EXC_WRAPPER 4   ; Overflow
EXC_WRAPPER 5   ; Bound Range Exceeded
EXC_WRAPPER 6   ; Invalid Opcode
EXC_WRAPPER 7   ; Device Not Available
EXC_WRAPPER 8   ; Double Fault
EXC_WRAPPER 9   ; Coprocessor Segment Overrun
EXC_WRAPPER 10  ; Invalid TSS
EXC_WRAPPER 11  ; Segment Not Present
EXC_WRAPPER 12  ; Stack Segment Fault
EXC_WRAPPER 13  ; General Protection Fault
EXC_WRAPPER 14  ; Page Fault
EXC_WRAPPER 15  ; Reserved
EXC_WRAPPER 16  ; x87 FPU Floating-Point Error
EXC_WRAPPER 17  ; Alignment Check
EXC_WRAPPER 18  ; Machine Check
EXC_WRAPPER 19  ; SIMD Floating-Point Exception