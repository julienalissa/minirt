_This project has been created as part of the 42 curriculum by jualissa, marhuber._

# Description

MiniRT is a simple 3D rendering engine, based on a simple ray tracing, that reads a scene from a .rt file and displays the image using MiniLibX.

## The supported objects are
- Spheres
- Planes
- Cylinders
- Camera
- Light

## Steps

The program goes through the following steps during execution:

- parsing
	- create main structure that contains or points at all the information in the input
	- use vectors to represent points in space and directions
	- use linked lists for elements that can be declared more than once (e.g. `sp`, `pl` and `cy`)

- compute the orientation of each ray associated with a pixel on the result image
	- each ray is determined only by an orientation, as the starting poing of the ray is the point where the camera sits at.

- compute the rays' path and resulting color for the corressponding pixel (the ray tracing proper)
	- find all points of intersection between the ray and any object
	- find the first point of intersection
	- identify the lightning in that point
		- find the ray from the light to that point
		- proof whether this ray meets other objects before
	- compute the resulting color at that point
		- apply diffuse light
			- compute the normal vector of the surface
			- multiply with light direction
		- apply ambient light

- display the image
	- set up a MiniLibX image
	- fill the image with information from ray tracing
- exit
	- set up MiniLibX hooks to quit the program
	- free the structures created during parsing and to display the image

## Scene format

A scene file can contain the following elements:

- `A`: ambient lighting
- `C`: camera
- `L`: point light
- `sp`: sphere
- `pl`: plane
- `cy`: cylinder

# Instructions

## Requirements

- `cc`
- `make`
- Linux
- X11
- MiniLibX
- `libft`
- The libraries declared in the `Makefile`

## Execution

Compile the project:

```bash
make
```

Run MiniRT with a scene file:

```bash
./miniRT scenes/simple.rt
```

## Controls

- `ESC`: close the window and exit the program
- Clicking the window close button: close the window and exit the program


# Resources

## Overview of ray tracing

https://www.tutorialspoint.com/computer_graphics/computer_graphics_ray_tracing_algorithm.htm


## On diffuse & ambient light

https://cglearn.eu/pub/computer-graphics/shading-and-lighting

https://www.youtube.com/watch?v=xoLpDLeiAlU
