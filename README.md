# Arduino LED Matrix Spotify Integration

Display your current Spotify song on the Arduino UNO R4 WiFi built-in 12x8 LED matrix as scrolling text.

## What this project does

- Connects UNO R4 WiFi to your WiFi network
- Polls your now-playing JSON endpoint every 10 seconds
- Shows the current track text (`songName`) on the onboard LED matrix with scroll animation

## Hardware and software

- Arduino UNO R4 WiFi
- Arduino IDE 2.x
- Libraries from Library Manager:
  - `ArduinoJson`
  - `ArduinoGraphics`

`Arduino_LED_Matrix` comes from the UNO R4 board core.

## How to get your JSON URL

If your public now-playing page is:

`https://nowplaying.aiden.tv/<YOUR_ID>`

then your JSON URL is:

`https://spotify.aidenwallis.co.uk/u/<YOUR_ID>?json=true`

### Example

Now-playing page:
`https://nowplaying.aiden.tv/621690590fa42b6e14340651`

JSON URL:
`https://spotify.aidenwallis.co.uk/u/621690590fa42b6e14340651?json=true`

## Setup

1. Open `spotify_r4_matrix/spotify_r4_matrix.ino` in Arduino IDE.
2. Set your WiFi details in the sketch:
   - `ssid`
   - `pass`
3. If needed, update `NOW_PLAYING_USER_ID` to your page ID.
4. Select board: **Arduino UNO R4 WiFi**.
5. Install required libraries from Library Manager.
6. Upload sketch.
7. Open Serial Monitor at `115200` baud to see connection and poll logs.

## Important note about credentials

This sketch keeps WiFi credentials in the `.ino` file by request. Before sharing screenshots or code, remove or replace your real SSID/password.

## Troubleshooting

- If HTTPS requests fail, update UNO R4 WiFi firmware using **Tools -> Firmware Updater** in Arduino IDE.
- If matrix text does not scroll, verify `ArduinoGraphics` is installed and included before `Arduino_LED_Matrix`.

## References

- Arduino UNO R4 WiFi LED matrix tutorial: [https://docs.arduino.cc/tutorials/uno-r4-wifi/led-matrix/](https://docs.arduino.cc/tutorials/uno-r4-wifi/led-matrix/)
- Repo target: [https://github.com/Lithiumwow/Arduino-LEDMatrix-SpotifyIntegration](https://github.com/Lithiumwow/Arduino-LEDMatrix-SpotifyIntegration)
