# Led8x8x8 Library

An Arduino library for controlling an 8x8x8 LED cube.
Works with led cubes that use shift registers to control the LEDs (multiplexing).

## Output Format

The library outputs the serial data on the specified pins (see examples folder), in this format:

- The first 64 bits are the layer data
- The next 8 bits are the layer select data: only one bit is high at a time, indicating which layer is currently being updated.
- This is repeated for each layer of the cube (8 layers total).

### Shift Register Setup

The control logic is built from 9 shift registers chained together:

Arduino -> First Shift Register -> Second Shift Register -> ... -> Ninth Shift Register

- First Register: 8 outputs select the layer.
- 2-9. Registers: 8x8 outputs each control the LEDs in the layers.
