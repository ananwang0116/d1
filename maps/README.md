# maps/

One folder per map: `maps/<name>/map.yaml` + `map.pgm` (2D), optional `*.pcd` (3D), and
`source.md` (which runs / tool / parameters made it). Select with `map:=<name>`.

| Map | Source |
|---|---|
| `my_map_merged` | `~/go2_kilo/src/go2_navigation/maps/my_map_merged.{pgm,yaml}` (old default navigation map, merged from several Leg-KILO runs with the old `merge_runs_to_2d_map.py`), copied 2026-10-25, `image:` renamed to `map.pgm` |
| `a_20261104` | Made on the BOARD on 2026-11-04 from run `20261104_101003_map` (`tools/run_to_2d_map.py`, 10 submaps, 660 x 555 cells at 0.05 m), first full mapping run after lowstate was moved into its own process; it is called `a` on the board (`/home/cat/ros2_ws/go2_v3/maps/a`). Copied here on 2026-11-09 under a different name because the older `a` here (2026-10-26) is another map. |

Optional `cloud.pcd` = the 3D map of the run (the web console shows it); `hard.pgm` = walls drawn by hand in the web map editor
(0 = hard wall: navigation never crosses them, the laser cannot erase them; scanned walls in `map.pgm` are only "maybe there");
`backup/` = copies made by the web console's map editor before each save (`<time>.pgm` + `<time>.hard`).
`map.yaml` must say `free_thresh: 0.196` so that unknown pixels (205) are read as unknown; `my_map_merged` had 0.25 (205 = free,
76 % of the map) until 2026-10-26, changed then (pixels untouched).
Make a new map from a mapping run (or press "结束并保存" in the web console, which calls this): `/usr/bin/python3 tools/run_to_2d_map.py runs/<run> <name>` (never overwrites; writes `source.md`).
