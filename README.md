# Graphics Development Assignment – OpenGL

<p align="center">
  <a href="https://github.com/SPARK45118/Graphics-Dev-Assignment">
    <strong>VIEW GITHUB REPOSITORY</strong>
  </a>
</p>

<p align="center">
  <strong>VizExperts – Graphics Development Internship Assignment</strong>
</p>

<p align="center">
  C++ | OpenGL | FreeGLUT | STB Image
</p>

---

## 1. Project Overview

This project is developed as part of the **VizExperts Graphics Development Internship Assignment**.

The application demonstrates spline-based curve generation, ribbon geometry construction, image texture loading, and real-time graphics visualization using C++ and OpenGL.

It reads 2D control points from an external text file, generates a smooth Catmull-Rom spline, constructs ribbon geometry along the curve, applies an image texture, and renders the final output using OpenGL.

## 2. Project Screenshots

### Application Output – Screenshot 1

![OpenGL Project Screenshot 1](./Assignment%20Screenshot/Screenshot%202026-12-09%20022705.png)

### Application Output – Screenshot 2

![OpenGL Project Screenshot 2](./Assignment%20Screenshot/Screenshot%202026-12-09%20022722.png)

### Application Output – Screenshot 3

![OpenGL Project Screenshot 3](./Assignment%20Screenshot/Screenshot%202026-12-09%20022729.png)

## 3. Features

- **Control Point Input:** Reads 2D control points from an external text file.
- **Catmull-Rom Spline:** Generates a smooth interpolated curve using control points.
- **Spline Sampling:** Generates intermediate points along the curve.
- **Ribbon Geometry Generation:** Constructs ribbon geometry along the generated spline.
- **Tangent and Normal Calculation:** Calculates tangent and perpendicular normal vectors.
- **Adjustable Ribbon Width:** Allows the user to specify ribbon width at runtime.
- **Texture Loading:** Loads PNG/JPEG images using the STB Image library.
- **Texture Mapping:** Applies image textures to the generated ribbon geometry.
- **OpenGL Visualization:** Displays the textured geometry in an OpenGL window.
- **Geometry Export:** Saves generated ribbon coordinates to an external text file.

## 4. Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| OpenGL | Graphics rendering |
| FreeGLUT | Window creation and management |
| STB Image | Image and texture loading |
| GCC / G++ | C++ compilation |
| MSYS2 UCRT64 | Development environment |
| Visual Studio Code | Code editor |

## 5. Project Structure

```text
Graphics Dev Assignment/
│
├── main.cpp
├── CMakeLists.txt
├── README.md
│
├── data/
│   └── points.txt
│
├── external/
│   └── stb_image.h
│
├── textures/
│   └── texture.png
│
├── Assignment Screenshot/
│   ├── Screenshot 2026-12-09 022705.png
│   ├── Screenshot 2026-12-09 022722.png
│   └── Screenshot 2026-12-09 022729.png
│
├── ribbon_geometry.txt
└── spline_points.txt
```

## 6. Input Format

The application reads control points from:

`data/points.txt`

Example input:

```text
0,0
1,1
2,3
5,1
7,8
```

Each line represents one 2D control point in the format:

`x,y`

## 7. Implementation Workflow

The application follows these steps:

1. Read control points from the input file.
2. Generate a smooth Catmull-Rom spline.
3. Sample the spline to obtain intermediate curve points.
4. Calculate tangent vectors at each sampled point.
5. Calculate perpendicular normal vectors.
6. Generate left and right ribbon vertices using the specified width.
7. Export the generated ribbon geometry.
8. Load the texture image using STB Image.
9. Apply texture coordinates to the generated geometry.
10. Render the textured ribbon using OpenGL.

## 8. Prerequisites

Before running the project, install:

- GCC / G++
- MSYS2 UCRT64
- FreeGLUT
- OpenGL
- GLU
- Visual Studio Code (optional)

## 9. How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/SPARK45118/Graphics-Dev-Assignment.git
```

### Step 2: Navigate to the Project Directory

```bash
cd Graphics-Dev-Assignment
```

### Step 3: Compile the Application

Open the MSYS2 UCRT64 terminal and execute:

```bash
g++ main.cpp -o spline.exe -lfreeglut -lopengl32 -lglu32
```

### Step 4: Run the Application

```bash
./spline.exe
```

### Step 5: Enter Ribbon Width

Enter the desired ribbon width when prompted by the application.

The program processes the control points, generates spline and ribbon geometry, loads the texture, and opens an OpenGL window for visualization.

## 10. Generated Output Files

| File | Description |
|---|---|
| `spline_points.txt` | Contains generated spline sample points |
| `ribbon_geometry.txt` | Contains generated ribbon vertex coordinates |
| `Assignment Screenshot/` | Contains screenshots of the application output |

## 11. Conclusion

This project demonstrates the practical implementation of spline interpolation, geometry generation, texture mapping, and real-time graphics rendering using C++ and OpenGL.

It combines mathematical concepts with computer graphics programming to generate and visualize textured ribbon geometry along a smooth Catmull-Rom spline.

---

## Author & Submission

**Assignment:** Graphics Development Internship Assignment

**Organization:** VizExperts

**GitHub Repository:** [https://github.com/SPARK45118/Graphics-Dev-Assignment](https://github.com/SPARK45118/Graphics-Dev-Assignment)

**Technologies:** C++ | OpenGL | FreeGLUT | STB Image

**Status:** Submitted Project