# Accented letters in the library's font and text parts

**Status:** proposed, 2026-11-28 (decision C a, the lead's word: English and Dutch captions now, Slovak and Portuguese when Vulpen draws their letters).

## Why Turtle-OS needs it
Turtle-OS writes each topic's name under its pictures, in the language its `language` param
names, so children learn the word. Each topic's `name.txt` holds the name in English,
Dutch, Slovak and Portuguese. Of the 59 names in each language, 29 Slovak, 9 Portuguese
and 1 Dutch need letters past ASCII, as ťava, korytnačka, gavião, pavão and pinguïn; no
English name does. The letters they use, á ã č ç ď ê í ï ľ ň ó ô š ť ú ý ž, all lie
between U+00E1 and U+017E.

Vulpen's `font` part bakes printable ASCII only, from the space to the tilde
(`contracts/Font.h`: `first_printable`, `last_printable`, and `Metrics::advance` sized to
them). `shared/Labels.h` writes a byte a Character, so a UTF-8 letter becomes two
Characters, and `glyphs` folds a code the font lacks.

## What Vulpen gains
The library's text parts show the Latin letters of Western and Central European languages:

- `font` bakes Unicode's Latin-1 Supplement and Latin Extended-A, U+00A0 to U+017F, beside
  printable ASCII: 352 glyphs where it bakes 95, so its atlas grows about 3.7 times.
- `Labels` reads its text as UTF-8, a Character a code point, so `x` and `count` count
  letters, not bytes.
- `glyphs` draws a code point as it draws a code now, by its place in the font's range.
- The parts that take typed text keep what the font draws, so the ide's terminal and editor
  take accented letters too.

No engine change (V05): it is the `font`, `glyphs` and shared text code in the library, and
the Font contract they share (V11). A face that lacks a letter bakes an empty cell for it,
as it does for an ASCII one.

- Touches: V05, V11, C02, C14.
- Every view that shows words in a language other than English gains it.

## How Turtle-OS makes do meanwhile
Its `caption` node writes a name only when every letter is printable ASCII: all English
names and all Dutch names but pinguïn. Another name writes no caption, and the log says
which name and why, once.

## When it lands
Turtle-OS drops the `font` and `glyphs` parts anew, keeping Andika as its face (Andika
covers both ranges), and the Slovak and Portuguese captions show.
