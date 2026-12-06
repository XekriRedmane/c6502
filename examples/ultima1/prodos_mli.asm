; Calls the ProDOS MLI with the call number in A and the parameter
; block's address in X (low) and Y (high), and returns the MLI's error
; code in A. The MLI reads its call number and the parameter block's
; address from the three bytes after the JSR, so the routine writes
; them there first. apple2.h declares it as prodos_mli().
prodos_mli:
   SUBROUTINE
   STA   .call
   STX   .params
   STY   .params+1
   JSR   $BF00
.call:
   DC.B  $00
.params:
   DC.W  $0000
   RTS
