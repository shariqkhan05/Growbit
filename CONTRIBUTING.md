# Contributing to Growbit

Thanks for helping! Growbit is open source (MIT). Anyone can use, change and share it.

## Ways to help
- Report bugs or hardware problems (open an Issue, include your board, sensor model and Serial Monitor output).
- Add or tune plant profiles in `plants.h`.
- Translate the web app (it currently has English and Urdu).
- Improve the docs or the wiring guide.

## Quick start
1. Fork the repo and create a branch: `git checkout -b my-change`.
2. Copy `secrets.example.h` to `secrets.h` and add your own Wi-Fi and keys. This file is git-ignored.
3. Make your change and test it on a board if you can.
4. Open a Pull Request and describe what you changed and how you tested it.

## Rules
- **Never commit real passwords, API keys, Firebase secrets or personal data.**
- Keep `config.h` free of real credentials (placeholders only).
- Keep `dashboard.h` and `Growbit_Website.html` in sync (same web app).
- Keep changes small and focused.
