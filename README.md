# Stormwatch: Arizona 1963

A dependency-free browser game about Alex Feedman, a meteorologist keeping an Arizona relay station alive through a season of dangerous storms.

The browser edition runs from `index.html`; the Unreal C++ prototype remains in `Source/` and is not needed to play the website version.

## Play locally

Open `index.html` in a modern desktop or mobile browser. No build step, package install, or web server is required.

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

The buttons in the field-operations panel perform the same actions and also work on touchscreens. Use the remaining buttons to buy wall reinforcement, calibrate instruments, patch damage, and eat. The final cyclone arrives on day 74.
