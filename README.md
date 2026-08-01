# Procedural RGB Gradient Generator

> This project was created as a way to learn procedural generation techniques used in video games and to better understand how bilinear interpolation can be used to generate smooth color gradients.

---

## Preview

<p align="center">
<img width="500" height="500" alt="C Gradient Generator 2026-08-01 14-07-29" src="https://github.com/user-attachments/assets/79d89827-28a0-41fe-99b0-939a77271759" />
<img width="500" height="500" alt="C Gradient Generator 2026-08-01 14-05-31" src="https://github.com/user-attachments/assets/2ca804fe-e144-4d5f-9816-184c6603dd3c" />
</p>
<p align="center"><em>Example gradients generated with C Gradient Generator</em></p>

---

## Features

- Procedurally generates smooth RGB gradients.
- Uses bilinear interpolation for smooth color transitions.
- Generates a new random gradient with a single key press.
- Independent interpolation for the red, green, and blue channels.
- Configurable map size.
- Optional color-to-black gradient mode.

---

## How It Works

### How are the random colors generated?

First, the program generates random control colors at the corners of the grid. These colors are then used as input for bilinear interpolation, which computes the color of every remaining pixel.

### How does bilinear interpolation (LERP) work?

For every pixel except the four corners, the program first finds the surrounding corner values. It performs two linear interpolations (LERP) along the X axis to obtain two intermediate colors. Finally, it performs another LERP between those two results along the Y axis, producing the final color of the pixel.

### Why did I choose this approach?

I originally started this project to learn about procedural generation for video game maps. While experimenting, I discovered that placing the randomly generated control points at the corners produced smooth gradients, so I decided to turn the idea into this project.

---

## Controls

| Key | Action |
|------|--------|
| Enter (hold) | Generate a new random gradient |

> Tip: holding Enter makes it easier to catch the right moment, since the gradient regenerates the instant the key is pressed.

---

## Configuration

### `MAP_SIZE`
Changing `MAP_SIZE` changes the resolution of the gradient. Higher values produce smoother gradients, while lower values make each cell larger and the gradient less smooth.

### `COLOR_TO_BLACK_GR`
Toggles between a four-corner random gradient and a gradient that fades from a random color to black.

### `CELL_SIZE`
Automatically calculated based on `MAP_SIZE` and `COLOR_TO_BLACK_GR`. It determines the size of each rendered cell in pixels.

### `RANDOM_DISTANCE`
Automatically calculated based on `MAP_SIZE` and `COLOR_TO_BLACK_GR`. It defines the distance between the control points used for interpolation.

## Technologies Used

- C
- Raylib
- Visual Studio 2022
- Bilinear Interpolation (LERP)

---

## Building

- Download or clone the repository.
- Run the build script for your IDE (e.g. `build-VisualStudio2022.bat`).
- Open `C-Gradient-Generator.sln`.
- (Optional) Adjust the configuration values in `src/main.c`.
- Build and run the project.

---

## Future Improvements

- Export gradients as images.
- Add real-time parameter editing.

---

## License

This project is licensed under the MIT License.
