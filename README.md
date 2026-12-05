# XCT DRIVE

An Unreal Engine 5 open-world driving simulator project.

## Vision

XCT DRIVE is planned as a driving simulator with a large connected fictional region: a detailed city, countryside roads, mountain passes, street-racing routes, car meets, garages, dealerships, vehicle ownership and customisation. Driving feel and believable vehicle behaviour take priority over arcade handling.

## Current status

**Project setup / pre-production.** This repository currently contains the initial project plan. It is not yet a playable game and does not contain a packaged Windows executable.

## Development direction

- Unreal Engine 5 C++ project.
- A vehicle-physics foundation with measurable handling targets.
- A streamed world divided into city, rural and mountain districts.
- Data-driven cars, upgrades, ownership and garage systems.
- GPS, map and race-event systems.
- Scalable graphics settings for a range of PCs.

See [the roadmap](docs/ROADMAP.md) and [technical plan](docs/TECHNICAL_PLAN.md).

## Reference research

The open-source OSDS project demonstrates an Unreal Engine 5 driving-simulation foundation with calibrated vehicle physics and streamed real-world environments. It is a simulator rather than a complete street-racing game, so its existence does not provide XCT DRIVE's missing racing, progression or custom-world systems. Any code or assets considered for reuse must be reviewed individually for licence and compatibility before integration.

- OSDS source: https://github.com/simcruisegame/osds
- OSDS code licence: MIT (third-party assets and data have separate licences; check their notices).

## Build status

No build has been run yet. A Windows development machine with a compatible Unreal Engine installation and Visual Studio C++ toolchain is required to compile and package the game.
