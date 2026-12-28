.data
.balign 16
.globl _binary_initial_bin_start
_binary_initial_bin_start:
.incbin "initial.bin"
.balign 16
.globl _binary_films_bin_start
_binary_films_bin_start:
.incbin "films.bin"
