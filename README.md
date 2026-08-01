# Commandeer

Commandeer fixes Quake Live prediction problems caused by playing with high FPS and high ping.

Without this patch, Quake Live can run out of saved commands. This can cause:

- Movement to freeze
- Prediction to feel jittery
- False `Connection Interrupted` warnings

Commandeer replaces the original 64-command buffer with a larger 512-command buffer. This gives the game enough command history for high-FPS play.

## Download

Download the latest `commandeer.dll` from the [Releases page](https://github.com/scytheware/commandeer/releases).

## How to use

1. Start Quake Live.
2. Stay in the main menu.
3. Inject `commandeer.dll` with a DLL injector of your choice.
4. Join a server and play normally.

Do not inject Commandeer while you are already in a match. Commandeer installs the cgame patches when `cgamex86.dll` loads.

To let Quake Live run above its normal FPS limit, use:

```text
com_maxfps 250x
```

You can use an external frame limiter if you want a specific FPS below 1000.

## What it changes

- Saves generated commands in a 512-command buffer
- Reads packet commands from the larger buffer
- Lets prediction replay more saved commands
- Clears the larger buffer on `map_restart`
- Fixes the command check used by the disconnect warning

Commandeer does not change the network protocol or make the client send more commands in each packet. It only keeps more command history on your own client.

## Compatibility

Commandeer is made for the 32-bit Steam version of Quake Live used during development.

The patch uses offsets from that version of the game. A future game update or a different build may need new offsets.

## Building

Open `commandeer.slnx` in Visual Studio and build:

```text
Release | Win32
```

The built DLL will be in the Release folder.

## Dependencies

- [SafetyHook](https://github.com/cursey/safetyhook) — Boost Software License 1.0
- [Zydis](https://github.com/zyantific/zydis) — MIT License
- [Quake III Arena source](https://github.com/id-Software/Quake-III-Arena) — GNU GPL v2 or later

These projects keep their own licenses.

## Disclaimer

Commandeer is an unofficial client-side patch. Use it at your own risk and follow the rules of the servers and communities you play in.

## Credits

Created by [scytheware](https://github.com/scytheware).

If you use or modify Commandeer, credit would be appreciated :3

## License

Commandeer is licensed under the GNU General Public License v2.0 or later.

Copyright © 2026 scytheware.
