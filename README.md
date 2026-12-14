<h1 align="center">Turtle-OS</h1>

<p align="center">
  <b>A picture book that never runs out of pages.</b><br />
  Your own pictures, one at a time, each with its word underneath. Guess the word before it shows. Type a letter, and it lights up in every word.
</p>

<picture>
  <source srcset="docs/images/turtle-os.avif" type="image/avif" />
  <img src="docs/images/turtle-os.png" alt="Turtle-OS: an elephant zooms out with an empty band below it, the word elephant appears, its two e's turn orange, then a turtle and a blue tit follow with the e in their names orange" width="100%" />
</picture>

<p align="center"><sub>The word waits until the child has guessed, then <kbd>e</kbd> lights up every e. Photos: CC0, from Wikimedia Commons (<a href="data/README.md#the-example-pictures">credits</a>).</sub></p>

<p align="center">
  <a href="#what-a-child-gets">What a child gets</a> ·
  <a href="#run">Run</a> ·
  <a href="#point-it-to-your-pictures">Your pictures</a> ·
  <a href="#use-it">Use it</a> ·
  <a href="#settings">Settings</a> ·
  <a href="#how-it-is-built">How it is built</a> ·
  <a href="#license">License</a>
</p>

## What a child gets

- **One picture at a time, with its word.** Pictures sorted into topics (fox, elephant, blue tit, …) fill the screen in a new order each time, each zooming gently out from close up, with the topic's name underneath in [Andika](https://software.sil.org/andika/), a typeface made for children learning to read.
- **Guess first.** The word can wait a few seconds, or until a press of space, so the child names the picture before reading it.
- **Practise a letter.** Type a letter, and it turns orange in every word: the e in elephant, turtle and blue tit. Type it again to turn it off.
- **Made for small hands.** A click or a tap on the right half shows the next picture, on the left half the one before. Escape has to be held for two seconds, so a child pressing keys never closes it.
- **Your pictures, your words.** Point it at any folder, a USB stick or a single topic. 59 animal topics come named in English and Dutch, with Slovak and Portuguese on the way; your own pictures stay out of git.
- **Just the pictures.** It runs on your own computer, with no accounts and no ads.

