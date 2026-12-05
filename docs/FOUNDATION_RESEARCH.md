# Driving foundation research

Candidate: [OSDS](https://github.com/simcruisegame/osds).

The upstream project describes an Unreal Engine 5.8 simulator with a custom C++ vehicle model, streamed real-world roads/terrain and GPS. Its architecture documentation describes physics coupled to Unreal Chaos at a 360 Hz fixed step.

OSDS is a separate project, not the XCT DRIVE game. Its real-world US map approach does not by itself provide XCT DRIVE's fictional city/countryside/mountain region, street-racing progression, dealership, owned-car garage or customisation.

Before integration:
1. Obtain and pin the complete upstream source revision.
2. Preserve the MIT licence and copyright notices.
3. Audit third-party assets, data, models and fonts independently.
4. Review plugins, build targets and dependencies.
5. Compile and run upstream tests before adapting it.
6. Track upstream files and local changes clearly.

Status: documentation, project descriptor, architecture overview, licence and roadmap have been inspected through the GitHub connection. The complete upstream source has not been imported; direct cloning failed in the current execution environment. No OSDS integration is claimed.