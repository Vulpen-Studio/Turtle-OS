# To do

What Turtle-OS lacks, for a session told "continue Turtle-OS". Read the [README](README.md) and the [principles](docs/architecture/principles.md) first. The lead decides each step (T00): a session proposes, builds what is picked, and lands it on `dev`.

## Before any step

- Vulpen runs from `../Vulpen-GPU` on its `dev` branch, and nothing in it changes from here (T05).
- People run Turtle-OS on the Vulpen release the README's Run and `run.sh` name, v0.3.0. A step that needs what only a later Vulpen holds moves both to that release, once there is one, and is checked on it.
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

- [ ] **What comes next:** a row of the table below.

## What Turtle-OS lacks

| What | Why it is missing | What it would take |
|---|---|---|
| Names in Slovak and Portuguese, and Dutch pinguïn | Vulpen's font draws printable ASCII only, so a name with á, č or ã shows no caption, and the log names it | Vulpen's [accented letters](docs/vulpen-gpu-pull-request/20261128-accented-letters.md) landing, then `recipe sync` of `font` and `glyphs`, keeping Andika |
| A picture in its own shape | `screen` stretches every picture to the window, as the OpenGL ES version did, so one of another shape shows squeezed | a `fit` param on `screen`: `stretch`, or `cover`, the picture at its own shape, cropped to fill the window |
| Turning by itself | a slideshow to watch without the keys | a `seconds_per_picture` param on `controls`, 0 for never, that sends `slides next` |
| Showing the word by a tap | with `reveal=press`, only space and enter show the word, so a touch screen with no keyboard cannot | a press on the band, where `caption` draws it, sends `caption reveal` in place of a turn |
| Pictures for the letter practised | the letter lights up in every name, but the names without it still come | a `slides` param that shows only the topics whose name holds the `letter`, so practising b shows the bear, the bee and the badger |
| Pictures added while it runs | the pictures are listed at the start, and when `folder` or `seed` changes | a `slides find` command; meanwhile `folder` set again lists them anew |
| Filling the screen on the lead's laptop | the default is a window: on 11-24, `window fullscreen on` with vulpen on the laptop's NVIDIA GPU took the whole desktop down, as Generations' todo tells, since the compositor runs on the AMD iGPU | try Vulpen's `gpu toggle` and a restart, so vulpen runs on the GPU the desktop does, or `window vsync on`, before `fullscreen=yes` there |
| Smoother pictures larger than the window | a picture is uploaded at one mip level, so one much larger than the window shows its pixels' steps as it shrinks | upload every mip level and sample between them in `Screen.frag`, as Vulpen's picture part does with `mip_levels` |
| The Pinebook Pro | Vulpen needs Vulkan 1.1 or newer with descriptor indexing and buffer device address, which the Pinebook Pro's Mali-T860 has no driver for | a fallback tier in Vulpen (C10); until then the OpenGL ES version, at `dc22ee7` |

## Left on the old branches

On 2026-11-24 the repository was cleaned up to `main` and `dev`, and on 2026-11-28 to `main` alone, on GitHub too, when `main` moved to Turtle-OS on Vulpen. The other branches held OpenGL ES steps toward "a TouchDesigner light, shaders chained together", which Vulpen's graph now is. They are kept in `../Turtle-OS_backup_voor_branch_cleanup_2026-11-24.bundle`, beside the repository on the lead's machine, and one comes back as a branch with:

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
