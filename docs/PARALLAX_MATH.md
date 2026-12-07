# Parallax math and implementation notes

## Camera model

For a pinhole camera looking along negative camera-space Z, let `d = -Z > 0`.
Projection is `x = f X/d`, `y = f Y/d`. Translating the camera by `ΔX`
while holding the point fixed yields `Δx = -f ΔX/d`.

Choose reference depth `d_ref`. The normalized factor is `p=d_ref/d`.
`p=1` is the reference plane, `p=0.5` moves at half speed, `p=2` at twice
speed, and the sky approaches zero.

## Periodic wrapping

`W(o,T)=o-T floor(o/T)` maps any finite offset to `[0,T)`. It is periodic,
idempotent, and safe for negative values. Wrap every frame; do not let large
single-precision offsets accumulate. Long-running worlds should keep a
camera tracking origin near the active region.

## Atmospheric perspective

Beer–Lambert in-scattering gives `k=1-exp(-σd)`. With `d=d_ref/p`, anchoring
zero haze at the reference plane gives `k=1-exp(-ρ(1/p-1))`, where
`ρ=σd_ref`. Clamp negative depth excess to zero. Multiply by a screen-space
Gaussian horizon envelope and blend in linear-light color.

## 3D relationship and limits

The exact translation-only relationship is `p=d_ref/d`. Focal length in
pixels is `(H/2)/tan(FOV/2)`. A camera rotation or changing FOV invalidates the
simple `-camera_xy*p` shortcut; a full renderer must reproject anchors or
render actual 3D geometry. This repository provides pinhole projection math
but does not claim full 3D scene rendering.

## Renderer

The current renderer is a dependency-free CPU raster compositor. It creates
a stylized forest-ruins scene using procedural shapes and applies a linear
light atmospheric blend. The math library exposes layer offsets and wrapping
for future texture-backed or GPU renderers.
