# FreeCAD Change History

This log records edits made to the FreeCAD translation of the clock. Each entry
is intended to provide enough detail to apply the same edit, or a documented
summary of it, to the active Fusion project later.

## 2026-12-07

### 1. Imported the active Fusion project into FreeCAD

- **FreeCAD target:** `exports/FreeCAD/Clockwork-FreeCAD.FCStd`
- **Fusion source:** `Clockwork - experiment v6`
- **Reference STEP:** `exports/Fusion/Clockwork-experiment-v6.step`
- **Top-level structure:** `Clockwork_Assembly`
- **Imported component containers:** 131
- **Imported objects:** 2,491
- **Result:** STEP reference geometry imported successfully; no invalid shapes were
  detected.
- **Limitation:** Fusion feature history and parametric sketches are not
  represented in STEP and have not yet been reconstructed as native FreeCAD
  features.
- **Fusion follow-up:** Recreate or apply any later FreeCAD structural or
  dimensional edits in the `Clockwork - experiment v6` source, or in a current
  Fusion revision, using this log.

### 2. Separated Fusion and FreeCAD exports

- **Change:** Moved existing Fusion-derived animation, DXF, STL, test-fit,
  and STEP exports under `exports/Fusion/`.
- **FreeCAD location:** `exports/FreeCAD/`
- **FreeCAD document moved:** `exports/FreeCAD/Clockwork-FreeCAD.FCStd`
- **Internal reference updated:** `Clockwork_Assembly.ReferenceSTEP` now points
  to `exports/Fusion/Clockwork-experiment-v6.step`.
- **Reason:** Keep source-specific outputs separate and make future FreeCAD
  exports a distinct set.
- **Fusion follow-up:** No geometry change. Fusion source or script output
  paths may need to target `exports/Fusion/`.
