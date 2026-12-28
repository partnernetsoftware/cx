%part 0
.str __tsf_inf 3:696e66
.str __tsf_INF 3:494e46
.str __tsf_nan 3:6e616e
.str __tsf_NAN 3:4e414e
__tsf_float:
imm r5 0
slt64 r6 r1 r5
jumpz r6 __tsff_width
sub64 r1 r5 r1
imm r6 1
or64 r3 r3 r6
__tsff_width:
store64 r7 256 r1
store64 r7 272 r3
store64 r7 280 r4
imm r1 32
or64 r4 r4 r1
store64 r7 360 r4
store64 r7 352 r2
slt64 r6 r2 r5
jumpz r6 __tsff_prec_check
imm r2 6
__tsff_prec_check:
imm r6 1074
ult64 r6 r6 r2
jumpz r6 __tsff_prec
imm r6 512
add64 r6 r7 r6
jump __tem_error
__tsff_prec:
imm r6 103
ne r6 r4 r6
jumpz r6 __tsff_g_prec
jump __tsff_save_prec
__tsff_g_prec:
jumpz r2 __tsff_g_one
jump __tsff_save_prec
__tsff_g_one:
imm r2 1
__tsff_save_prec:
store64 r7 264 r2
slt64 r6 r0 r5
jumpz r6 __tsff_plus
imm r1 45
jump __tsff_sign
__tsff_plus:
imm r1 43
imm r6 4
and64 r6 r6 r3
jumpz r6 __tsff_space
jump __tsff_sign
__tsff_space:
imm r1 32
imm r6 8
and64 r6 r6 r3
jumpz r6 __tsff_no_sign
jump __tsff_sign
__tsff_no_sign:
imm r1 0
__tsff_sign:
store64 r7 288 r1
imm r1 52
lshr64 r2 r0 r1
imm r1 2047
and64 r2 r2 r1
imm r3 4503599627370495
and64 r0 r0 r3
ne r6 r2 r1
jumpz r6 __tsff_special
load64 r6 r7 360
imm r3 97
ne r6 r6 r3
jumpz r6 __tsff_hex
jumpz r2 __tsff_subnormal
imm r3 4503599627370496
or64 r0 r0 r3
imm r3 1075
sub64 r2 r2 r3
jump __tsff_reduce
__tsff_subnormal:
jumpz r0 __tsff_zero
imm r2 -1074
__tsff_reduce:
imm r1 0
slt64 r6 r2 r1
jumpz r6 __tsff_seed
imm r1 1
and64 r6 r0 r1
jumpz r6 __tsff_halve
jump __tsff_seed
__tsff_halve:
lshr64 r0 r0 r1
add64 r2 r2 r1
jump __tsff_reduce
__tsff_seed:
store64 r7 312 r2
imm r2 544
add64 r2 r7 r2
mov r5 r2
imm r4 10
__tsff_seed_loop:
.umod r3 r0 r4
.udiv r0 r0 r4
.st r5 0 r3 1
imm r6 1
add64 r5 r5 r6
jumpz r0 __tsff_seed_end
jump __tsff_seed_loop
__tsff_seed_end:
sub64 r5 r5 r2
store64 r7 296 r5
load64 r0 r7 312
imm r1 0
imm r4 2
slt64 r6 r0 r1
jumpz r6 __tsff_scale
sub64 r0 r1 r0
imm r4 5
mov r1 r0
__tsff_scale:
store64 r7 344 r1
__tsff_mul:
jumpz r0 __tsff_exact
imm r6 1
sub64 r0 r0 r6
store64 r7 312 r0
load64 r1 r7 296
imm r2 544
add64 r2 r7 r2
add64 r1 r2 r1
imm r5 0
__tsff_mul_digit:
.ld r3 r2 0 1
mul64 r3 r3 r4
add64 r3 r3 r5
imm r6 10
.udiv r5 r3 r6
.umod r3 r3 r6
.st r2 0 r3 1
imm r6 1
add64 r2 r2 r6
ne r6 r2 r1
jumpz r6 __tsff_mul_end
jump __tsff_mul_digit
__tsff_mul_end:
jumpz r5 __tsff_mul_next
.st r2 0 r5 1
load64 r5 r7 296
imm r6 1
add64 r5 r5 r6
store64 r7 296 r5
__tsff_mul_next:
load64 r0 r7 312
jump __tsff_mul
__tsff_exact:
load64 r5 r7 296
load64 r1 r7 344
sub64 r1 r5 r1
store64 r7 304 r1
load64 r2 r7 264
load64 r3 r7 360
imm r6 102
ne r6 r3 r6
jumpz r6 __tsff_fixed_round
imm r6 101
ne r6 r3 r6
jumpz r6 __tsff_scientific_round
jump __tsff_round
__tsff_fixed_round:
add64 r2 r2 r1
jump __tsff_round
__tsff_scientific_round:
imm r6 1
add64 r2 r2 r6
__tsff_round:
imm r6 0
slt64 r6 r2 r6
jumpz r6 __tsff_discard
jump __tsff_zero
__tsff_discard:
slt64 r6 r2 r5
jumpz r6 __tsff_render
sub64 r5 r5 r2
imm r0 544
add64 r0 r7 r0
add64 r5 r0 r5
imm r6 1
sub64 r5 r5 r6
imm r4 0
imm r1 0
__tsff_sticky:
ne r6 r0 r5
jumpz r6 __tsff_guard
.ld r3 r0 0 1
or64 r4 r4 r3
.st r0 0 r1 1
imm r6 1
add64 r0 r0 r6
jump __tsff_sticky
__tsff_guard:
.ld r3 r0 0 1
.st r0 0 r1 1
imm r6 1
add64 r0 r0 r6
imm r6 5
slt64 r5 r6 r3
jumpz r5 __tsff_tie
jump __tsff_carry
__tsff_tie:
ne r6 r3 r6
jumpz r6 __tsff_tie_sticky
jump __tsff_down
__tsff_tie_sticky:
jumpz r4 __tsff_even
jump __tsff_carry
__tsff_even:
jumpz r2 __tsff_zero
.ld r3 r0 0 1
imm r6 1
and64 r3 r3 r6
jumpz r3 __tsff_down
jump __tsff_carry
__tsff_down:
jumpz r2 __tsff_zero
jump __tsff_render
__tsff_carry:
imm r5 544
add64 r5 r7 r5
load64 r6 r7 296
add64 r5 r5 r6
__tsff_carry_digit:
ne r6 r0 r5
jumpz r6 __tsff_expand
.ld r2 r0 0 1
imm r6 1
add64 r2 r2 r6
imm r3 10
ne r3 r2 r3
jumpz r3 __tsff_carry_next
.st r0 0 r2 1
jump __tsff_render
__tsff_carry_next:
.st r0 0 r1 1
add64 r0 r0 r6
jump __tsff_carry_digit
__tsff_expand:
imm r6 1
.st r0 0 r6 1
load64 r1 r7 296
add64 r1 r1 r6
store64 r7 296 r1
load64 r1 r7 304
add64 r1 r1 r6
store64 r7 304 r1
jump __tsff_render
__tsff_zero:
imm r0 544
add64 r0 r7 r0
imm r1 0
.st r0 0 r1 1
imm r1 1
store64 r7 296 r1
store64 r7 304 r1
%part 1
__tsff_render:
load64 r1 r7 304
load64 r2 r7 264
load64 r3 r7 360
imm r4 1000
imm r6 102
ne r6 r3 r6
jumpz r6 __tsff_layout
imm r6 101
ne r6 r3 r6
jumpz r6 __tsff_layout_e
imm r6 -3
slt64 r6 r1 r6
jumpz r6 __tsff_g_high
jump __tsff_layout_g_e
__tsff_g_high:
slt64 r6 r2 r1
jumpz r6 __tsff_layout_g_f
__tsff_layout_g_e:
imm r6 1
sub64 r2 r2 r6
jump __tsff_layout_e
__tsff_layout_g_f:
sub64 r2 r2 r1
jump __tsff_layout
__tsff_layout_e:
imm r6 1
sub64 r4 r1 r6
mov r1 r6
__tsff_layout:
store64 r7 312 r1
store64 r7 320 r2
store64 r7 344 r4
imm r6 103
ne r6 r3 r6
jumpz r6 __tsff_g_trim
jump __tsff_output
__tsff_g_trim:
load64 r3 r7 272
imm r6 16
and64 r6 r3 r6
jumpz r6 __tsff_trim
jump __tsff_output
__tsff_trim:
load64 r3 r7 320
jumpz r3 __tsff_output
imm r6 1
sub64 r3 r3 r6
load64 r0 r7 312
add64 r0 r0 r3
call __tsff_digit
jumpz r0 __tsff_trim_next
jump __tsff_output
__tsff_trim_next:
store64 r7 320 r3
jump __tsff_trim
__tsff_output:
imm r0 1312
add64 r0 r7 r0
store64 r7 336 r0
imm r0 0
load64 r1 r7 312
slt64 r6 r0 r1
jumpz r6 __tsff_leading_zero
jump __tsff_whole
__tsff_leading_zero:
imm r6 1
sub64 r0 r1 r6
__tsff_whole:
store64 r7 328 r0
call __tsff_outdigit
load64 r0 r7 328
imm r6 1
add64 r0 r0 r6
load64 r1 r7 312
slt64 r6 r0 r1
jumpz r6 __tsff_decimal
jump __tsff_whole
__tsff_decimal:
load64 r1 r7 320
jumpz r1 __tsff_decimal_alt
jump __tsff_point
__tsff_decimal_alt:
load64 r1 r7 272
imm r6 16
and64 r1 r1 r6
jumpz r1 __tsff_exponent
__tsff_point:
imm r0 46
call __tsff_byte
load64 r0 r7 312
__tsff_fraction:
load64 r1 r7 312
load64 r6 r7 320
add64 r1 r1 r6
slt64 r6 r0 r1
jumpz r6 __tsff_exponent
store64 r7 328 r0
call __tsff_outdigit
load64 r0 r7 328
imm r6 1
add64 r0 r0 r6
jump __tsff_fraction
__tsff_exponent:
load64 r1 r7 344
imm r6 1000
ne r6 r1 r6
jumpz r6 __tsff_finish
load64 r0 r7 280
imm r6 32
and64 r0 r0 r6
imm r6 69
or64 r0 r0 r6
call __tsff_byte
load64 r1 r7 344
imm r6 0
slt64 r6 r1 r6
jumpz r6 __tsff_exp_plus
imm r6 0
sub64 r1 r6 r1
store64 r7 344 r1
imm r0 45
jump __tsff_exp_sign
__tsff_exp_plus:
imm r0 43
__tsff_exp_sign:
call __tsff_byte
load64 r1 r7 344
imm r2 100
slt64 r6 r1 r2
jumpz r6 __tsff_exp_hundreds
jump __tsff_exp_tens
__tsff_exp_hundreds:
.udiv r0 r1 r2
.umod r1 r1 r2
store64 r7 344 r1
call __tsff_ascii
__tsff_exp_tens:
load64 r1 r7 344
imm r2 10
.udiv r0 r1 r2
call __tsff_ascii
load64 r1 r7 344
imm r2 10
.umod r0 r1 r2
call __tsff_ascii
__tsff_finish:
imm r0 1312
add64 r0 r7 r0
load64 r1 r7 336
sub64 r1 r1 r0
load64 r3 r7 272
jump __tsff_print
__tsff_special:
load64 r1 r7 280
imm r6 32
and64 r1 r1 r6
jumpz r0 __tsff_inf
jumpz r1 __tsff_upper_nan
.lea r0 __tsf_nan
jump __tsff_special_print
__tsff_upper_nan:
.lea r0 __tsf_NAN
jump __tsff_special_print
__tsff_inf:
jumpz r1 __tsff_upper_inf
.lea r0 __tsf_inf
jump __tsff_special_print
__tsff_upper_inf:
.lea r0 __tsf_INF
__tsff_special_print:
imm r1 3
load64 r3 r7 272
imm r6 -3
and64 r3 r3 r6
__tsff_print:
load64 r2 r7 256
load64 r4 r7 288
imm r5 0
jump __tsf_print
__tsff_digit:
imm r6 0
slt64 r6 r0 r6
jumpz r6 __tsff_digit_nonnegative
jump __tsff_digit_zero
__tsff_digit_nonnegative:
load64 r1 r7 296
slt64 r6 r0 r1
jumpz r6 __tsff_digit_zero
imm r6 1
sub64 r1 r1 r6
sub64 r1 r1 r0
imm r0 544
add64 r0 r7 r0
add64 r0 r0 r1
.ld r0 r0 0 1
ret
__tsff_digit_zero:
imm r0 0
ret
__tsff_outdigit:
call __tsff_digit
__tsff_ascii:
imm r6 48
add64 r0 r0 r6
__tsff_byte:
load64 r1 r7 336
.st r1 0 r0 1
imm r6 1
add64 r1 r1 r6
store64 r7 336 r1
ret
%part 2
.bss __tso_state 24
.bss __tso_buf 4096
.bss __tse_flags 4
.bss __tsi_flags 4
__tape_stream_flags:
imm r1 1
ne r1 r0 r1
jumpz r1 __tso_flags
imm r1 2
ne r1 r0 r1
jumpz r1 __tse_flags_addr
imm r1 3
ne r1 r0 r1
jumpz r1 __tsi_flags_addr
imm r1 4
add64 r0 r0 r1
ret
__tso_flags:
.lea r0 __tso_state
imm r1 16
add64 r0 r0 r1
ret
__tse_flags_addr:
.lea r0 __tse_flags
ret
__tsi_flags_addr:
.lea r0 __tsi_flags
ret
__tape_stdout_flush:
.lea r6 __tso_state
load64 r5 r6 0
jumpz r5 __tso_flush_ok
imm r3 0
store64 r6 0 r3
.lea r4 __tso_buf
imm r2 1
__tso_flush_loop:
mov r0 r4
mov r1 r5
call __tape_write_fd
imm r3 0
slt64 r3 r3 r0
jumpz r3 __tso_flush_bad
sub64 r5 r5 r0
jumpz r5 __tso_flush_ok
add64 r4 r4 r0
jump __tso_flush_loop
__tso_flush_bad:
imm r3 -4
ne r3 r0 r3
jumpz r3 __tso_flush_loop
jumpz r0 __tso_eio
jump __tso_errno
__tso_eio:
imm r0 -5
__tso_errno:
imm r3 0
sub64 r3 r3 r0
.lea r6 __cx_errno
store64 r6 0 r3
.lea r6 __tso_state
imm r3 1
store64 r6 16 r3
imm r0 -1
ret
__tso_flush_ok:
imm r0 0
ret
__tape_stdout_append:
store64 r7 0 r0
store64 r7 8 r1
store64 r7 16 r1
.lea r6 __tso_state
load64 r3 r6 8
jumpz r3 __tso_init
jump __tso_append
__tso_init:
imm r0 1
imm r1 21505
imm r2 32
add64 r2 r7 r2
imm r6 124554051600
call __tape_linux_call
imm r1 0
eq r1 r0 r1
imm r2 1
add64 r1 r1 r2
.lea r6 __tso_state
store64 r6 8 r1
__tso_append:
load64 r1 r7 8
jumpz r1 __tso_append_done
load64 r0 r7 0
.ld r2 r0 0 1
imm r3 1
add64 r0 r0 r3
sub64 r1 r1 r3
store64 r7 0 r0
store64 r7 8 r1
.lea r6 __tso_state
load64 r4 r6 0
.lea r5 __tso_buf
add64 r5 r5 r4
.st r5 0 r2 1
add64 r4 r4 r3
store64 r6 0 r4
imm r3 4096
ne r3 r4 r3
jumpz r3 __tso_append_flush
imm r3 10
ne r3 r2 r3
jumpz r3 __tso_line
jump __tso_append
__tso_line:
load64 r3 r6 8
imm r2 2
ne r3 r3 r2
jumpz r3 __tso_append_flush
jump __tso_append
__tso_append_flush:
call __tape_stdout_flush
jumpz r0 __tso_append
ret
__tso_append_done:
load64 r0 r7 16
ret
%part 3
.bss __cx_errno 8
__tape_fmt_start:
imm r6 512
add64 r6 r7 r6
store64 r6 0 r0
imm r4 0
store64 r6 24 r4
jumpz r2 __tfs_zero
imm r4 1
sub64 r2 r2 r4
jump __tfs_store
__tfs_zero:
imm r1 0
__tfs_store:
store64 r6 8 r1
store64 r6 16 r2
ret
__tape_file_fmt_start:
call __tape_fmt_start
imm r3 2
ule64 r3 r0 r3
jumpz r3 __tfs_check_mode
ret
__tfs_check_mode:
imm r3 3
ne r3 r0 r3
jumpz r3 __tem_bad_fd
.ld r3 r0 8 4
jumpz r3 __tem_bad_fd
ret
__tape_fmt_end:
imm r6 512
add64 r6 r7 r6
load64 r1 r6 8
jumpz r1 __tfe_done
imm r2 0
.st r1 0 r2 1
__tfe_done:
load64 r0 r6 24
ret
__tape_emit:
jumpz r1 __tem_done
imm r6 512
add64 r6 r7 r6
load64 r3 r6 24
imm r4 0
slt64 r4 r3 r4
jumpz r4 __tem_count
ret
__tem_count:
add64 r3 r3 r1
imm r4 2147483647
ult64 r4 r4 r3
jumpz r4 __tem_count_ok
jump __tsf_overflow
__tem_count_ok:
store64 r6 24 r3
load64 r2 r6 0
jumpz r2 __tem_buffer
imm r3 1
ne r3 r2 r3
jumpz r3 __tem_stdout
imm r3 2
ne r3 r2 r3
jumpz r3 __tem_file
imm r3 3
ne r3 r2 r3
jumpz r3 __tem_bad_fd
.ld r3 r2 8 4
jumpz r3 __tem_bad_fd
.ld r2 r2 0 4
__tem_file:
mov r4 r0
mov r5 r1
__tem_write:
call __tape_write_fd
jumpz r0 __tem_zero_write
imm r3 0
slt64 r3 r3 r0
jumpz r3 __tem_write_error
sub64 r5 r5 r0
jumpz r5 __tem_done
add64 r4 r4 r0
mov r0 r4
mov r1 r5
jump __tem_write
__tem_zero_write:
imm r0 -5
jump __tem_write_error
__tem_bad_fd:
imm r0 -9
__tem_write_error:
imm r3 -4
ne r3 r0 r3
jumpz r3 __tem_retry
.lea r3 __cx_errno
imm r4 0
sub64 r0 r4 r0
.st r3 0 r0 4
imm r6 512
add64 r6 r7 r6
load64 r0 r6 0
call __tape_stream_flags
.ld r1 r0 0 4
imm r2 1
or64 r1 r1 r2
.st r0 0 r1 4
jump __tem_error
__tem_retry:
mov r0 r4
mov r1 r5
jump __tem_write
__tsf_overflow:
.lea r3 __cx_errno
imm r4 75
store64 r3 0 r4
__tem_error:
imm r6 512
add64 r6 r7 r6
imm r3 -1
store64 r6 24 r3
ret
__tem_stdout:
%part 4
__tem_buffer:
load64 r4 r6 8
load64 r5 r6 16
imm r3 1
__tem_copy:
jumpz r5 __tem_save
jumpz r1 __tem_save
.ld r2 r0 0 1
.st r4 0 r2 1
add64 r0 r0 r3
add64 r4 r4 r3
sub64 r5 r5 r3
sub64 r1 r1 r3
jump __tem_copy
__tem_save:
store64 r6 8 r4
store64 r6 16 r5
__tem_done:
ret
__tape_strnlen:
jumpz r1 __tsn_max
add64 r1 r0 r1
ult64 r5 r1 r0
jumpz r5 __tsn_first
imm r1 -1
__tsn_first:
imm r5 -8
and64 r2 r0 r5
sub64 r5 r0 r2
imm r3 3
shl64 r5 r5 r3
imm r3 1
shl64 r5 r3 r5
sub64 r5 r5 r3
load64 r3 r2 0
or64 r3 r3 r5
__tsn_word:
imm r6 72340172838076673
sub64 r5 r3 r6
imm r6 -9187201950435737472
and64 r5 r5 r6
jumpz r5 __tsn_next
and64 r3 r3 r5
xor64 r5 r5 r3
jumpz r5 __tsn_next
imm r3 1
sub64 r3 r5 r3
xor64 r5 r5 r3
imm r3 72340172838076673
and64 r5 r5 r3
mul64 r5 r5 r3
imm r3 56
lshr64 r5 r5 r3
add64 r2 r2 r5
imm r3 1
sub64 r2 r2 r3
ult64 r5 r2 r1
jumpz r5 __tsn_end
sub64 r0 r2 r0
ret
__tsn_next:
imm r5 8
add64 r2 r2 r5
ult64 r5 r2 r1
jumpz r5 __tsn_end
load64 r3 r2 0
jump __tsn_word
__tsn_end:
sub64 r0 r1 r0
ret
__tsn_max:
imm r0 0
ret
__tape_strcmp:
imm r4 1
__tsc_loop:
.ld r2 r0 0 1
.ld r3 r1 0 1
sub64 r5 r2 r3
jumpz r5 __tsc_equal
mov r0 r5
ret
__tsc_equal:
jumpz r2 __tsc_end
add64 r0 r0 r4
add64 r1 r1 r4
jump __tsc_loop
__tsc_end:
imm r0 0
ret
%part 5
.str __tsf_spaces 64:20202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020202020
.str __tsf_zeros 64:30303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030303030
.str __tsf_null 6:286e756c6c29
.str __tsf_nil 5:286e696c29
__tsf_fill:
jumpz r1 __tsf_fill_done
imm r6 512
add64 r6 r7 r6
load64 r2 r6 24
imm r3 0
slt64 r4 r2 r3
jumpz r4 __tsf_fill_count
ret
__tsf_fill_count:
add64 r3 r2 r1
imm r4 2147483647
ult64 r4 r4 r3
jumpz r4 __tsf_fill_clip
jump __tsf_overflow
__tsf_fill_clip:
load64 r4 r6 0
jumpz r4 __tsf_fill_buffer
jump __tsf_fill_save
__tsf_fill_buffer:
load64 r4 r6 16
ult64 r5 r4 r1
jumpz r5 __tsf_fill_save
sub64 r5 r1 r4
add64 r2 r2 r5
store64 r6 24 r2
mov r1 r4
__tsf_fill_save:
store64 r7 184 r0
store64 r7 192 r1
__tsf_fill_loop:
load64 r1 r7 192
jumpz r1 __tsf_fill_done
imm r2 64
ult64 r3 r2 r1
jumpz r3 __tsf_fill_short
mov r1 r2
__tsf_fill_short:
load64 r2 r7 192
sub64 r2 r2 r1
store64 r7 192 r2
load64 r0 r7 184
call __tape_emit
load64 r2 r6 24
imm r3 0
slt64 r3 r2 r3
jumpz r3 __tsf_fill_loop
__tsf_fill_done:
ret
__tsf_print:
store64 r7 112 r0
store64 r7 120 r1
store64 r7 128 r3
store64 r7 176 r4
imm r0 0
jumpz r4 __tsf_prefix_len
imm r0 1
imm r6 255
ult64 r6 r6 r4
add64 r0 r0 r6
imm r6 65535
ult64 r6 r6 r4
add64 r0 r0 r6
__tsf_prefix_len:
store64 r7 136 r0
imm r4 0
slt64 r6 r1 r5
jumpz r6 __tsf_min
sub64 r4 r5 r1
__tsf_min:
add64 r1 r1 r4
add64 r1 r1 r0
imm r5 0
slt64 r6 r1 r2
jumpz r6 __tsf_width
sub64 r5 r2 r1
__tsf_width:
imm r6 1
and64 r0 r3 r6
jumpz r0 __tsf_right
jump __tsf_save
__tsf_right:
imm r6 2
and64 r0 r3 r6
jumpz r0 __tsf_save
add64 r4 r4 r5
imm r5 0
__tsf_save:
store64 r7 144 r4
store64 r7 152 r5
imm r6 1
and64 r0 r3 r6
jumpz r0 __tsf_leading
jump __tsf_prefix
__tsf_leading:
.lea r0 __tsf_spaces
mov r1 r5
call __tsf_fill
__tsf_prefix:
imm r0 176
add64 r0 r7 r0
load64 r1 r7 136
call __tape_emit
.lea r0 __tsf_zeros
load64 r1 r7 144
call __tsf_fill
load64 r0 r7 112
load64 r1 r7 120
call __tape_emit
load64 r3 r7 128
imm r6 1
and64 r3 r3 r6
jumpz r3 __tsf_return
.lea r0 __tsf_spaces
load64 r1 r7 152
call __tsf_fill
__tsf_return:
ret
__tsf_field:
imm r5 0
slt64 r6 r1 r5
jumpz r6 __tsf_field_width
sub64 r1 r5 r1
imm r6 1
or64 r3 r3 r6
__tsf_field_width:
store64 r7 80 r1
store64 r7 88 r2
store64 r7 96 r3
imm r6 115
ne r6 r4 r6
jumpz r6 __tsf_string
imm r6 99
ne r6 r4 r6
jumpz r6 __tsf_char
imm r6 112
ne r6 r4 r6
jumpz r6 __tsf_pointer
imm r6 100
ne r6 r4 r6
jumpz r6 __tsf_signed
imm r6 105
ne r6 r4 r6
jumpz r6 __tsf_signed
imm r6 117
ne r6 r4 r6
jumpz r6 __tsf_decimal
imm r6 111
ne r6 r4 r6
jumpz r6 __tsf_octal
imm r6 88
ne r6 r4 r6
jumpz r6 __tsf_upper
__tsf_lower:
imm r1 16
imm r2 87
imm r4 30768
jump __tsf_hex
__tsf_upper:
imm r1 16
imm r2 55
imm r4 22576
__tsf_hex:
jumpz r0 __tsf_no_hex
imm r6 16
and64 r6 r6 r3
jumpz r6 __tsf_no_hex
jump __tsf_int
__tsf_no_hex:
imm r4 0
jump __tsf_int
__tsf_pointer:
jumpz r0 __tsf_nullptr
imm r1 16
imm r2 87
imm r4 30768
jump __tsf_int
__tsf_nullptr:
.lea r0 __tsf_nil
imm r1 5
jump __tsf_text
__tsf_octal:
imm r1 8
imm r2 87
imm r4 0
jump __tsf_int
__tsf_decimal:
imm r1 10
imm r2 87
imm r4 0
jump __tsf_int
__tsf_signed:
imm r1 10
imm r2 87
slt64 r6 r0 r5
jumpz r6 __tsf_positive
sub64 r0 r5 r0
imm r4 45
jump __tsf_int
__tsf_positive:
imm r4 43
imm r6 4
and64 r6 r3 r6
jumpz r6 __tsf_sign_space
jump __tsf_int
__tsf_sign_space:
imm r4 32
imm r6 8
and64 r6 r3 r6
jumpz r6 __tsf_sign_none
jump __tsf_int
__tsf_sign_none:
imm r4 0
__tsf_int:
imm r5 64
add64 r5 r7 r5
store64 r7 104 r0
jumpz r0 __tsf_zero_int
__tsf_int_loop:
.umod r3 r0 r1
.udiv r0 r0 r1
imm r6 10
ult64 r6 r3 r6
jumpz r6 __tsf_letter
imm r6 48
add64 r3 r3 r6
jump __tsf_int_byte
__tsf_letter:
add64 r3 r3 r2
__tsf_int_byte:
imm r6 1
sub64 r5 r5 r6
.st r5 0 r3 1
jumpz r0 __tsf_int_end
jump __tsf_int_loop
__tsf_zero_int:
load64 r6 r7 88
jumpz r6 __tsf_int_end
imm r6 1
sub64 r5 r5 r6
imm r6 48
.st r5 0 r6 1
__tsf_int_end:
mov r0 r5
imm r5 64
add64 r5 r7 r5
sub64 r5 r5 r0
imm r6 8
ne r6 r1 r6
mov r1 r5
load64 r5 r7 88
load64 r3 r7 96
jumpz r6 __tsf_oct_precision
jump __tsf_int_emit
__tsf_oct_precision:
imm r6 16
and64 r6 r3 r6
jumpz r6 __tsf_int_emit
load64 r6 r7 104
jumpz r6 __tsf_oct_zero
slt64 r6 r1 r5
jumpz r6 __tsf_oct_raise
jump __tsf_int_emit
__tsf_oct_raise:
imm r5 1
add64 r5 r5 r1
jump __tsf_int_emit
__tsf_oct_zero:
jumpz r1 __tsf_oct_raise
__tsf_int_emit:
load64 r6 r7 88
imm r2 0
slt64 r6 r6 r2
jumpz r6 __tsf_no_zero_pad
jump __tsf_int_print
__tsf_no_zero_pad:
imm r6 -3
and64 r3 r3 r6
__tsf_int_print:
load64 r2 r7 80
jump __tsf_print
__tsf_string:
jumpz r0 __tsf_nullstr
store64 r7 104 r0
mov r1 r2
imm r6 0
slt64 r6 r1 r6
jumpz r6 __tsf_strlen
imm r1 -1
__tsf_strlen:
call __tape_strnlen
mov r1 r0
load64 r0 r7 104
jump __tsf_text
__tsf_nullstr:
.lea r0 __tsf_null
imm r1 6
imm r6 0
slt64 r6 r2 r6
jumpz r6 __tsf_nullprec
jump __tsf_text
__tsf_nullprec:
slt64 r6 r2 r1
jumpz r6 __tsf_text
imm r1 0
jump __tsf_text
__tsf_char:
.st r7 0 r0 1
mov r0 r7
imm r1 1
__tsf_text:
load64 r3 r7 96
imm r6 1
and64 r3 r3 r6
load64 r2 r7 80
imm r4 0
imm r5 0
jump __tsf_print
%part 6
__tape_vnext:
load64 r1 r7 384
.ld r0 r1 0 1
imm r2 1
add64 r1 r1 r2
store64 r7 384 r1
ret
__tape_varg:
load64 r1 r7 392
load64 r2 r7 400
jumpz r2 __tv_arg_load
ne r2 r1 r2
jumpz r2 __tv_arg_empty
__tv_arg_load:
load64 r0 r1 0
imm r2 8
add64 r1 r1 r2
store64 r7 392 r1
imm r2 1
ret
__tv_arg_empty:
ret
__tape_vformat:
load64 r1 r1 0
imm r2 0
__tape_dynformat:
store64 r7 384 r0
store64 r7 392 r1
store64 r7 400 r2
__tv_loop:
call __tape_vnext
jumpz r0 __tape_fmt_end
imm r1 37
ne r1 r0 r1
jumpz r1 __tv_percent
__tv_char:
call __tape_putchar
jump __tv_loop
__tv_percent:
call __tape_vnext
imm r1 37
ne r1 r0 r1
jumpz r1 __tv_char
imm r2 -1
store64 r7 408 r2
imm r2 0
store64 r7 424 r2
__tv_flags:
%part 7
__tv_flag_add:
load64 r2 r7 424
or64 r2 r2 r1
store64 r7 424 r2
call __tape_vnext
jump __tv_flags
__tv_width:
call __tv_number
jumpz r5 __tv_overflow
store64 r7 416 r4
imm r1 46
ne r1 r0 r1
jumpz r1 __tv_prec
jump __tv_len
__tv_prec:
call __tape_vnext
call __tv_number
jumpz r5 __tv_overflow
store64 r7 408 r4
__tv_len:
imm r4 32
imm r3 0
imm r1 104
ne r1 r0 r1
jumpz r1 __tv_short
imm r1 108
ne r1 r0 r1
jumpz r1 __tv_long
imm r1 122
ne r1 r0 r1
jumpz r1 __tv_wide
imm r1 106
ne r1 r0 r1
jumpz r1 __tv_wide
imm r1 116
ne r1 r0 r1
jumpz r1 __tv_wide
jump __tv_spec
__tv_short:
call __tape_vnext
imm r3 1
imm r4 48
imm r1 104
ne r1 r0 r1
jumpz r1 __tv_char_width
jump __tv_spec
__tv_char_width:
call __tape_vnext
imm r3 1
imm r4 56
jump __tv_spec
__tv_long:
call __tape_vnext
imm r3 2
imm r4 0
imm r1 108
ne r1 r0 r1
jumpz r1 __tv_wide
jump __tv_spec
__tv_wide:
call __tape_vnext
imm r3 1
imm r4 0
__tv_spec:
store64 r7 432 r4
store64 r7 440 r0
store64 r7 448 r3
%part 8
jump __tv_error
__tv_text:
load64 r3 r7 448
jumpz r3 __tv_text_arg
imm r1 2
ne r1 r3 r1
jumpz r1 __tv_wtext
jump __tv_error
__tv_text_arg:
call __tape_varg
jumpz r2 __tv_error
jump __tv_field
__tv_wtext:
call __tape_varg
jumpz r2 __tv_error
load64 r1 r7 416
load64 r2 r7 408
load64 r3 r7 424
load64 r4 r7 440
imm r5 115
ne r5 r4 r5
jumpz r5 __tv_wstr
imm r5 99
ne r5 r4 r5
jumpz r5 __tv_wchar
jump __tv_error
__tv_wstr:
call __tsf_wide
jump __tv_loop
__tv_wchar:
call __tsf_wchar
jump __tv_loop
__tv_flt:
load64 r3 r7 448
imm r1 1
ne r1 r3 r1
jumpz r1 __tv_error
call __tape_varg
jumpz r2 __tv_error
load64 r1 r7 416
load64 r2 r7 408
load64 r3 r7 424
load64 r4 r7 440
call __tsf_float
jump __tv_loop
__tv_dec:
call __tape_varg
jumpz r2 __tv_error
load64 r1 r7 432
shl64 r0 r0 r1
shr64 r0 r0 r1
jump __tv_field
__tv_cnt:
call __tape_varg
jumpz r2 __tv_error
load64 r1 r7 432
call __tsf_count
jump __tv_loop
__tv_uns:
call __tape_varg
jumpz r2 __tv_error
load64 r1 r7 432
shl64 r0 r0 r1
lshr64 r0 r0 r1
__tv_field:
load64 r1 r7 416
load64 r2 r7 408
load64 r3 r7 424
load64 r4 r7 440
call __tsf_field
jump __tv_loop
__tv_overflow:
call __tsf_overflow
jump __tape_fmt_end
__tv_error:
imm r6 512
add64 r6 r7 r6
imm r0 -1
store64 r6 24 r0
jump __tape_fmt_end
__tv_number:
imm r1 42
ne r1 r0 r1
jumpz r1 __tv_star
imm r4 0
__tv_digit:
imm r3 48
sub64 r3 r0 r3
imm r5 10
ult64 r2 r3 r5
jumpz r2 __tv_number_done
mul64 r4 r4 r5
add64 r4 r4 r3
imm r5 2147483647
ult64 r5 r5 r4
jumpz r5 __tv_next_digit
imm r5 0
ret
__tv_next_digit:
call __tape_vnext
jump __tv_digit
__tv_star:
call __tape_varg
jumpz r2 __tv_number_missing
imm r1 32
shl64 r4 r0 r1
shr64 r4 r4 r1
call __tape_vnext
__tv_number_done:
imm r5 1
ret
__tv_number_missing:
imm r5 0
ret
%part 9
__tss_space:
imm r1 32
eq r1 r0 r1
imm r2 9
sub64 r2 r0 r2
imm r3 5
ult64 r2 r2 r3
or64 r0 r1 r2
ret
__tss_skip:
mov r4 r0
imm r5 1
__tss_skip_next:
.ld r0 r4 0 1
call __tss_space
jumpz r0 __tss_skip_end
add64 r4 r4 r5
jump __tss_skip_next
__tss_skip_end:
mov r0 r4
ret
__tss_digit:
imm r6 48
sub64 r3 r0 r6
imm r6 10
ult64 r6 r3 r6
jumpz r6 __tss_alpha
ret
__tss_alpha:
imm r6 32
or64 r0 r0 r6
imm r6 97
sub64 r3 r0 r6
imm r6 26
ult64 r6 r3 r6
jumpz r6 __tss_not_digit
imm r6 10
add64 r3 r3 r6
ret
__tss_not_digit:
imm r3 255
ret
__tss_num:
store64 r7 0 r0
store64 r7 8 r3
mov r4 r0
mov r5 r2
imm r6 1
imm r2 0
store64 r7 16 r2
store64 r7 24 r2
jumpz r5 __tss_no_num
.ld r0 r4 0 1
imm r3 45
ne r3 r0 r3
jumpz r3 __tss_minus
imm r3 43
ne r3 r0 r3
jumpz r3 __tss_sign
jump __tss_base
__tss_minus:
store64 r7 16 r6
__tss_sign:
add64 r4 r4 r6
sub64 r5 r5 r6
jumpz r5 __tss_no_num
__tss_base:
.ld r0 r4 0 1
imm r3 48
ne r3 r0 r3
jumpz r3 __tss_zero
jumpz r1 __tss_dec
jump __tss_ready
__tss_zero:
jumpz r1 __tss_octal
imm r3 16
ne r3 r1 r3
jumpz r3 __tss_prefix
jump __tss_ready
__tss_octal:
imm r1 8
__tss_prefix:
imm r3 2
ult64 r3 r3 r5
jumpz r3 __tss_ready
.ld r0 r4 1 1
imm r3 32
or64 r0 r0 r3
imm r3 120
ne r3 r0 r3
jumpz r3 __tss_hex_digit
jump __tss_ready
__tss_hex_digit:
.ld r0 r4 2 1
call __tss_digit
imm r6 16
ult64 r3 r3 r6
jumpz r3 __tss_ready
mov r1 r6
imm r6 2
add64 r4 r4 r6
sub64 r5 r5 r6
jump __tss_ready
__tss_dec:
imm r1 10
__tss_ready:
store64 r7 32 r4
imm r2 0
imm r3 -1
load64 r6 r7 8
jumpz r6 __tss_limit
imm r3 9223372036854775807
load64 r6 r7 16
add64 r3 r3 r6
__tss_limit:
store64 r7 40 r3
.udiv r6 r3 r1
store64 r7 48 r6
.umod r6 r3 r1
store64 r7 56 r6
__tss_num_next:
jumpz r5 __tss_num_end
.ld r0 r4 0 1
call __tss_digit
ult64 r6 r3 r1
jumpz r6 __tss_num_end
load64 r6 r7 48
ult64 r0 r6 r2
jumpz r0 __tss_equal_limit
jump __tss_range
__tss_equal_limit:
ne r6 r6 r2
jumpz r6 __tss_check_last
jump __tss_accum
__tss_check_last:
load64 r6 r7 56
ult64 r6 r6 r3
jumpz r6 __tss_accum
__tss_range:
imm r6 1
store64 r7 24 r6
load64 r2 r7 40
jump __tss_advance
__tss_accum:
mul64 r2 r2 r1
add64 r2 r2 r3
__tss_advance:
imm r6 1
add64 r4 r4 r6
sub64 r5 r5 r6
jump __tss_num_next
__tss_num_end:
load64 r6 r7 32
ne r6 r4 r6
jumpz r6 __tss_no_num
mov r0 r2
mov r1 r4
load64 r2 r7 24
load64 r3 r7 16
load64 r6 r7 8
jumpz r2 __tss_apply_sign
jumpz r6 __tss_num_status
__tss_apply_sign:
imm r6 0
jumpz r3 __tss_num_status
sub64 r0 r6 r0
__tss_num_status:
imm r6 1
add64 r2 r2 r6
ret
__tss_no_num:
imm r0 0
load64 r1 r7 0
imm r2 0
ret
__tape_strtol:
store64 r7 104 r0
store64 r7 112 r1
store64 r7 120 r2
store64 r7 128 r3
jumpz r2 __tss_long_start
imm r6 2
ult64 r6 r2 r6
jumpz r6 __tss_long_base
jump __tss_long_bad
__tss_long_base:
imm r6 36
ult64 r6 r6 r2
jumpz r6 __tss_long_start
__tss_long_bad:
.lea r6 __cx_errno
imm r0 22
store64 r6 0 r0
imm r0 0
ret
__tss_long_start:
call __tss_skip
load64 r1 r7 120
imm r2 -1
load64 r3 r7 128
call __tss_num
jumpz r2 __tss_long_empty
imm r6 2
ne r6 r2 r6
jumpz r6 __tss_long_range
jump __tss_long_end
__tss_long_empty:
load64 r1 r7 104
jump __tss_long_end
__tss_long_range:
.lea r6 __cx_errno
imm r2 34
store64 r6 0 r2
__tss_long_end:
load64 r6 r7 112
jumpz r6 __tss_long_done
store64 r6 0 r1
__tss_long_done:
ret
%part 10
__tss_start:
jumpz r0 __tss_mark_eof
store64 r7 64 r0
store64 r7 72 r0
imm r1 0
store64 r7 80 r1
ret
__tss_ws:
load64 r0 r7 64
call __tss_skip
store64 r7 64 r0
ret
__tss_literal:
load64 r1 r7 64
.ld r2 r1 0 1
jumpz r2 __tss_eof
eq r0 r0 r2
jumpz r0 __tss_finish
imm r2 1
add64 r1 r1 r2
store64 r7 64 r1
ret
__tss_number:
store64 r7 88 r3
store64 r7 96 r4
store64 r7 104 r0
store64 r7 112 r1
mov r2 r0
load64 r0 r7 64
.ld r3 r0 0 1
jumpz r3 __tss_eof
mov r3 r5
call __tss_num
jumpz r2 __tss_finish
load64 r3 r7 112
jumpz r3 __tss_lone_zero
imm r4 16
ne r3 r3 r4
jumpz r3 __tss_lone_zero
jump __tss_number_done
__tss_lone_zero:
load64 r3 r7 32
load64 r4 r7 64
sub64 r4 r3 r4
imm r5 2
ult64 r4 r4 r5
jumpz r4 __tss_number_done
imm r5 1
add64 r4 r3 r5
ne r4 r4 r1
jumpz r4 __tss_lone_digit
jump __tss_number_done
__tss_lone_digit:
.ld r4 r3 0 1
imm r5 48
ne r4 r4 r5
jumpz r4 __tss_lone_x
jump __tss_number_done
__tss_lone_x:
.ld r4 r1 0 1
imm r5 32
or64 r4 r4 r5
imm r5 120
ne r4 r4 r5
jumpz r4 __tss_lone_width
jump __tss_number_done
__tss_lone_width:
load64 r4 r7 64
sub64 r4 r1 r4
load64 r5 r7 104
ult64 r4 r4 r5
jumpz r4 __tss_number_done
jump __tss_finish
__tss_number_done:
store64 r7 64 r1
call __tss_store
jump __tss_assign
__tss_count:
store64 r7 88 r3
store64 r7 96 r4
load64 r0 r7 64
load64 r1 r7 72
sub64 r0 r0 r1
call __tss_store
imm r0 1
ret
__tss_store:
load64 r3 r7 88
jumpz r3 __tss_finish
load64 r4 r7 96
imm r2 1
ne r2 r4 r2
jumpz r2 __tss_store1
imm r2 2
ne r2 r4 r2
jumpz r2 __tss_store2
imm r2 4
ne r2 r4 r2
jumpz r2 __tss_store4
store64 r3 0 r0
ret
__tss_store1:
.st r3 0 r0 1
ret
__tss_store2:
.st r3 0 r0 2
ret
__tss_store4:
.st r3 0 r0 4
ret
__tss_text:
store64 r7 88 r3
store64 r7 96 r4
mov r5 r0
load64 r4 r7 64
.ld r0 r4 0 1
jumpz r0 __tss_eof
load64 r6 r7 96
jumpz r6 __tss_char_item
jump __tss_text_next
__tss_char_item:
mov r1 r4
mov r2 r5
imm r6 1
__tss_char_count:
.ld r0 r1 0 1
jumpz r0 __tss_finish
add64 r1 r1 r6
sub64 r2 r2 r6
jumpz r2 __tss_text_next
jump __tss_char_count
__tss_text_next:
jumpz r5 __tss_text_end
.ld r0 r4 0 1
jumpz r0 __tss_text_end
load64 r6 r7 96
jumpz r6 __tss_text_copy
call __tss_space
jumpz r0 __tss_text_byte
jump __tss_text_end
__tss_text_byte:
.ld r0 r4 0 1
__tss_text_copy:
imm r6 1
load64 r3 r7 88
jumpz r3 __tss_text_move
.st r3 0 r0 1
add64 r3 r3 r6
store64 r7 88 r3
__tss_text_move:
add64 r4 r4 r6
sub64 r5 r5 r6
jump __tss_text_next
__tss_text_end:
store64 r7 64 r4
load64 r3 r7 88
jumpz r3 __tss_assign
load64 r6 r7 96
jumpz r6 __tss_assign
imm r0 0
.st r3 0 r0 1
__tss_assign:
load64 r3 r7 88
imm r0 1
jumpz r3 __tss_ok
load64 r1 r7 80
add64 r1 r1 r0
store64 r7 80 r1
__tss_ok:
ret
__tss_eof:
load64 r0 r7 80
jumpz r0 __tss_mark_eof
jump __tss_finish
__tss_mark_eof:
imm r0 -1
store64 r7 80 r0
__tss_finish:
imm r0 0
ret
