# Design

## Context

See proposal.md. The post stage runs after the first-person pass cleared and rewrote depth, so world depth must be
saved earlier. Pixels the first-person pass drew have depth below 1 after that pass, which gives the first-person
mask for free.

## Goals / Non-Goals

**Goals:** gather-based DoF on the shared depth pyramid. **Non-Goals:** bokeh shapes, near-field (foreground) blur
beyond the first-person mask.

## Decisions

- **World depth from the depth pyramid** (linear view z, requested when DoF is on), which already exists for other
  effects; no separate copy.
- **Circle of confusion from linear depth, half-resolution separable gather blur, full-resolution composite** with
  the CoC as blend weight; first-person pixels (current depth < 1 after the first-person pass) get CoC 0.
- **Dialogue focus distance from the menu's target reference** (distance from camera to its head), eased over
  about half a second.

## Risks / Trade-offs

- [Haloing of sharp foreground over blurred background] -> gather weights reject samples nearer than the centre.
- [Two depth effects at different points] -> one depth pyramid, documented order.
