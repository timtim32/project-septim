# render-probes Specification

## Purpose
Makes the renderer's intermediate values readable as numbers in a running development build: per pixel, per region,
along a line and over frames, with the draw and object behind each pixel, so rendering issues can be checked with data.

## Requirements

### Requirement: Probe mode on demand
Probe mode SHALL be off at start. The first probe query or buffer view SHALL turn it on and reply once the frame it
reads was drawn with probe mode complete (bounded at 30 s), saying that it turned probe mode on. Probe mode SHALL stay
on until `vibctl probe off` or the end of the run, and the status line SHALL show it while on.

#### Scenario: First probe
- **WHEN** `vibctl probe` is run for the first time in a run
- **THEN** the reply says probe mode was turned on, gives every buffer's value at the crosshair, and the status line
  shows probe mode

#### Scenario: Turned off
- **WHEN** `vibctl probe off` is run
- **THEN** probe mode is off from the next frame and the next probe query turns it on again

### Requirement: No cost while off
With probe mode off, the frame SHALL use the same pipelines, passes and attachments as a build without probes. After
`probe off`, every pipeline variant built for probe mode SHALL be released once no frame uses it.

#### Scenario: Buckets before and after
- **WHEN** in one run the GPU buckets are read before the first probe and again after `probe off`
- **THEN** each bucket's median matches within the run's normal spread, and no probe pipelines remain

### Requirement: Probe buffers
Probes SHALL read these buffers: `world` (the world target after the ambient-occlusion, contact-shadow and fog
composites, before the first-person pass), `final` (the image before the UI), `depth` and `distance`, `ao`, `contact`,
`sunVis` and `cascade` (the pixel's own draw), `sunRecord` and `sunShare` (the last sun receiver), `sky`, `point`, `fog`,
`heightFog` and `draw`. A buffer without a value at a pixel SHALL say why.

#### Scenario: Pixel drawn by an original shader
- **WHEN** `probe` is run on a pixel drawn by a shader that does not output light terms
- **THEN** `sunVis`, `sky` and `point` are reported as absent with the reason "no term output", and the other buffers
  have values

#### Scenario: Effect off
- **WHEN** contact shadows are off and `probe` is run
- **THEN** `contact` is absent with the reason that contact shadows are off

### Requirement: Probe at a pixel
`vibctl probe [X Y]` SHALL return every buffer's value at the pixel, in back-buffer coordinates, defaulting to the
centre of the screen (the crosshair), together with the frame it was read from.

#### Scenario: Pixel in the sun
- **WHEN** at City Isle at 13:00 `probe` is run on ground in full sun
- **THEN** `sunVis` is near 1 and `depth` is the distance to that ground in world units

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

### Requirement: Values along a line
`vibctl line X0 Y0 X1 Y1 BUFFER` SHALL return the buffer's value at every pixel along the line, in order, with each
pixel's coordinates.

#### Scenario: Across a shadow edge
- **WHEN** `line` with `sunVis` crosses a shadow edge on flat ground
- **THEN** the values change from near 1 to near 0 over the edge's width

### Requirement: Temporal variance
`vibctl temporal REGION BUFFER --frames N` SHALL read the region in N consecutive drawn frames and return the
per-pixel variance's mean, p95 and max, and the share of pixels whose value changed between any two frames.

#### Scenario: Still camera
- **WHEN** `temporal` is run on a region of static ground with a still camera and no wind
- **THEN** the variance is near 0

### Requirement: Pixel inspector
`vibctl pick [X Y]` SHALL name the draw that last wrote colour at the pixel: its pass and render target, VS and PS
hashes, blend state, primitive count, its replacement row (name, family, class) or "original" with the shader's name,
its reference (form ID, base object, model path, geometry name) where it has one, and the probed light terms.

#### Scenario: Hair in shadow
- **WHEN** `pick` is run on an NPC's hair at the user's hair-in-shadow spot in the Market District
- **THEN** the reply names the hair shader, its replacement row or "original", the NPC's reference and base object,
  and its `sunVis` and `sky` or the reason they are absent

#### Scenario: Pixel without a draw
- **WHEN** `pick` is run on a pixel no world draw wrote (sky dome before the world, or outside the world viewport)
- **THEN** the reply says no draw wrote it, and the buffers are probed as usual

### Requirement: Draw table
`vibctl draws` SHALL list the draws of one frame in order with the fields `pick` gives per draw and each draw's ID.

#### Scenario: Pick and draws agree
- **WHEN** `pick` and `draws` are run on the same frame
- **THEN** the draw `pick` names appears in `draws` with the same ID and fields

### Requirement: Coverage
`vibctl coverage [REGION]` SHALL return the share of the region's pixels per replacement family and class, per
original shader, and the share no draw wrote, adding up to 100%.

#### Scenario: Market District
- **WHEN** `coverage` is run at the Market District
- **THEN** the reply lists the share of pixels drawn by original lit shaders, and the shares add up to 100%

### Requirement: Buffer view
The per-pixel probe buffers (draw, family, sunVis, sunRecord, sunShare, cascade, sky, point, ao, contact) SHALL be
shown full screen from a dropdown in the overlay's Debug tab or by `vibctl view BUFFER`, and `vibctl view off` SHALL
end it. Scalars SHALL be shown as a grey ramp, the cascade and the draw's family as fixed colours with originals in
red. The overlay SHALL also show the `pick` result for the crosshair as text.

#### Scenario: Sun visibility view
- **WHEN** `vibctl view sunVis` is run at City Isle at 13:00
- **THEN** the screen shows shadowed ground dark and sunlit ground white, and `vibctl view off` restores the image

### Requirement: Probes need a single-sample world target
When the world target is multisampled, probe queries and the buffer view SHALL fail with the reason "needs MSAA off"
and probe mode SHALL stay off.

#### Scenario: MSAA on
- **WHEN** `iMultiSample` is above 0 and `vibctl probe` is run
- **THEN** the command fails with "needs MSAA off" and the frame is unchanged
