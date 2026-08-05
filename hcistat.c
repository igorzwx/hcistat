/* hcistat.c - standalone HCI TX/RX bit-rate monitor
 * SPDX-FileCopyrightText: 2026 igorzwx
 * SPDX-License-Identifier: MIT
 */
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <bluetooth/bluetooth.h>
#include <bluetooth/hci.h>
#include <bluetooth/hci_lib.h>

#define HCISTAT_VERSION "1.0"

static size_t get_devinfo(struct hci_dev_info di[HCI_MAX_DEV]) {
    size_t num = 0;
    for (size_t i = 0; i < HCI_MAX_DEV; i++)
        if (hci_devinfo(i, &di[num]) == 0)
            num++;
    return num;
}

static void print_help(const char *prog) {
    printf(
"usage: %s [OPTION]... [DELAY]\n"
"  -h, --help     print this help and exit\n"
"  -V, --version  print version and exit\n"
"      --info     print purpose/usage info and exit\n"
"  DELAY           refresh interval in seconds (default: 1)\n",
            prog);
}

static void print_version(void) {
    printf("hcistat %s\n", HCISTAT_VERSION);
}

static void print_info(void) {
    printf(
"hcistat %s - standalone Bluetooth HCI bit-rate monitor\n\n"
"PURPOSE\n"
"  hcistat samples byte counters for each local HCI (Bluetooth adapter)\n"
"  and prints the actual over-the-air transmit bit rate, in plain text\n"
"  (bits per second), once per interval. It is a lightweight, scriptable\n"
"  companion to bluealsad's --aac-* options, letting you correlate the\n"
"  configured AAC bit rate/mode (CBR vs VBR) with real HCI throughput.\n\n"
"USAGE\n"
"  Start bluealsad with the desired AAC configuration, play audio, then\n"
"  run 'hcistat [DELAY]' in another terminal and compare the printed\n"
"  b/s values against the 'Applied encoder configuration' log line.\n\n"
"NOTES\n"
"  - Static, standalone tool: not part of the bluez-alsa build system.\n"
"  - Measures whole-adapter TX traffic (includes RTP/L2CAP/AVDTP\n"
"    overhead and any other simultaneous Bluetooth traffic).\n\n"
"LICENSE\n"
"  SPDX-License-Identifier: MIT (same license as BlueALSA)\n",
            HCISTAT_VERSION);
}

int main(int argc, char *argv[]) {

    int opt;
    const char *opts = "hV";
    const struct option longopts[] = {
        { "help",    no_argument, NULL, 'h' },
        { "version", no_argument, NULL, 'V' },
        { "info",    no_argument, NULL, 'i' },
        { 0, 0, 0, 0 },
    };

    while ((opt = getopt_long(argc, argv, opts, longopts, NULL)) != -1)
        switch (opt) {
        case 'h':
            print_help(argv[0]);
            return EXIT_SUCCESS;
        case 'V':
            print_version();
            return EXIT_SUCCESS;
        case 'i':
            print_info();
            return EXIT_SUCCESS;
        default:
            fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
            return EXIT_FAILURE;
        }

    int delay_sec = optind < argc ? atoi(argv[optind]) : 1;
    if (delay_sec <= 0)
        delay_sec = 1;

    struct hci_dev_info devices[HCI_MAX_DEV];
    unsigned long prev_tx[HCI_MAX_DEV] = { 0 };
    int have_prev = 0;

    for (;;) {

        size_t count = get_devinfo(devices);

        for (size_t i = 0; i < count; i++) {

            unsigned long tx = devices[i].stat.byte_tx;

            if (have_prev) {
                unsigned long delta = tx - prev_tx[i];
                unsigned long bits_per_sec = (delta * 8) / delay_sec;
                printf("%s: %lu b/s\n", devices[i].name, bits_per_sec);
            }

            prev_tx[i] = tx;
        }

        have_prev = 1;
        fflush(stdout);
        sleep(delay_sec);
    }

    return EXIT_SUCCESS;
}
