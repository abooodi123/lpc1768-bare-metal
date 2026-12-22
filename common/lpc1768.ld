/* LPC1768 (Cortex-M3) — minimal needed parts */

ENTRY(Reset_Handler)

/* Memory map */
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 512K
  SRAM  (rwx) : ORIGIN = 0x10000000, LENGTH = 32K
}

/* Stack at top of SRAM */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

/* Sections */
SECTIONS
{
  .text :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector*))         /* vector table */
    KEEP(*(.isr_vector_tbl*))     /* (your original name, if used) */
    *(.text*)
    *(.rodata*)
    *(.glue_7) *(.glue_7t)
    *(.eh_frame*)
    . = ALIGN(4);
    _etext = .;
  } > FLASH

  /* Initialized data: runs in SRAM, loads from FLASH */
  .data : AT (ADDR(.text) + SIZEOF(.text))
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > SRAM

  /* Load address for copying .data in startup */
  _sidata = LOADADDR(.data);

  /* Zero-initialized data in SRAM */
  .bss (NOLOAD) :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > SRAM
}
