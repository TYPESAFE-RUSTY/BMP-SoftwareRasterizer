# 💻 Software Rasterizer

A **Software Rasterizer** that performs **perspective projection** on meshes and renders the final scene to a **BMP file**.

---

## 🛠️ Easy Build

If **ninja**, **clang**, **make**, and **cmake** are installed on your system, you can build the project by simply running:

```sh
> make
```

Otherwise, please use Visual Studio or a standard make process to build and run the project.

## Renders

![Terrain](./renders/high_res/terrain.bmp)
![suzanne](./renders/high_res/monkey.bmp)
![rx7](./renders/high_res/rx7.bmp)

## Todo

- [x] vec3 class
- [x] save to bmp file format
- [x] shift of origin
- [x] vertex buffers
- [x] vertes shader (perspective projection)
- [x] draw lines
- [x] filling triangles
- [x] fragment shaders
- [x] read obj files
- [x] convert obj files to mesh class
- [x] implement depth buffer
- [x] final display scene!!!
