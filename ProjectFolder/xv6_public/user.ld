OUTPUT_FORMAT("elf32-i386", "elf32-i386", "elf32-i386")
ENTRY(main)

SECTIONS
{
  . = 0;

  .text : {
    *(.text .text.*)
  }

  .rodata : {
    *(.rodata .rodata.*)
  }

  .data : {
    *(.data .data.*)
  }

  .bss : {
    *(.bss .bss.* COMMON)
  }

  /DISCARD/ : {
    *(.note.gnu.property .note.GNU-stack .eh_frame .eh_frame_hdr .comment)
  }
}
