# Discord Rich Presence Integration
[![version][version_badge]][changelog] [![Build status][appveyor_badge]](https://ci.appveyor.com/project/TheQwertiest/foo-discord-rich/branch/master) [![CodeFactor][codefactor_badge]](https://www.codefactor.io/repository/github/theqwertiest/foo_discord_rich/overview/master) [![Codacy Badge][codacy_badge]](https://app.codacy.com/gh/TheQwertiest/foo_discord_rich/dashboard?utm_source=gh&utm_medium=referral&utm_content=&utm_campaign=Badge_grade) 

![foo_discord_rich](https://i.imgur.com/OPLvsku.png)

This is a component for the [foobar2000](https://www.foobar2000.org) audio player, which displays currently played track data via Discord Rich Presence.

Visit [component homepage](https://theqwertiest.github.io/foo_discord_rich) for more info.

## What's new

- **Listening status.** Your Discord status now reads as *Listening* with the music icon, the same way Spotify shows up, instead of listing foobar2000 as a game.
- **Artist and track in the sidebar.** The sidebar shows *Artist - Track Name* rather than just "foobar2000".
- **More album covers.** Cover art is more likely to appear in your Rich Presence now, since failed lookups are retried and MusicBrainz requests are sent with proper identification and rate limiting.

## Releases

Two builds of the component are included, one per foobar2000 architecture. Install the one that matches your foobar2000.exe.

| Build | Folder | foobar2000 version | Status |
| --- | --- | --- | --- |
| 32-bit | [`32x/`](32x) | v2.x 32-bit (tested: v2.26.3 32-bit) | Tested on v2.26.3 |
| 64-bit | [`64x/`](64x) | v2.x 64-bit | Built from the same source; not yet run on a 64-bit v2 install |

- Neither build works with foobar2000 v1.x (for example v1.6.x). Use the 1.2.0 component from upstream for v1.x.
- Both builds come from the 2.0.3-dev source in this repository. Version numbers are shown in the [CHANGELOG](CHANGELOG.md).

To install, copy `foo_discord_rich.dll` into the foobar2000 `user-components` folder (or `user-components-x64` for the 64-bit player), then restart foobar2000.

[changelog]: CHANGELOG.md
[version_badge]: https://img.shields.io/github/release/theqwertiest/foo_discord_rich.svg
[appveyor_badge]: https://ci.appveyor.com/api/projects/status/t5bhoxmfgavhq81m/branch/master?svg=true
[codacy_badge]: https://api.codacy.com/project/badge/Grade/319298ca5bd64a739d1e70e3e27d59ab
[codefactor_badge]: https://www.codefactor.io/repository/github/theqwertiest/foo_discord_rich/badge/master
