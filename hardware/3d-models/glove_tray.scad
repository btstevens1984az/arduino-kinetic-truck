// Arduino Kinetic Truck — glove electronics tray (v1)
// OpenSCAD. Print TPU or PETG. Strap through the slots onto a mechanic glove.

$fn = 36;
w = 72;
d = 48;
h = 3;

difference() {
  union() {
    cube([w, d, h]);
    translate([4, 4, h]) cube([18, 40, 4]); // Nano rail
  }
  for (x = [8, w - 8])
    translate([x, d / 2, 0]) cube([10, 16, 20], center = true);
  translate([40, 10, 0]) cube([22, 16, 10]); // IMU window
}
