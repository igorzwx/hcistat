# hcistat

A standalone, plain-text HCI TX/RX bit-rate monitor for Linux Bluetooth adapters.

## PURPOSE

`hcistat` samples byte counters for each local HCI (Bluetooth adapter) and prints the actual over-the-air transmit bit rate, in plain text (bits per second), once per interval. 

It is a lightweight, scriptable companion for tuning BlueALSA (`bluealsad`) codec options -- e.g. comparing measured throughput against the configured `--aac-bitrate` in CBR vs VBR mode.

## USAGE

    ./hcistat [OPTION]... [DELAY]
    
    -h, --help     print usage and exit
    -V, --version  print version and exit
        --info     print purpose/usage info and exit
    DELAY          refresh interval in seconds (default: 1)

## METHOD

1. Configure `bluealsad`'s AAC options (e.g. `--aac-bitrate=320000`, with or without `--aac-vbr`).
2. Play audio and run `hcistat` in parallel to observe real throughput.
3. Compare the printed b/s values against the logged "Applied encoder configuration" bit rate.
4. Listen on the BT headset to judge perceived audio quality alongside the measured throughput.

## EXAMPLE

```bash
bluealsad: I: AAC: Applied encoder configuration: object type: MPEG-2 AAC-LC, bit rate mode: CBR, bit rate: 320000 b/s, peak bit rate: 320000 b/s, bandwidth: 17000 Hz, afterburner: on, LATM: v1
```

```bash
$ hcistat 
hci0: 333264 b/s
hci0: 341016 b/s
hci0: 333272 b/s
hci0: 333264 b/s
hci0: 333264 b/s
hci0: 333272 b/s
```

## NOTES

- Static, standalone tool: no BlueALSA/BlueZ source dependency beyond `libbluetooth`'s `hci_devinfo()`.
- Measures whole-adapter TX traffic (includes RTP/L2CAP/AVDTP framing overhead and any other simultaneous Bluetooth traffic on that adapter).
- Not part of the `bluez-alsa` build system; builds independently.

## BUILD

Build-Deps: `libbluetooth-dev`

    gcc -o hcistat hcistat.c -lbluetooth

## LICENSE

MIT (see LICENSE file), same as BlueALSA.
