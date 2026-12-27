# Anduril Flashlight Firmware + FSM Flashlight UI Toolkit

Anduril is a user interface for flashlights.  It is written with FSM, a UI
toolkit for flashlights.

What is FSM?  The "SM" means "Spaghetti Monster", and the "F" can be any F word
you like, such as "Flashlight" or whatever suits your mood.  FSM also means
"Finite State Machine", which is the type of abstraction used for defining user
interfaces.  It is like a flowchart turned into executable code.


## Fork changes

This fork tracks ToyKeeper's Anduril (currently based on the official
r2026-12-11 release) and adds an optional floor-to-ceiling
auto tint mode (`USE_AUTO_TINT_CEILING`, off by default upstream).

With it enabled, auto tint goes from the ramp floor (100% of the first
channel) to the ramp ceiling (100% of the other channel), instead of across
the whole 1-150 range.  Above the ceiling the tint stays put, so turbo only
changes brightness.  It follows whichever ramp is active (smooth, stepped,
or Simple UI), and any floor or ceiling changes made in ramp config.
Reversing the direction works the same as before.

Supported lights: hank-emisar-2ch (0135), hank-noctigon-kr4-2ch (0215),
hank-noctigon-m44 (0143), hank-emisar-d4k-3ch (0151), sofirn-blf-lt1 (0621),
sofirn-blf-lt1-t1616 (0622), sofirn-lt1s-pro (0623).

To enable it in your own build, add this to the light's `anduril.h`:

    #define USE_AUTO_TINT_CEILING
    //#define AUTO_TINT_BOOST 7  // optional extra power toward the ceiling, in 1/64ths

Prebuilt hex files with it enabled are in [`builds/`](builds/), for all of
the above.  Do a factory reset after flashing.

sofirn-blf-lt1 (0621, attiny85) is too full to fit auto tint ceiling as it
is, so with `USE_AUTO_TINT_CEILING` its build drops bike flasher (see its
`hwdef.h`).  That removes one setting and one strobe-channel byte, so its
settings layout differs from the official 0621 build: tools that edit
settings by the official r2026-12-11 map will not match it.

It also adds an optional gentler candle mode (`USE_GENTLE_CANDLE`, off by
default).  Candle mode adds its flicker in ramp steps, and near the floor each
step is a much bigger change in light, so the flicker looks stronger and faster
there.  With this enabled, the flicker below level 60 is scaled down, by default
half-way between the original and the same relative change in light as at level
60; from there up, nothing changes.  The timing, randomness and average
brightness stay the same.  To enable it, add
this to the light's `anduril.h`:

    #define USE_GENTLE_CANDLE
    //#define CANDLE_GENTLENESS 128  // 0: original, 128: half-way, 256: fully
    //#define CANDLE_STEADY_LEVEL 60  // no change from this level up

On hank-noctigon-kr4-nofet (0212), hank-emisar-d1v2-nofet (0125),
hank-lume-x1 (0281) and hank-lume-x1-32w (0282) it also goes between ramp
steps, to keep the low levels smooth.  On 0281 and 0282 the flicker also stays
out of the firefly levels (1 to 5), because those are spaced much farther
apart; that makes the dimmest candle a little brighter.  There are prebuilt
hex files for 0212, 0281 and 0282 in [`builds/`](builds/), with the same
settings layout as the official builds.

Two optional settings adapt it to a light's ramp: `CANDLE_RAMP_ZERO` (how far
below level 0 the ramp's curve would reach zero light) and `CANDLE_MIN_LEVEL`
(lowest ramp level the flicker may use).

The files in `builds/` are built from this fork on r2026-12-11 and report
version `NNNN.2026-12-11`.  They were made with the same toolchain as the
official release (gcc-avr 14 and avr-libc 2.2 from Ubuntu 26.04, with the
Microchip ATtiny DFP 3.1.260 for attiny1634/attiny85 and 3.4.278 for
attiny1616); built from unmodified r2026-12-11 code, that toolchain gives
hex files identical to ToyKeeper's official ones for all of these lights.
For avr32dd20 (0281, 0282), use the Microchip AVR-Dx DFP 2.8.343 as usual.
The files here were made without it, using avr-libc plus the same EEPROM write
routine as in the official builds, which also gives identical files from
unmodified code.


