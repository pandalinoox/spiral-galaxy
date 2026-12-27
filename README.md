# Spiral Galaxy

A spiral galaxy, spinning in the terminal.

![Spiral Galaxy](/assets/spiral.gif)

## Run

Needs Linux and a truecolor terminal.

```sh
g++ -std=c++20 main.cpp -o main && taskset -c 2 ./main
```

## How it works

- Each arm is a spiral: the angle of a point changes with its distance from the centre.
- The vertical axis is halved, since terminal cells are about twice as tall as they are wide.
- Colour shows distance, fading from a warm core to blue edges, and the characters go from `.` to `*` to `#`.

Tweak `arms`, the `r / 2` winding term and the `da` step to change the look and speed.