Turtle-OS is a [Vulpen](https://github.com/Vulpen-Studio/Vulpen-GPU) project. Vulpen stays a repository of its own, and nothing of Turtle-OS goes into it.

> [!IMPORTANT]
> **Turtle-OS runs by itself, in a window of its own, but it needs Vulpen-GPU.** Vulpen builds and runs it, so `./run.sh` needs a checkout of [Vulpen-GPU](https://github.com/Vulpen-Studio/Vulpen-GPU) beside this repository, as `../Vulpen-GPU`. Without one, it stops and says how to clone it.

| Path | Holds |
|---|---|
| `turtle-os/` | the slideshow: a Vulpen view (`view.vlp`) and a folder for each of its nodes |
| [`data/`](data/README.md) | the pictures, sorted by topic: 59 animals, eight example pictures, and how to add your own |
| `run.sh` | builds Vulpen and Turtle-OS, then runs Turtle-OS |
| [`todo.md`](todo.md) | what it lacks, and what could come next |
| [`docs/architecture/`](docs/architecture/principles.md) | the principles it is built by |

## Run

1. Install what Vulpen needs, as [its prerequisites](https://github.com/Vulpen-Studio/Vulpen-GPU/tree/v0.3.0#prerequisites) list: above all a GPU and driver with Vulkan 1.1 or newer, descriptor indexing and buffer device address.
2. Clone Turtle-OS, and Vulpen-GPU beside it at Vulpen's release v0.3.0, which Turtle-OS is built and checked on:

       git clone https://github.com/Vulpen-Studio/Turtle-OS.git
       git clone -b v0.3.0 https://github.com/Vulpen-Studio/Vulpen-GPU.git

   so the two sit side by side:

       ├── Turtle-OS/
       └── Vulpen-GPU/

   A Vulpen-GPU cloned before, as on its `dev` branch, moves to the release with `git -C Vulpen-GPU fetch --tags` and `git -C Vulpen-GPU checkout v0.3.0`.

3. Run it from Turtle-OS' folder (`cd Turtle-OS`):

       ./run.sh                          # builds Vulpen and Turtle-OS, then opens Turtle-OS, filling the screen
       ./run.sh --release                # the same, optimized
       ./run.sh --ide                    # inside Vulpen's ide, with its editor, graph and terminal
       VULPEN=~/src/Vulpen-GPU ./run.sh  # with Vulpen elsewhere

   The first run builds Vulpen, which takes a few minutes; later runs start in seconds.

## Point it to your pictures

Turtle-OS shows every PNG, JPEG, BMP, TGA or GIF in a folder named `images/`, at any depth inside its picture folder. Sort the pictures by topic, each topic's in an `images/` folder of its own:

    data/
    └── biology/
        └── animals/
            ├── birds/
            │   └── blue_tit/
            │       ├── name.txt          the topic's name, in each language, written under its pictures
            │       └── images/
            │           ├── example-blue-tit-in-blossom.jpg
            │           └── example-blue-tit-on-a-twig.jpg
            └── mammals/
                ├── elephant/
                │   └── images/
                └── fox/
                    └── images/

A clone comes with 59 animal topics and eight example pictures, of the fox, the elephant, the blue tit and the turtle, so the first run shows pictures. [`data/README.md`](data/README.md) says how to add an animal, and where each example comes from. Git keeps the pictures you add out of the repository.

The picture folder is the `folder` param of the `slides` node, in [`turtle-os/view.vlp`](turtle-os/view.vlp):

```ini
[node "slides"]
param = folder=../data
```

A relative folder counts from `turtle-os/`, where `view.vlp` is, so `../data` is this repository's own `data/`. To show pictures kept somewhere else, change that one line:

| Your pictures are in | The line |
|---|---|
| this repository's `data/` (the default) | `param = folder=../data` |
| a `data/` folder beside this repository, next to `Vulpen-GPU/` | `param = folder=../../data` |
| a folder of your own | `param = folder=/home/you/Pictures/turtle` |
| a USB stick | `param = folder=/media/you/TURTLE/pictures` |
| one topic only | `param = folder=../../data/biology/animals/mammals/fox` |

The folder may also be a topic's `images/` folder itself. Save `view.vlp` while Turtle-OS runs and it looks in the new folder at once. If it finds no pictures, its log says where it looked.

Inside the ide (`./run.sh --ide`), a line in its terminal does the same, and `view save` keeps it:

    turtle-os: param set slides folder /home/you/Pictures/turtle
    turtle-os: view save

A line's words hold no blanks, so a folder whose path has one, as `My Pictures`, goes into `view.vlp` itself, where the whole line counts.

## Use it

| Do | How |
|---|---|
| The next picture | → (right arrow), or a click or tap on the window's right half |
| The picture before | ← (left arrow), or a click or tap on the window's left half |
| Show the word, when it waits | space or enter |
| Practise a letter | type it, a to z; it turns orange in every name, small or capital. The same letter again turns it off, and another letter takes its place |
| Fill the screen, and back | F11 |
| Quit | hold Escape for two seconds, or the window's close button |

Inside the ide, Escape and F11 stay the ide's: Escape leaves its perform mode. Every press is a command, so the ide's terminal or a script can do the same: `turtle-os: slides next`, `turtle-os: slides previous`, `turtle-os: caption reveal`, `turtle-os: param set caption letter e`.

## Settings

Each is a param in [`turtle-os/view.vlp`](turtle-os/view.vlp), with a comment that says what it does. Change one there, and save it while Turtle-OS runs, or set it from the ide's terminal, as `turtle-os: param set caption reveal press`:

| Node | Param | What it does |
|---|---|---|
| `caption` | `reveal` | when the word shows: `now`, the default; a number of seconds after the picture comes, as `reveal=3`; or `press`, once space or enter is pressed. Until then the band shows empty, so the child knows a word is coming |
| `caption` | `letter` | the letter to practise, `a` to `z`, colored wherever a name holds it; `none`, the default, for none. Typing a letter sets it too |
| `caption` | `capitals` | `yes`, the default, writes every letter of the name as a capital, as VOS; `no` writes it as its `name.txt` spells it |
| `caption` | `text_height` | the name's letters' height, line and all, as a share of the window's height (0.16); the band they sit on is seven eighths of it |
| `slides` | `language` | the language of the name written under each picture, by its code in the topics' `name.txt`: `NL`, the default (every Dutch name but pinguïn), or `EN`. `SK` and `PT` names show once Vulpen's font draws their letters ([request](docs/vulpen-gpu-pull-request/20261128-accented-letters.md)); until then a name it cannot draw shows no band, and the log names it |
| `slides` | `seed` | `random` shuffles the pictures anew each run, and the log names the seed it drew; a whole number, as `seed=7`, shows them in the same order every run |
| `controls` | `hold_to_quit` | the seconds Escape is held to quit a run of its own (2); `0` quits at a press, as the OpenGL ES Turtle-OS did |
| `controls` | `fullscreen` | `yes`, the default, starts filling the screen, as the OpenGL ES Turtle-OS always started, the pointer left free so a click or a tap turns by where it lands; `no` starts in a window, should filling the screen take the desktop down ([why](todo.md#what-turtle-os-lacks)) |
| `screen` | `zoom_from`, `zoom_to`, `zoom_half_life` | each picture starts `zoom_from` times the window's size (7.5), and shrinks toward `zoom_to` (1.05, its edges just past the window's), half the way left every `zoom_half_life` seconds (1.2, about half as fast as the OpenGL ES Turtle-OS) |
| `font` | `face`, `height` | the typeface, [Andika](https://software.sil.org/andika/), made for children learning to read, and the pixels its letters are drawn at before they are scaled to the window (240, sharp on a screen up to 1500 pixels high) |

The colors are in [`turtle-os/palette/theme.ini`](turtle-os/palette/theme.ini), as red, green and blue: `panel`, the band, with an alpha that makes it see-through; `text`, the letters; and `highlight`, the letter practised.

## How it is built

The model, the view and the controller are separate nodes ([T02](docs/architecture/principles.md#slideshow)), which meet only through `view.vlp`'s connections and through commands:

| Part | Node | What it reads and changes |
|---|---|---|
| Model | `slides` | lists the pictures in the `images/` folders under its `folder`, shuffles them by its `seed`, keeps which one is shown and decodes it into its `picture`, and reads each topic's name in its `language` from the topic's `name.txt`; changes only by its params and its commands, `slides next` and `slides previous` |
| View | `screen` | draws the picture `slides` shows over the window, zoomed from when `slides` showed it, which [`contracts/Shown.h`](turtle-os/contracts/Shown.h) hands it |
| View | `caption` | writes the name `slides` shows, centered on a see-through band across the window's bottom, for the `rects` and `glyphs` parts to draw: as its `reveal` param says, at once, after a while or once `caption reveal` asks, and with its `letter` param's letter in the highlight color |
| Controller | `controls` | reads the keys, the letters typed and the pointer's presses, and sends the lines a person could type: `slides next`, `slides previous`, `caption reveal`, `param set caption letter e`, `quit`, `window fullscreen on` |

`font`, `palette`, `rects` and `glyphs` are Vulpen's library parts, dropped in by `recipe drop`: copies of their own, which Turtle-OS may change ([V03](docs/architecture/principles.md#core)). `font` bakes Andika, under the SIL Open Font License ([`Andika-OFL.txt`](turtle-os/font/Andika-OFL.txt)), where Vulpen's bakes Roboto Mono, and `palette`'s theme makes the band see-through.

`turtle-os/shared/Picture.h` is a copy of Vulpen's own, which decodes a picture with stb_image, the library Vulpen carries in its `src/external-libraries/`.

## What changed from the OpenGL ES version

Turtle-OS was an OpenGL ES 2.0 program of its own, with C++17, GLFW and a Makefile, last at commit `dc22ee7` in this repository's history (`git checkout dc22ee7` shows it). `main` holds Turtle-OS on Vulpen, and `dev` its next steps. On Vulpen it does the same as before, with these differences:

- **It needs Vulkan.** Vulpen needs a GPU and driver with Vulkan 1.1 or newer, descriptor indexing and buffer device address. The Pinebook Pro the OpenGL ES version ran on has no Vulkan driver for its Mali-T860, so Turtle-OS no longer runs there.
- **It fills the screen, and F11 gives the window back.** `fullscreen=no` starts it in a window. The pointer stays visible, so a click or a tap turns by where it lands.
- **Pictures keep their shape.** The OpenGL ES version stretched each picture to the window. This one covers the window with it at its own shape, its spare width or height cut evenly at both ends, so nothing is squeezed and no border shows.
- **Where it looks.** The OpenGL ES version looked in `data/` under the folder it was started from. This one counts a relative folder from `view.vlp`'s folder, so it finds the same pictures wherever it is started from, and `folder` points anywhere.
- **What it shows.** PNG, JPEG, BMP, TGA and GIF: what it decodes. The OpenGL ES version also listed WebP files, which it never decoded, and showed 1000 pictures at most; this one shows them all.
- **The zoom** eases by the second, where the OpenGL ES version eased by the frame, so it looks the same on a fast screen and a slow one; it starts and ends where the OpenGL ES version's did at 60 frames a second, but slower, taking about twice as long.
- **Escape** is held two seconds to quit a run of its own, so a child pressing keys does not end it; `hold_to_quit=0` quits at a press, as before. Inside the ide, it is the ide's.
- **The name under the picture.** Each topic's `name.txt` is written under its pictures, in the language `language` names. The OpenGL ES version never showed it.
- **What a child does.** A click or a tap turns the pictures too, the word can wait for a guess (`reveal`), and a letter typed lights up in every name (`letter`). The OpenGL ES version had the arrow keys alone.

## License

*"Let your light so shine before men, that they may see your good works, and glorify your Father which is in heaven."* Matthew 5:16

Copyright 2025-2026 Vulpen Studio, to the glory of Jesus Christ our Lord.

Turtle-OS is licensed under the [Apache License 2.0](LICENSE): use it in any project, open or closed source, changed or not. Whoever passes Turtle-OS on gives its license and its [NOTICE](NOTICE) with it, and marks the files they changed. What it holds of others keeps its own license: the typefaces Andika and Roboto Mono, the SIL Open Font License 1.1 ([`Andika-OFL.txt`](turtle-os/font/Andika-OFL.txt), [`OFL.txt`](turtle-os/font/OFL.txt)), and the example pictures, CC0 1.0 ([their authors](data/README.md#the-example-pictures)). Vulpen, which builds and runs it, is under the Apache License 2.0 too, and the libraries it carries keep theirs.