## Using Anduril

Anduril has many features, but the only things a person *really* needs to know
to use it are:

  - Click for on/off
  - Hold to change brightness

For more in-depth use, read its [user manual](docs/anduril-manual.md)
for full details.

If you want to know what changed recently, check the [ChangeLog](ChangeLog.md).

For info about hardware-specific features, like what the channel modes are on
multi-channel lights, browse into the [hw/](hw/) directories to find the
hardware model and any hardware-specific documentation.


## Flashing Firmware

Get the latest updates by flashing new firmware!

A few things are needed to flash firmware:

  - A firmware ".hex" file.  Here's
    [how to find the right .hex file](docs/which-hex-file.md).

  - A flashing adapter.  The type of adapter depends on which MCU chip your
    light uses.  It may be an UPDI 3-pin adapter (attiny1616 and newer) or an
    AVR ISP 6-pin adapter (attiny85, attiny1634).

    **UPDI** typically uses a "pogo pin" adapter, with spring-loaded pins to
    hold against copper pads on the driver circuit.

    **AVR ISP** typically has two parts -- a USB device (like a USBASP), and a
    physical adapter (like a pogo pin adapter or SOIC8 clip).  SOIC8 is the
    least convenient, and is mostly only used on old models with attiny85
    chips.

  - A firmware flashing program.  A few compatible programs include
    `avrdude`, `pymcuprog`, and `ZFlasher`.

  - A computer or phone.  Almost any modern computer or phone should be able to
    do it, as long as you can plug the adapter in and run a flashing program.

One particularly useful guide is at https://anduril.click/ .

More info about installing flashing programs is below, in
[Flashing Programs](#flashing-programs).


## Compiling

The firmware can be deeply customized by modifying it and compiling your own
versions, and this is encouraged.

To compile the firmware, it is strongly recommended that you use a Linux
computer, ideally running Debian or Ubuntu (but almost any distro should work).
Virtual machines work well, such as running WSL inside Windows.  There is also
a Docker container available (TODO: add link(s) here), if that is more
convenient.

### Prerequisites:

- AVR toolchain packages:  
  `sudo apt install gcc-avr avr-libc binutils-avr`

- Other misc packages:  
  `sudo apt install git wget unzip bash`

- Atmel DFPs (Device Family Packs).  A small script is included to
  download and install these for you:  
  `./make dfp`

### Building

Use the `make` script included in this repo.  Run `./make --help` for details
about how to use it.  In most cases though, you should be able to just run
`./make` by itself to compile all available build targets.  Or give it a search
term to limit builds to only a few, like `./make hank boost` to build all
firmwares for Hanklights with optional boost drivers.

The compiled firmware goes into the `hex/` directory, ready to be used by any
firmware flashing program.


## Customizing Settings Per User

The build can be [customized per user](docs/per-user-config.md) by placing
overrides into the `users/myname/` directory and letting the build script know
your username.  That way, your favorite settings can be applied automatically
without having to modify the original source files.


## Flashing Programs

### AVRdude

AVRdude is recommended in most cases.

Usually avrdude installs in a single command:

`sudo apt install avrdude`

### PyMCUprog

PyMCUprog is used for 3-pin UPDI MCUs when avrdude >= 7.0 isn't available.

If you use `pymcuprog` to flash firmware, a few extras are needed:

```sh
sudo apt install python3 python3-pip python3-venv
python3 -m venv .venv
source .venv/bin/activate
pip3 install pymcuprog
```

You'll need to `source .venv/bin/activate` every time you start a fresh shell,
if you want to use pymcuprog.  The activation lasts until the shell is
closed or until you run `deactivate`.


## Contributing

If you'd like to help, there are several ways...

  - ToyKeeper has a [Patreon site](https://patreon.com/ToyKeeper) for
    donations, to help figuratively and literally keep the lights on.

  - Send pull requests or patches, to improve things directly.  These can be
    code, documentation, tools, or anything you think is useful.

  - File bug reports for any problems you find.

  - Answer people's questions on public forums.  If the same questions come up
    a lot, consider adding it to the documentation here.

  - Ask manufacturers to use this firmware, and to support its development.

