# /// script
# requires-python = ">=3.11"
# dependencies = [
#     "bomb3d>=0.1",
#     "build123d>=0.11",
#     "ocp-vscode",
# ]
# ///
from pathlib import Path

from bomb3d import ModuleType, module_bottom, module_top
from build123d import *
from ocp_vscode import show

OUT_DIR = Path(__file__).parent

center = -11 / 2 * MM
distance_x = 2.54 * 5 * MM
distance_y = 20 * MM
led_radius = 2.5 * MM
switch_hole_radius = 3.3 * MM
tolerance = 0.2 * MM

top_leds = [
    ((center + distance_x * i, center + distance_y), Circle(led_radius + tolerance / 2))
    for i in range(-2, 3)
]
bottom_leds = [
    ((center + distance_x * i, center - distance_y), Circle(led_radius + tolerance / 2))
    for i in range(-2, 3)
]
switches = [
    ((center + distance_x * i, center), Circle(switch_hole_radius + tolerance / 2))
    for i in range(-2, 3)
]

top = module_top(
    10,
    ModuleType.Puzzle,
    [
        *top_leds,
        *bottom_leds,
        *switches,
    ],
)
bottom = module_bottom(10)
export_stl(top, Path(OUT_DIR, "top.stl"))
export_stl(bottom, Path(OUT_DIR, "bottom.stl"))

show(
    *pack(
        [top, bottom],
        padding=10,
    ),
    names=["top", "bottom"],
)
