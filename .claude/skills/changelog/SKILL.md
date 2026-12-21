---
name: changelog
description: Format changes as Discord-style bullets for the Sid Meier's Pirates! rebuild's changelog and keep changelog.txt current. Imported from the as2 project's skill; here the file is kept (user, 2026-11-13).
---

# Changelog

Generate Discord-formatted changelog bullets for changes to the Pirates! rebuild (the modern `pirates64` /
`pirates32` game). Audience is players, NOT engineers. The bullets go to chat (the user pastes them into Discord)
**and are appended to `changelog.txt` at the repo root**, which is the standing record of everything the rebuild
does differently from the original game (user, 2026-11-13: "we should document them with /changelog and keep a
changelog.txt").

## Output rules

- One `-` bullet per change. One line each, wrap only if genuinely long.
- Past tense: "Added X.", "Fixed Y.", "Raised Z from A to B."
- Scope tag at end in parens: `(game)`; `(game, gameplay fix: Key)` for a fix that changes how the game plays (on
  by default, switchable off with its `Config.ini` key); `(game, feature)` for widescreen / borderless / controls work.
- Backtick `code-font` spans for player-visible tokens: `Config.ini` keys and values, file names (`KeyMap.ini`,
  `Landscape.ini`), command-line switches. NOT for C++ class names, function names, or internal symbols.
- Casual register. Slight humour good. Brief.
- **Say what was fixed and stop** (user, 2026-11-13: "Standard practice in changelogs is just to say what was fixed
  and that's it"). One short sentence per bullet. No account of how it came about: never say an earlier release of
  ours broke or "corrected" something, never explain the cause, the measurement or the reasoning, and do not add
  what vanilla did as a trailing explanation. A regression of ours that is fixed reads exactly like any other
  fix. Removed or internal-only things (a dropped key that did nothing) get no bullet.
- **No em-dashes.** Use commas or split into two sentences.

## changelog.txt

- Plain text, newest section first, one section per date or release: a line `== YYYY-MM-DD ==` (or the release
  name), then the bullets under three headings in this order, omitting empty ones: `Features`, `Fixes (always
  on)`, `Gameplay fixes (on by default; each has a Config.ini key to turn it off)`. A gameplay fix's bullet ends
  with its key, e.g. ``(game, gameplay fix: `LandBattleSighting`)``.
- Every change that makes the rebuild behave, look or sound different from the original game has a bullet, with
  "unlike vanilla" or "vanilla did X" where that is the point. This file is how a player finds out what is not
  vanilla.
- Append; never rewrite older sections except to correct a mistake.

## What to include

- Gameplay, visual, audio or performance impact: what changes for the player.
- Vanilla bugs fixed (`PIRATES_BUGFIX`): say what the player saw ("half the tavern crew stayed in daylight
  textures"), not the cause.
- Gameplay-changing fixes (`IsFixEnabled` sites, on by default; turn one off with `<Key> = 0` in `Config.ini`'s
  `[Fixes]` group): say what vanilla did and what the fix changes, and end with the key.
- Modern-build changes (`PIRATES_MODERN`): widescreen, resolutions, borderless window, DXVK, controls, audio
  library, 64-bit.
- Crashes fixed: state the trigger, not the C++ root cause.
- New or changed `Config.ini` keys and defaults, with the old and new value.

## What to exclude

- Reconstruction work: functions written, the gate, claims, names, tools (`tools/`, `checks/`, `build/`). None of
  it is player-visible.
- Fixes with no visible effect: leaks, wrong `delete` forms, out-of-bounds reads whose value was unused, renames,
  retyping. One collective line at most ("Fixed about sixty memory-safety bugs of the original that never showed
  on screen but could crash on a bad day.").
- C++ class names, memory layout, refactor talk.
- Marketing speak, release-notes tone, justification prose.

## Picking the source

If `$ARGUMENTS` names a change, a range or a date, use that. Otherwise, in order: the change just discussed in the
conversation; `git diff HEAD`; the last commit. The evidence for each original bug is in `NOTES.md` (dated entries
under the lane that found it) and at the `#ifdef PIRATES_BUGFIX` or `IsFixEnabled` site itself: read it for what
the player saw, then rewrite.

## Reference voice

- `- Fixed the pirate hunter's warning sound playing a thousand map cells away, so you never heard it. (game)`
- `- Fixed half the tavern regulars standing around in broad-daylight textures (a typo in the original's texture table). (game)`
- `` - Land battle: defenders now spot your party when it actually gets close. Vanilla compared your column with the town's row, so they saw you from across the map. (game, gameplay fix: `LandBattleSighting`) ``
- `` - Added every resolution your monitor offers, any aspect ratio. Vanilla only listed 4:3 modes. (game, feature) ``
