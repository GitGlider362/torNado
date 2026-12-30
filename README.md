# TorNado

First-person meteorological survival and station-management game set in Arizona, 1963. Play as Alex Feedman, chief meteorologist at an isolated fortified observation station.

## Engine
- Unity 6 LTS — editor `6000.0.38f1`
- C#; target: Windows PC
- Current branch: `unity/vertical-slice-foundation`

## Foundation milestone
- first-person controller;
- observer reports expressed as azimuths from known map positions;
- least-squares intersection with a residual quality check;
- campaign state, day progression and JSON save/load;
- Editor menu command that creates a blockout scene.

## Open
Clone the repository, switch to `unity/vertical-slice-foundation`, add the folder in Unity Hub and open with Unity `6000.0.38f1`. In Unity choose **TorNado → Create Arizona Prototype Scene**, then press Play.

Controls: WASD move, mouse look, Shift run, Escape release cursor, click to recapture.

The controller currently uses legacy Input Manager axes. Set **Active Input Handling** to **Both** or **Input Manager (Old)** if the project is configured for the new Input System only.

## Verification
Source is authored but has not yet been compiled or run in the Unity Editor in this environment. The Editor scene-generation command is the first local smoke test. This is a foundation, not a complete game build.
