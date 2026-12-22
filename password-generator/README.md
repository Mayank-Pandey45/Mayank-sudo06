# VaultKey — Password Generator

A responsive, browser-only password generator.

## Features
- Generate passwords from 8 to 64 characters.
- Toggle uppercase, lowercase, numbers, and symbols.
- Optionally exclude visually similar characters.
- Copy generated passwords to the clipboard.
- Uses the browser Web Crypto API (`crypto.getRandomValues`) for secure randomness.
- No backend, analytics, account, or password transmission.

## Run locally
Open `index.html` in a modern browser, or run:
`python -m http.server 5500`
Then visit http://localhost:5500/password-generator/ (when serving the repository root).

## Security note
Passwords are generated locally in the browser. Use a trusted, updated browser and avoid generating passwords on shared or compromised devices. This tool does not store generated passwords.