
bool available                        # false when no costmap has arrived yet (reason[] is then empty)
bool[] ok
string[] reason                       # "" when ok, else a short problem text
float64[] leg_m                       # length of the A* leg to this waypoint (0 for the first one without use_start)
# Geometry of those A* legs, for display only (the web console draws the later legs of a route): leg k is
# leg_path_x/y[leg_path_off[k] : leg_path_off[k+1]] (leg_path_off has n+1 entries; an empty range = no leg for that waypoint).
uint32[] leg_path_off
float64[] leg_path_x
float64[] leg_path_y
