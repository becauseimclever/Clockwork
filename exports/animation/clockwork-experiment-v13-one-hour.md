# One-hour clock motion preview

- Source: Fusion `Clockwork - experiment v13`, saved model.
- File: [clockwork-experiment-v13-one-hour.gif](clockwork-experiment-v13-one-hour.gif).
- Animated GIF, 900 x 970 pixels, 841 frames. The first 840 frames are
  displayed at 20 frames per second, followed by a two-second final hold.
  Total playback time is approximately 44 seconds.
- The displayed elapsed time runs from 00:00.00 through 60:00.00. It is
  elapsed time from the model's starting pose, not a calibrated clock reading.
  Motion is accelerated approximately 85.7 times during the 42-second
  moving portion.
- Frames sample the ideal gear positions every 30/7 simulated seconds
  (approximately 4.286 seconds). This interval avoids the earlier 6.25-second
  sampling that made several central gears appear stationary.
  The hour, minute, seconds and experimental millisecond rings, their
  indicators, motor pinion, both sets of gear trains and the driven idlers
  use the modeled tooth-count ratios. Stationary parts and simplified bearing
  references do not rotate.
- At this sampling rate, fast gears and the millisecond ring skip many
  revolutions between frames. They can appear to spin at a different speed,
  backwards, or stand still; the preview cannot show every rotation. Playback
  does not loop because the hour hand has not returned to its starting pose.
- This is a geometric visualization, not a physical simulation. It assumes
  continuous ideal motion and does not establish motor capability, gear mesh,
  clearance, load sharing, or millisecond accuracy. The four indicators start
  in the saved model's pose and have not been synchronized to a real time.
  Temporary capture poses were restored and were not saved to Fusion.
