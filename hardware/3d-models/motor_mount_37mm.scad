// Arduino Kinetic Truck — 37 mm motor mount (v1)
// OpenSCAD. Print PETG, 4 perimeters, 40 % infill. Qty 4.

$fn = 48;
plate = [48, 36, 4];
bore_d = 12.2;      // 37 mm gearbox boss
hole_r = 1.7;       // M3
hole_span = 25;     // typical 37GB hole spacing; MEASURE YOUR MOTOR

difference() {
  union() {
    cube(plate, center = true);
    translate([0, plate.y / 2, 8])
      cube([plate.x, 4, 16], center = true); // rail flange
  }
  cylinder(h = 20, d = bore_d, center = true);
  for (x = [-hole_span / 2, hole_span / 2])
    for (y = [-hole_span / 2, hole_span / 2])
      translate([x, y, 0]) cylinder(h = 20, r = hole_r, center = true);
  translate([0, plate.y / 2, 8])
    rotate([90, 0, 0])
      for (x = [-12, 12])
        translate([x, 0, 0]) cylinder(h = 20, r = 2.2, center = true); // M4 to C-channel
}
