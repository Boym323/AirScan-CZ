ENTRY(app_main)
MEMORY { APP (rwx) : ORIGIN = 0x20000280, LENGTH = 4096 }
SECTIONS {
 .app ORIGIN(APP) : {
  KEEP(*(.text.entry)) *(.text .text.*) *(.rodata .rodata.*)
  . = ALIGN(4); *(.data .data.*) . = ALIGN(4);
  __app_bss_start = .; *(.bss .bss.* COMMON) . = ALIGN(4); __app_bss_end = .;
 } > APP
 __app_end = .;
 ASSERT(__app_end <= ORIGIN(APP)+LENGTH(APP), "AirScan exceeds overlay")
 /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) *(.eh_frame*) *(.comment) *(.note.*) }
}
