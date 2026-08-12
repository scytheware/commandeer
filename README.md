# Commandeer

Commandeer prevents Quake Live prediction problems that occur when you use high FPS with high ping.

Quake Live normally stores 64 user commands. At high FPS and high ping, the client can have more than 64 commands in transit. The game then overwrites commands that prediction still requires.

This problem can cause these effects:

- Movement freezes.
- Prediction jitters.
- A false `Connection Interrupted` warning appears.

Commandeer replaces the 64-command buffer with a 512-command buffer. The client can then keep enough commands for prediction.

## Download

Download the latest `commandeer.dll` from the [Releases page](https://github.com/scytheware/commandeer/releases).

## How to use

1. Start Quake Live.
2. Stay in the main menu.
3. Inject `commandeer.dll` with a DLL injector of your choice.
4. Join a server and play normally.

Do not inject Commandeer during a match. Commandeer installs its cgame patches when `cgamex86.dll` loads.

## FPS setup

To let Quake Live run above its normal FPS limit, use:

```text
com_maxfps 250x
```

This command permits values up to 1000 FPS. Use an external frame limiter if you want a specific FPS value.

## What it changes

- Command writers store commands in a new 512-command buffer.
- Command consumers read commands from the new buffer.
- Prediction uses the larger command history.
- The game clears the new buffer when it resets command history.
- The disconnect-warning check uses the larger command history.

Commandeer does not change the network protocol. It does not increase the number of commands in each packet. It only keeps more command history on the client.

## Compatibility

Commandeer supports the 32-bit Steam version of Quake Live that was used during development.

The patch uses offsets from that version of the game. A future game update can change these offsets. A different executable can also use different offsets.

Inject Commandeer only from the main menu. Injection during a match is not supported.

## Building

Open `commandeer.slnx` in Visual Studio and build:

```text
Release | Win32
```

Visual Studio puts the built DLL in the Release folder.

## Dependencies

- [SafetyHook](https://github.com/cursey/safetyhook) — Boost Software License 1.0
- [Zydis](https://github.com/zyantific/zydis) — MIT License
- [Quake III Arena source](https://github.com/id-Software/Quake-III-Arena) — GNU GPL v2 or later

These dependencies use their own licenses.

## Disclaimer

Commandeer is an unofficial client-side patch. You are responsible for its use. Follow the rules of each server and community that you use.

## Credits

Created by [scytheware](https://github.com/scytheware).

Please give credit to scytheware if you use or modify Commandeer.

## License

Commandeer is licensed under the GNU General Public License v2.0 or later.

Copyright © 2026 scytheware.
