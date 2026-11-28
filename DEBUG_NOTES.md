# Atari 5200 / A8 debugging with cc65 and Altirra

## 1. Build with symbols

For A8, use `-t atari` 
For A5200, use `-t atari5200` 

```bash
cl65 -t atari -C atari-xex.cfg -O -g `
    -m test.map -vm -Ln test.lbl `
    -Wl '--dbgfile,test.dbg' `
    main.c fs1line.s -o test.bin
```

| Flag | Purpose |
|---|---|
| `-g` | Generate debug information |
| `-m <FILENAME>.map` | Linker memory map |
| `-vm` | Verbose map, including module contributions |
| `-Ln <FILENAME>.lbl` | VICE-format labels with linked addresses |
| `-Wl '--dbgfile,<FILENAME>.dbg'` | Pass debug-file option to ld65 (not directly to cl65) |
| `-v` | Show build commands |
| `-Wa`, `-Wc`, `-Wl` | Pass options to assembler, compiler, linker respectively |


The `.lst` file shows instructions, opcodes and segment-relative offsets. The `.map` shows final segment addresses and exported symbols. The `.lbl` is convenient for Altirra; `.dbg` contains more detailed debug metadata.

### Getting Internal Lables for Break/Trace Points

When debugging my FS1 line drawing chnages, I could see  L1DDF was present in the .o file
but not in .lbl, .map.  Manually exporting the lables worked. 

```asm
.debuginfo on
.export L1DDF, L1DF0, L1DEC, L1C55, L1E4A, L1ECC, SCRNP
.exportzp SPZ, FRMBUFHI, ACZ, XLZ, YLZ, COLZ
```


### Alignment warnings

Inspect the map's module and segment alignment columns or `od65
--dump-segments`. An assembler `.align $100` requires the linker to place the
segment at a compatible address. For page-aligned LUTs in RODATA:

```text
RODATA: load = ROM, type = ro, align = $100;
```

Display lists can share a 1 KB-aligned DLIST segment as long as neither crosses a 1 KB boundary. Verify with linker assertions where appropriate.

## 2. Altirra Debugging.

* For 800/XL/XE
  * Select the correct system
  * Hold OPTION or disable BASIC on XL/XE systems

* For 5200
  * Select the correct machine and cartridge mapping. So far cc65 
    as I've been using it produces 16k one-chip files.


* In `System > Configure System > CPU`, enable **Record instruction history**
  before reproducing a crash. Menu wording may vary by version.

* Cold reset after loading a rebuilt cartridge. Do not reset immediately after
  a crash: capture history first.

* Load the matching symbol file in the debugger console:

```text
.loadsym "D:\Dev\ATARI\5200\linetest.lbl"
x PLOTL
x L1DDF
```

`.reload` rereads loaded symbol files. 

## 3. Useful Altirra Debugger Commands


| Command | Purpose |
|---|---|
| `.help bp` | Help for a command |
| `g` | Resume execution |
| `t` | Execute one instruction (step into) |
| `gr` | Run until return; use caution with FS1's unusual stack unwind |
| `r` | Display CPU registers |
| `k` | Reconstructed call stack; may be unreliable after stack corruption |
| `u PLOTL` | Disassemble at a symbol |
| `u $0254` | Disassemble at an address |
| `db SPZ L2` | Display two bytes of memory |
| `db $01E0 L$20` | Dump last 32 bytes of the hardware stack |
| `h 50` | Last 50 recorded instructions |
| `h -c 500` | Longer history with compression |
| `bp PLOTL` | Stop on execution of a routine |
| `ba w $0212 L2` | Stop on write to a two-byte range |
| `bl` | List breakpoints |
| `bc 2` | Remove breakpoint number 2 (check bl first) |
| `bc *` | Remove all breakpoints |
| `.antic` / `.gtia` / `.pokey` | Inspect chip state |
| `.dumpdlist` | Inspect display list |
| `.restart` | Cold reset |
| `.warmreset` | Warm reset |

## 4. Console logging and tracepoints

Tracepoints print without stopping the emulated program:

```text
bt PLOTL "PLOTL: (%u,%u)->(%u,%u) S=$%02X" db(X1) db(Y1) db(X2) db(Y2) s
bt L1DDF "Discarding return address: S=$%02X" s
bt SCRNP "Calculating screen pointer"
bta w SPZ L2
```

`db(symbol)` and `dw(symbol)` read byte and little-endian word values in expressions. They are distinct from the standalone memory dump command `db`.

For memory write tracing, start with the default `bta` message. See `.help bta` and `.help .printf` for formatting options.

Log to disk to avoid losing output when the console buffer fills:

```text
.logopen "C:\temp\fs1-debug.log"
g
```

After stopping execution:

```text
.logclose
```


Do not use a non-stopping tracepoint at an IRQ entry during a runaway BRK loop:
it floods the console. Use a stopping breakpoint instead.


## 5. Reading CPU state

Example: `A=C0 X=14 Y=0C S=F5 P=F4`.

| Register | Meaning |
|---|---|
| A | Accumulator |
| X, Y | Index registers |
| S | Hardware stack pointer; stack is $0100–$01FF, grows downward |
| P | Processor status (flags) |
| PC | Program counter, address of executing instruction |

P bits from 7 to 0: N (negative), V (overflow), unused, B (break marker in
stacked status), D (decimal), I (IRQ disable), Z (zero), C (carry).

*IMP* cc65 C software stack (`c_sp`, or `sp` in older runtime versions) is
separate from the hardware stack. Verify both when diagnosing memory
corruption.

`JSR` pushes a two-byte return address; `RTS` pulls it and adds one. `RTI`
pulls status, PC low and PC high without adding one. Stack pointer S points to
the next free slot, so the next pulled byte is at $0100 + (S+1), with 8-bit
wraparound.

## 6. Bug Investigation  Workflow

1. Check cartridge mapping on A52, check BASIC on XL/XE, 
    initialized pointers, and current symbols.  Reproduce with 
    cold boot.

2. Reduce to one deterministic failing code line. Use known inputs 
  when possible.

3.  Catch the first unexpected control-flow transition, not the final crash. 
   History `h` can help 

```text
bp $FC00
h 50
```


5. Look for invalid RTS/RTI destinations, indirect jumps, or BRK instructions.
  If history is all zeros with repeated timestamps, enable instruction history
  and reproduce.

6. Check unexpected memory writes with access breakpoints. Set them after legitimate startup writes.

```text
ba w $0000
ba w $0212 L2
ba w $2F00 L$100
ba w $3F00 L$100
ba w $1800 L$800
```


7. In general, 
 linker placement, C stack space, and zero-page allocation. Compare copied code with ROM before executing
  self-modifying instructions.

   On the 5200, Verify ROM-to-RAM copy for any self-modifying code routines you use.

### Interrupt isolation (diagnostic only)

```c
// Disable ANTIC NMI (VBI/DLI). 
*(volatile unsigned char *)0xD40E = 0;

// Ddisable maskable IRQs.
__asm__("sei");
```

Test separately or together. SEI does not disable NMI or BRK. Do not call
VBI-dependent waits while NMI is disabled. Cold boot or restore the normal
interrupt configuration afterward. A crash disappearing with interrupts off is
not proof of an interrupt handler bug.

## References

- [cl65 manual](https://cc65.github.io/doc/cl65.html)
- [ca65 manual](https://cc65.github.io/doc/ca65.html)
- [ld65 manual](https://cc65.github.io/doc/ld65.html)
- [od65 manual](https://cc65.github.io/doc/od65.html)
- [Altirra debugger help snapshot (4.20-test17)](https://www.t2e.pl/www/files/2023-07-06/debughelp-4.20-test17-t2e.pl.html)
- Altirra's installed `.help` is preferable for version-specific syntax.

