# guitarAmp POC on BA1

STM32H750VB (BusAnalizer board "BA1") driving a ReSpeaker 2-Mics Pi HAT V2.0
(TLV320AIC3104). The POC copies guitarAmp's audio interface: SAI1 on PE2..PE6,
PLL2 = 49.152 MHz from the 8 MHz HSE, codec /RESET on PE0, I2C1 on PB6/PB7.
Its purpose is to find guitarAmp firmware and clocking mistakes before that
board is built. Hardware changes and wiring: see the POC proposal document.

`poc-onba1.ioc` is maintained by hand in CubeMX by the project owner only.

## First start (stage A)

Console: USART1 on SV1 (PA9 TX, PA10 RX), 115200 8N1. Expected output:

```
guitarAmp POC on BA1 (STM32H750)
CPU clock: 250000000 Hz
SAI1 kernel clock: 49151977 Hz
i2c: scanning I2C1 (PB6/PB7)
i2c: ACK at 0x18 (TLV320AIC3104)
i2c: 1 device(s), codec found
codec: starting
codec: state=2 result=0
```

`state=2 result=0` is `CODEC_APP_READY_MUTED` / `AIC3104_OK`. LED0 on = init
done; LED1 blinks at 1 Hz. Scope: MCLK 12.288 MHz (HAT pin 7), BCLK 3.072 MHz
(pin 12), FS 48 kHz (pin 35). Set `GUITARAMP_CODEC_ENABLE` to 0 in
`Core/Inc/app_config.h` to stop after the I2C scan.

## Shared code

These files are byte-identical copies of `firmwaredsp/Core` and must stay so,
so that a bug found here is fixed in guitarAmp too:

- `Inc/tlv320aic3104.h`, `Src/tlv320aic3104.c`
- `Inc/codec_board.h`, `Src/codec_board.c`
- `Inc/codec_app.h`, `Src/codec_app.c`

Check with:

```
for f in Inc/tlv320aic3104.h Src/tlv320aic3104.c Inc/codec_board.h Src/codec_board.c Inc/codec_app.h Src/codec_app.c; do cmp firmwaredsp/Core/$f poc-onba1/Core/$f; done
```

POC-only files: `app_config.h` (codec enabled by default), `poc_console.*`
(blocking USART1 console; the .ioc has no UART DMA), `poc_i2c_scan.*`.
The SAI1 interrupt is served by the CubeMX-generated `SAI1_IRQHandler`, which
calls `HAL_SAI_IRQHandler` for both blocks, so `codec_app_irq()` is not used.
