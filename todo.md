# To do

What Turtle-OS lacks, for a session told "continue Turtle-OS". Read the [README](README.md) and the [principles](docs/architecture/principles.md) first. The lead decides each step (T00): a session proposes, builds what is picked, and lands it on `dev`.

## Before any step

- Vulpen runs from `../Vulpen-GPU` on its `dev` branch, and nothing in it changes from here (T05).
- Build the view on Vulpen's current `dev` before landing: dev's gates run on Turtle-OS' code too, as its comment rule (15 lines at most), and a comment in the code cites only Vulpen's own IDs.
- Check it headless, as Vulpen's `AGENTS.md` describes, with no display, so no window opens on the person's screen:
  - **What it draws:** Vulpen's cli hosts the view and its snapshot part saves the view's window. With `--fps 60` the frames come at the run's rate, so a picture taken a few frames after `turtle-os: slides next` shows the zoom from close up.

        view add <absolute path>/turtle-os/view.vlp
        node add cli.snapshot recipe=snapshot param=wait=1
        connect snapshot turtle-os: cli.snapshot.picture
        : param set cli.snapshot file /tmp/shot.png

  - **The keys:** only a view drawing into a window reads them, so Turtle-OS runs as the view vulpen starts with, in a window on a virtual display, on lavapipe, with Vulpen's cli hosted beside it to take `input key down right` and the like on its input:

        env -u WAYLAND_DISPLAY VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json \
          xvfb-run -a ../Vulpen-GPU/out/build/debug/vulpen turtle-os/view.vlp \
          ../Vulpen-GPU/src/runtime/recipes/vulpen/cli/view.vlp --fps 60 --log debug

## Waiting on the lead

- [ ] **`main` moves to the port.** `dev` holds Turtle-OS on Vulpen. `main` still holds the OpenGL ES version (`dc22ee7`) until the lead has run the port on their own machine and merges `dev`.
- [ ] **What comes next:** a row of the table below.

## What Turtle-OS lacks

| What | Why it is missing | What it would take |
|---|---|---|
| A topic's name over its pictures, in a language picked | each topic's `name.txt` holds its name, a line per language (`EN<tab>fox`, `NL<tab>vos`), which nothing reads yet; the OpenGL ES version never showed it either, though the `copilot/add-text-rendering-canvas` branch began to draw text | `slides` reads the `name.txt` beside the picture's `images/` folder, by a `language` param; Vulpen's font, glyphs, palette and rects parts dropped in (`recipe drop font`, and so on), as Generations draws its panel's text |
| A picture in its own shape | `screen` stretches every picture to the window, as the OpenGL ES version did, so one of another shape shows squeezed | a `fit` param on `screen`: `stretch`, or `cover`, the picture at its own shape, cropped to fill the window |
| Turning by itself | a slideshow to watch without the keys | a `seconds_per_picture` param on `controls`, 0 for never, that sends `slides next` |
| Pictures added while it runs | the pictures are listed at the start, and when `folder` or `seed` changes | a `slides find` command; meanwhile `folder` set again lists them anew |
| Filling the screen on the lead's laptop | the default is a window: on 11-24, `window fullscreen on` with vulpen on the laptop's NVIDIA GPU took the whole desktop down, as Generations' todo tells, since the compositor runs on the AMD iGPU | try Vulpen's `gpu toggle` and a restart, so vulpen runs on the GPU the desktop does, or `window vsync on`, before `fullscreen=yes` there |
| Smoother pictures larger than the window | a picture is uploaded at one mip level, so one much larger than the window shows its pixels' steps as it shrinks | upload every mip level and sample between them in `Screen.frag`, as Vulpen's picture part does with `mip_levels` |
| The Pinebook Pro | Vulpen needs Vulkan 1.2 with descriptor indexing and buffer device address, which the Pinebook Pro's Mali-T860 has no driver for | a fallback tier in Vulpen (C10); until then the OpenGL ES version, at `dc22ee7` |

## Left on the old branches

On 2026-11-24 the repository was cleaned up to `main` and `dev`. The other branches held OpenGL ES steps toward "a TouchDesigner light, shaders chained together", which Vulpen's graph now is. They are kept in `../Turtle-OS_backup_voor_branch_cleanup_2026-11-24.bundle`, beside the repository on the lead's machine, and one comes back as a branch with:

    git fetch ../Turtle-OS_backup_voor_branch_cleanup_2026-11-24.bundle refs/remotes/origin/<branch>:<branch>

Each could come back as a node of its own, when the lead asks for it:

| Branch | What it held |
|---|---|
| `development` | the OpenGL ES code tidied: `.clang-format`, an `obj/` folder for the build, README updates |
| `regenerate`, and `textured_canvas` before it | four canvases in a grid over a background, dragged with the mouse; a canvas dropped on the output canvas blends into it |
| `ai-01` | a grid drawn over the pictures, and canvases of one color |
| `ao-02` | a click that switches a canvas between two colors |
| `texture` | a texture of a single picture |
| `copilot/add-text-rendering-canvas` | text drawn with stb_truetype |
| `copilot/update-readme-clarify-data-structure` | a README for parents on sorting the pictures by topic, which the README now covers |
