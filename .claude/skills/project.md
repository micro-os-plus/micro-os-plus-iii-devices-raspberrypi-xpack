# Project Facts for the Skills — µOS++ IIIe Raspberry Pi Devices

This file is owned by the project; it was created once from the
template `npm-packages-helper/templates/first-time/.claude/skills/project-liquid.md`, and it is never regenerated.

The skills in `.github/skills/` read the facts of the project from
`.github/skills/project-defaults.md` (generated, with the defaults for
the organisation and the project) and from this file. Add below, under
the same heading, only what differs from the default: the text of a
heading extends the default, or overrides it where the two disagree (a
heading that says "None", or "Not applicable", removes the default). A
heading that is absent keeps the default. The headings are: Tests,
Probes, Generated Files, Files Not to Commit, Review Documents,
Breaking Changes, Documentation Updates, and Paths (see
`.github/skills/README.md`).

A skill folder may also have its own `project.md`, for the rules of that
skill only; it takes precedence over this file.

## Files Not to Review

`src/rp2040/bs2_default_padded_checksummed.S` is a third-party file of
Raspberry Pi; it is not reviewed, reformatted, or documented. Reviews
make sense for the rest of the package.

## Tests

This overrides the default.

- The package is exercised by the `raspberry-pi-pico` and
  `raspberry-pi-pico-2-arm` platforms of `rtos/tests`, on the physical
  boards, only after the user confirms that the board is connected. See
  `.claude/project.md`.
