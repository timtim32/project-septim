# Spec Delta

## MODIFIED Requirements

### Requirement: Statistics over a region
`vibctl region NAME|X0 Y0 X1 Y1 BUFFER [--where BUF<V|BUF>V]` SHALL return for the region the pixel count, mean, min,
max, p5, p50, p95 and a histogram, and for colour buffers the percentage of pixels whose luminance is clipped, the mean
colour and its blue-to-red ratio. With `--where` it SHALL count only the pixels whose value in the named buffer passes
the test, and report how many it left out. The names `full`, `center` (the middle 10% of each side) and `crosshair`
(9x9 around the centre) SHALL be accepted.

#### Scenario: Shadowed ground
- **WHEN** at City Isle at 13:00 `region` with `sunVis` is run over a patch of ground in a building's shadow and over
  one in full sun
- **THEN** the first mean is near 0 and the second near 1

#### Scenario: Bad region
- **WHEN** a region lies partly outside the screen or has X0 >= X1
- **THEN** the command fails with a reason and changes nothing

#### Scenario: Colour of the shaded pixels
- **WHEN** at City Isle at noon `region full world --where sunVis<0.3` is run with sky ambient at 0 and at 50
- **THEN** both replies give the mean colour of the shaded pixels only, and the blue-to-red ratio is higher at 50
