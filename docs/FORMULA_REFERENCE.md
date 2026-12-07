# Complete Parallax Formula Reference

This document defines the mathematical contract used by ParallaxForge. Symbols:
`d` = camera-space depth (positive distance), `d_ref` = reference plane depth,
`p` = normalized parallax factor, `c` = camera translation in pixels,
`v` = layer drift in pixels/second, `t` = elapsed seconds.

## 1. Perspective projection
For a pinhole camera looking along negative camera-space Z:
\[
d=-Z>0,\qquad x_{px}=c_x+f_{px}\frac{X}{d},\quad
y_{px}=c_y-f_{px}\frac{Y}{d}
\]
\[
f_{px}=\frac{H/2}{\tan(\theta_v/2)}
\]
where `H` is viewport height and `θ_v` is vertical field of view in radians.
The library projection primitive returns camera-centred coordinates
`(f_px X/d, f_px Y/d)`; viewport origin and screen-Y inversion belong to the
presentation layer.

## 2. Translation parallax
For a camera translation `ΔC=(ΔX,ΔY)` with fixed world point:
\[
\Delta x=-f_{px}\frac{\Delta X}{d},\qquad
\Delta y=-f_{px}\frac{\Delta Y}{d}
\]
Relative to a reference depth:
\[
p=\frac{d_{ref}}{d},\quad
\Delta x=-p\Delta c_x,\quad \Delta y=-p\Delta c_y
\]
Thus `p=0` is infinitely distant, `p=1` is the reference plane, and `p>1`
is nearer than the reference plane.

## 3. Layer drift and offsets
\[
o(t)=-p\,c(t)+v\,t+o_0
\]
For a camera velocity `u`, `c(t)=c_0+ut`, so:
\[
o(t)=o_0-pc_0+(v-pu)t
\]
This constant-velocity form is useful for deterministic animation and avoids
integrating per-frame velocity into an ever-growing offset.

## 4. Periodic texture wrapping
For tile period `T>0`:
\[
W(o,T)=o-T\left\lfloor\frac{o}{T}\right\rfloor,\quad W\in[0,T)
\]
Apply independently to X and Y. This definition handles negative offsets,
unlike truncation-based remainder. Keep camera coordinates in double precision.

## 5. Atmospheric perspective
Beer–Lambert transmittance is:
\[
T(d)=e^{-\sigma d},\qquad k(d)=1-T(d)=1-e^{-\sigma d}
\]
With `d=d_ref/p`, and density parameter `ρ=σd_ref`, haze relative to
the reference plane is authored as:
\[
k(p)=\operatorname{clamp}\left(1-e^{-\rho(1/p-1)},0,1\right)
\]
The implementation returns zero for `p≥1` (foreground/reference plane) and
one as `p→0` (very distant layers). Blend source colour `C` toward haze
colour `C_h` in linear light:
\[
C_{out}=(1-k)C+kC_h
\]

## 6. Horizon envelope
For normalized vertical coordinate `v_y`, horizon `h`, and falloff `s>0`:
\[
g(v_y)=\exp\left[-\left(\frac{v_y-h}{s}\right)^2\right]
\]
Use `k_eff = k · g(v_y) · strength` and clamp to `[0,1]`.

## 7. sRGB transfer
For normalized sRGB component `c`:
\[
c_{lin}=\begin{cases}c/12.92&c\le0.04045\\
((c+0.055)/1.055)^{2.4}&c>0.04045\end{cases}
\]
\[
c_{sRGB}=\begin{cases}12.92c_{lin}&c_{lin}\le0.0031308\\
1.055c_{lin}^{1/2.4}-0.055&c_{lin}>0.0031308\end{cases}
\]
Do all compositing and haze blending in linear RGB; encode to sRGB once.

## 8. Pixel snapping
For pixel-art output:
\[
o_{snap}=\frac{\operatorname{round}(o\cdot q)}{q}
\]
where `q` is the render scale in physical pixels per logical pixel. Use only
for layers explicitly marked pixel-snapped; do not snap the camera or
perspective calculations globally.

## 9. 2D/2.5D/3D scope
2D parallax is the depth-scaled translation model above. A 2.5D scene assigns
depth to 2D planes and applies perspective-correct offsets. A true 3D renderer
must project world-space vertices, clip primitives against the near plane,
rasterize triangles, interpolate depth, and perform depth testing. This
release includes tested pinhole projection math, but its scene artwork renderer
is a CPU procedural 2D compositor, not a complete mesh rasterizer.
