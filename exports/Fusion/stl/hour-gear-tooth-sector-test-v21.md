# Hour gear tooth-sector test print

- Source: Fusion `Clockwork` v21, `Hour gear - printed tooth sectors`,
  `Body1`. This is a plain sector, not the sector with the hour-hand slot.
- This older export predates the alignment lips, the 60-degree sectors and
  the 0.1 mm pinion backlash relief. It cannot be used
  to test their fit to the plywood track.
- File: [hour-gear-tooth-sector-test-v21.stl](hour-gear-tooth-sector-test-v21.stl).
- Binary STL, millimeter coordinates; import at 100% scale. STL itself does
  not encode units. Fusion mesh surface deviation was set to 0.002 mm.
- Intended material: PLA for an initial fit test; repeat in the intended
  final material and printer settings. Print flat, with either broad face on
  the bed; drop the model to the bed in the slicer.
- Nominal bounding size in its exported orientation: 43.66 x 113.22 x
  2.80 mm. This 30-degree sector has 35 module-1 internal teeth. Its smooth
  outer edge is at radius 226 mm; it is not the 500 mm OD plywood bearing
  track.
- Test with [the matching pinion](motor-pinion-module-1-test-v21.stl). Their
  teeth have the same nominal bottom and top elevations when both parts sit
  flat. To establish the 200 mm center distance, locate the clock center
  226 mm from the sector's outer circular edge, then locate the pinion shaft
  200 mm from that center, along a radius through the teeth. Equivalently,
  the pinion shaft is 26 mm inward from the sector's outer edge along that
  radius. Use a template or fixture to maintain the geometry while testing.
- Turn the gears by hand and check binding and backlash across several teeth.
  One loose sector cannot establish full-ring runout or seam alignment; print
  and align another sector if testing a seam.

This is a test print, not validated manufacturing geometry. Print accuracy,
mesh clearance, alignment, and actual operating loads remain unverified.
