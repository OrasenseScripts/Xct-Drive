# XCT DRIVE

An Unreal Engine 5.8 C++ open-world driving simulator project.

## Current implementation

The repository now includes:
- Unreal project descriptor, game/editor targets and C++ module.
- A first physics-driven car pawn with chase camera and placeholder chassis/wheels.
- Keyboard controls: W throttle, S brake, A/D steering, Space handbrake, R reset.
- A temporary runtime greybox test area with a flat ground plane, crossing roads and simple blockout buildings.

The current car is an early force-based prototype. It is **not** a calibrated simulator vehicle: suspension, tyre forces, differential, gearbox, proper wheel contact and realistic drift behaviour still need development. The temporary world is a greybox, not the finished city/countryside/mountain map.

## Open the project

Requires Unreal Engine 5.8 and Visual Studio 2022 with the C++ game development workload.

1. Clone or download this repository.
2. Open `XCTDrive.uproject` in Unreal Engine 5.8.
3. Allow Unreal to generate project files and compile the C++ module.
4. Create/open a test level with a Player Start if the selected startup level does not already have one.
5. Press Play and use the controls above.

No Windows executable has been built or tested from this environment. I cannot claim the project compiles until it has been built in Unreal Engine.

## Vision

The target game is a large connected fictional region with a detailed city, countryside roads, mountain passes, street-racing routes, car meets, dealerships, owned-car garages and vehicle customisation. It should prioritise believable handling and photorealistic presentation while providing scalable graphics settings.

## Driving foundation research

[OSDS](https://github.com/simcruisegame/osds) is being evaluated as a possible advanced physics/world foundation. It is a separate project and has not been imported into this repository. See [docs/FOUNDATION_RESEARCH.md](docs/FOUNDATION_RESEARCH.md).

## Development tracking

See [docs/ROADMAP.md](docs/ROADMAP.md) and [docs/TECHNICAL_PLAN.md](docs/TECHNICAL_PLAN.md). Features are only marked complete after implementation and testing.
