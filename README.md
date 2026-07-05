# Click Between Prisms

Frame-independent input timing for PrismLoader, so a click that happens
between two rendered frames doesn't get rounded to the wrong physics step.

## Credit / prior art

This is an **independent implementation**, not a copy or fork:

- The technique was popularized by [theyareonit's Click-Between-Frames](https://github.com/theyareonit/Click-Between-Frames)
  for Geode.
- RobTop later shipped an official version, **Click Between Steps**, as a
  native GD setting in update 2.208 (Jan 2026) -- no mod required, and
  accepted on leaderboards.

No source from either was used here. If your PrismLoader target is GD
2.208+, use the official in-game setting instead -- there's no reason to
run a third-party version of a feature the game now has natively. This mod
exists for older GD versions or private servers that haven't picked up
2.208 yet.

## What actually works right now

`InputTimer` runs a dedicated ~5kHz polling thread and timestamps every
watched-key transition using `QueryPerformanceCounter`, independent of the
game's render loop. This part is fully functional standalone -- you can
load the mod today and it'll collect precisely-timestamped input events.

## What's still a TODO

Consuming those timestamped events and applying them at the correct
physics step requires hooking `PlayLayer`'s physics-step function, which
needs an address resolved for your specific GD build (see
`docs/architecture.md` in the main PrismLoader repo for how the pattern
scanner does this). That part is deliberately left as a stub in
`main.cpp` with a full explanation of what needs to happen there --
wiring a made-up address in blind wouldn't work and could corrupt game
state, so it's parameterized for you to fill in once resolved.

## Building

```sh
cmake -B build -G "MinGW Makefiles"
cmake --build build
```

Drop `click_between_prisms.dll` + `mod.json` into your PrismLoader mods
folder as usual.
