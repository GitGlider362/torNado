# TorNado — Playable Brief

Arizona, 1963. Alex Feedman runs a fortified two-storey meteorological station after catastrophic cyclone events make tornadoes a recurring threat.

## Core loop
1. Read analog instruments and receive radio bearings from remote observers.
2. Plot each azimuth from its known observer position on a regional paper map.
3. Estimate storm location from intersecting bearings; repeat readings to estimate movement.
4. Telegraph warnings and type a report.
5. Prepare the station, repair storm damage, manage food and sleep.
6. Earn money and research credit for equipment and structural upgrades.

## Triangulation
Map north is 0°, east 90°, south 180°, west 270°. Each report contains observer coordinates, azimuth, uncertainty and age. Two non-parallel bearings are the mathematical minimum; three or more are preferred. Nearly parallel lines are rejected. The solver is feedback/validation; the intended player mechanic is manual plotting, not a one-click answer.

## Vertical-slice acceptance checks
- [ ] Opens in Unity 6000.0.38f1.
- [ ] Editor menu creates a blockout scene.
- [ ] First-person movement, running and mouse look work.
- [ ] Non-parallel bearings yield a plausible intersection.
- [ ] Parallel bearings are rejected.
- [ ] Campaign state survives save/load.
- [ ] Windows build can be produced and smoke-tested.

## Not yet implemented
Manual map UI, telegram/radio UI, typewriter reports, physical instruments, detailed station interior, storm damage, economy/shop, survival needs, sound, campaign events and packaged build.
