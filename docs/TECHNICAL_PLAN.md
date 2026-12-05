# XCT DRIVE technical plan

## Runtime architecture

- Unreal Engine 5.8 C++ game module.
- Vehicle simulation isolated behind a vehicle-control interface so the physics implementation can be tested independently from UI and progression.
- Data-driven vehicle definitions for mass, dimensions, drivetrain, suspension, tyre properties, transmission and tuning limits.
- World divided into streamed districts connected by a continuous road network.
- Save data stores player settings, owned vehicles, upgrades and event progress.
- UI reads game state and vehicle telemetry; it does not directly apply physics forces.

## Core gameplay loop

1. Choose a spawn location or continue from the saved location.
2. Drive freely, explore routes and discover events.
3. Enter street races or drift events.
4. Earn in-game rewards and unlock vehicle choices/upgrades.
5. Buy, store, customise and select owned vehicles.

## World art direction

Aim for grounded photorealism: believable road widths and markings, varied building silhouettes, natural terrain transitions, dense but performance-aware vegetation, physically plausible lighting and weather. The city, rural areas and mountain roads should feel like one connected region rather than separate test maps.

## Performance approach

- Build Low/Medium/High/Ultra scalability from the beginning.
- Use level-of-detail, hierarchical instancing, streaming and occlusion.
- Profile CPU, GPU and memory on representative hardware.
- Keep high-end lighting optional; never assume path tracing or maximum Lumen settings are viable on every PC.

## Current implementation boundary

The repository currently has the Unreal project descriptor, C++ module and build targets. Gameplay classes, maps, assets, vehicle setup, UI, save systems and packaging configuration remain to be implemented and tested.