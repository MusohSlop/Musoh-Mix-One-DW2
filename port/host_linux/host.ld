/* host.ld: the Linux host's two objects (host_linux.o, vk.o) made one, with their data gathered into sections of
   their own names (ld -r, port/host_linux/build.sh). The program's link script (tools/pc_port/pc_link.py,
   link_script) puts .host_rodata, .host_data and .host_bss after the code, outside the PS2 RAM window: the window
   is the game's memory, and what lies in it after the game's own data is taken from the game's heap. */
SECTIONS
{
  .host_rodata : { *(.rodata .rodata.*) }
  .host_data   : { *(.data .data.*) }
  .host_bss    : { *(.bss .bss.* COMMON) }
}
