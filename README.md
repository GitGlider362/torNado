# Stormwatch: Arizona 1963

A dependency-free first-person 3D browser game about Alex Feedman, a meteorologist keeping an Arizona relay station alive through a season of dangerous storms.

The browser edition runs from `index.html` and `scene3d.js`; its low-poly desert map and station are generated in WebGL without external assets. The Unreal C++ prototype remains in `Source/` and is not needed to play the website version.

## Play locally

Open `index.html` in a modern desktop browser. No build step or package install is required. For reliable mouse capture, serve the folder locally (for example, `python -m http.server 8000`) and visit `http://localhost:8000`.

Click **Begin your first shift**, then click the 3D view to capture the mouse. Press **Esc** to release the cursor for the operations panel.

## Publish as a website

This is a static site: `index.html` contains the game, styles, and JavaScript.

To publish it with GitHub Pages:

1. Push or merge the branch to the repository's `main` branch.
2. In GitHub, open **Settings → Pages**.
3. Under **Build and deployment**, choose **Deploy from a branch**.
4. Select `main` and the `/(root)` folder, then press **Save**.
5. Wait for the Pages deployment to finish. GitHub will show the site's URL in the Pages settings.

You can also upload `index.html` to any static web host. The game does not require a backend or external assets.

## Controls

| Key | Action |
| --- | --- |
| `1` / `2` / `3` | Select a relay mast |
| `[` / `]` | Adjust the selected mast bearing |
| `M` | Read the anemometer |
| `T` | Triangulate and plot the storm |
| `G` | Telegraph a warning |
| `R` | File the typed report |
| `F` | End the shift and sleep |
| `W` / `A` / `S` / `D` | Walk around the station |
| Mouse | Look around in first person |
| `Shift` | Run |

Use the buttons in the field-operations panel to read instruments, warn the other stations, buy wall reinforcement, calibrate equipment, patch damage, eat, and sleep. The final cyclone arrives on day 74.
