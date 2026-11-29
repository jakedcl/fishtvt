#pragma once

// fishtvt configuration for Neumi/open_echo TUSS4470 Arduino firmware.
// Keep this file beside the upstream TUSS4470_arduino.ino when compiling.

// ---------------------- DRIVE FREQUENCY SETTINGS ----------------------
#define DRIVE_FREQUENCY 200000
const int DRIVE_FREQUENCY_TIMER_DIVIDER = (16000000 / (2 * DRIVE_FREQUENCY)) - 1;

// ---------------------- BANDPASS FILTER SETTINGS ----------------------
// TUSS4470 datasheet Table 7.1: 0x1E selects the ~200 kHz band-pass filter.
#define FILTER_FREQUENCY_REGISTER 0x1E

// Must match NUM_SAMPLES in the OpenEcho Python viewer.
#define NUM_SAMPLES 1800

// Ignore initial transducer ring-down samples.
#define BLINDZONE_SAMPLE_END 100

// Initial echo-detection threshold.
#define THRESHOLD_VALUE 0x1F

// Select the strongest post-blind-zone sample for initial bench testing.
#define USE_DEPTH_OVERRIDE 1
