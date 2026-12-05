#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* POC on BA1 (STM32H750): board-specific copy of the guitarAmp build strap.
 * The POC exists to exercise the codec path, so it defaults to enabled.
 * Set to 0 (or pass -DGUITARAMP_CODEC_ENABLE=0) for LED/console/I2C scan only. */
#ifndef GUITARAMP_CODEC_ENABLE
#define GUITARAMP_CODEC_ENABLE 1
#endif

#if (GUITARAMP_CODEC_ENABLE != 0) && (GUITARAMP_CODEC_ENABLE != 1)
#error "GUITARAMP_CODEC_ENABLE must be 0 or 1"
#endif
#endif
