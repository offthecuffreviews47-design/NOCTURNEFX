# User NAM Captures and Cabinet IR Support

## Scope

Add a user-selectable amp/cabinet asset system to NOCTURNEFX without changing the existing effect chain or the Heavy section's default-off state.

## Asset separation and licensing

- The existing `Assets/HT100 - OD1 - GAIN 1.nam` file is an expansion-only asset. It must not be loaded automatically, shown as a factory preset, or bundled into the main installer.
- Do not redistribute third-party NAM captures without explicit permission from their authors.
- Factory cabinet responses must be original designed DSP assets, clearly labelled as designed profiles rather than measured physical cabinets.
- User imports are stored in the user's application-support directory, separate from factory resources. Importing must never overwrite factory assets.

## Runtime architecture

### NAM amp captures

- Integrate a pinned, reviewed version of the official NeuralAmpModelerCore library, including its required dependencies and supported model architectures.
- Load and validate `.nam` files on a worker/message thread, never in `processBlock`.
- Prepare the DSP instance for the current sample rate and maximum block size before making it available to audio processing.
- Swap prepared instances using an audio-thread-safe ownership handoff; do not allocate, destroy, parse JSON, or perform file I/O in the audio callback.
- Keep the current built-in amp voicings available. A selected user capture replaces the amp stage only when the user explicitly selects and enables it.

### Cabinet IRs

- Use JUCE convolution for cabinet responses, with factory-designed mono/stereo WAV responses and imported user WAV files.
- Validate WAV format, channel count, sample rate, duration, and file size before accepting an import.
- Prepare convolution engines away from the audio thread and switch prepared engines without blocking audio.
- Keep cabinet convolution independently bypassable and ensure the Heavy master bypass remains authoritative.
- Do not apply a cabinet IR automatically to a NAM capture that already includes a cabinet response; provide an explicit cab-on/cab-off choice when capture metadata is uncertain.

### User experience and persistence

- Add a cabinet profile selector for factory IRs and imported IRs.
- Add explicit Import NAM and Import IR actions with clear validation/error feedback.
- Copy accepted files into dedicated user folders under the platform's application-support location; retain the original filename and a stable internal identifier.
- Persist selected user asset identifiers and paths in plugin state, and handle missing files gracefully when a session is opened on another machine.
- Preserve all existing parameter IDs and preset compatibility.

## Initial factory profile design

The first original IR set should include:
- Vintage 4x12: rounded top, warm low mids.
- Modern 4x12: controlled low end, assertive upper mids.
- Doom 4x12: darker top, dense sustained chord character.
- Open Back 2x12: more open upper-mid response.
- Fuzz Wall: smoother upper harmonics for stacked fuzz.

These are original designed tonal profiles, not claims of physical cabinet measurements or official manufacturer captures.

## Implementation and verification sequence

1. Pin and integrate NeuralAmpModelerCore; verify the project still builds with the existing JUCE/C++ configuration.
2. Add user NAM import, validation, worker-thread loading, safe DSP handoff, and state persistence.
3. Add factory-designed WAV IRs and the convolution stage.
4. Add user IR import and the cabinet profile selector.
5. Refine the existing Blackstar-style built-in voicing as an original tonal interpretation; do not add or redistribute a third-party Blackstar capture.
6. Run the macOS Intel VST3 and Standalone workflow, then test fresh-instance defaults, existing presets, bypass/routing, session restore, missing-file behavior, and repeated import/reload.

## Non-regression requirements

- Heavy remains OFF on a fresh instance.
- No imported model or IR is activated merely because a file exists in the user folder.
- Existing effects, controls, preset parameter IDs, artwork, and navigation remain unchanged unless a specific UI addition is required for these features.
- Model/IR loading and engine replacement must not cause audio-thread blocking, allocation, feedback paths, or unbounded gain.
