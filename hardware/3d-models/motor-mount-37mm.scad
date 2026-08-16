// Motor mount for a 37 mm 555-class gearmotor on 3 mm aluminum rail.
// OpenSCAD → STL → M3 hardware. v1.0.0 Arduino Kinetic Truck.

motor_d = 37.2;
flange_t = 6;
base_t = 5;
w = 48;
d = 42;
hole_span = 31; // typical 37 mm face holes; measure YOUR motor
m3 = 3.3;

difference() {
  union() {
    cube([w, d, base_t], center = false);
    translate([(w - 44) / 2, 8, base_t])
      cube([44, 10, flange_t]);
  }
  translate([w / 2, d / 2 + 4, -1])
    cylinder(h = 20, d = motor_d, $fn = 64);
  for (x = [-hole_span / 2, hole_span / 2]) {
    translate([w / 2 + x, d / 2 + 4, -1])
      cylinder(h = 20, d = m3, $fn = 24);
  }
  translate([6, 6, -1]) cylinder(h = 20, d = m3, $fn = 24);
  translate([w - 6, 6, -1]) cylinder(h = 20, d = m3, $fn = 24);
}
