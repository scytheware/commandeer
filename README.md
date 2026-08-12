# Commandeer

Commandeer fixes Quake Live prediction problems caused by high FPS and high ping.

Quake Live normally stores 64 user commands. At high FPS and high ping, the client can generate more than 64 commands before the server acknowledges the oldest one. New commands then overwrite commands that prediction still needs.

This can cause three problems:

- Movement can freeze.
- Prediction can jitter.
- The game can show a false `Connection Interrupted` warning.

Commandeer replaces the 64-command buffer with a 512-command buffer, giving prediction enough command history under these conditions.

## Download

Download the latest `commandeer.dll` from the [Releases page](https://github.com/scytheware/commandeer/releases).

## How to use

1. Start Quake Live.
2. Stay in the main menu.
3. Inject `commandeer.dll` with a DLL injector of your choice.
4. Join a server and play normally.

Do not inject Commandeer during a match. Commandeer installs its cgame patches when `cgamex86.dll` loads.

## FPS setup

To raise Quake Live's FPS limit, use:

```text
com_maxfps 250x
```

This allows values up to 1000 FPS. Use an external frame limiter if you want a specific limit below 1000.

## What it changes

- Redirects command writers and readers to a new 512-command buffer.
- Lets prediction use the larger command history.
- Clears the replacement buffer when Quake Live resets its command history.
- Adjusts the command-history check used by the disconnect warning.

Commandeer does not change the network protocol or send more commands in each packet. It only stores more command history locally for client-side prediction.

## Compatibility

Commandeer supports the 32-bit Steam build of Quake Live used during development.

The patch uses fixed offsets. A game update or a different executable may require new offsets.

Inject Commandeer only from the main menu. Injection during a match is not supported.

## Building

Open `commandeer.slnx` in Visual Studio and build:

```text
Release | Win32
```

Visual Studio puts the built DLL in the `Release` folder.

## Source layout

- The `bootstrap.*` files contain the startup code.
- The `module.*` and `modules.*` files provide access to loaded game modules.
- The `globals.*` files contain the replacement command buffer and resolved game pointers.
- The `sdk/` directory contains the Quake Live data layouts.
- The `hooks/quakelive_steam/` directory contains hooks for `quakelive_steam.exe`.
- The `hooks/cgamex86/` directory contains hooks for `cgamex86.dll`.

## Dependencies

- [SafetyHook](https://github.com/cursey/safetyhook) — Boost Software License 1.0
- [Zydis](https://github.com/zyantific/zydis) — MIT License
- [Quake III Arena source](https://github.com/id-Software/Quake-III-Arena) — GNU GPL v2 or later

Each dependency remains under its original license.

## Disclaimer

Commandeer is an unofficial client-side patch. Use it at your own risk. Follow the rules of any server or community you play in.

## Credits

Created by [scytheware](https://github.com/scytheware).

If you use or modify Commandeer, please credit scytheware.

## License

Commandeer is licensed under the GNU General Public License v2.0 or later.

Copyright © 2026 scytheware.