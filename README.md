# VaultKey — Secure Password Generator

A lightweight, responsive password generator that runs entirely in the browser.

## Features
- Cryptographically secure randomness via the Web Crypto API (`crypto.getRandomValues`)
- Unbiased byte selection using rejection sampling
- Adjustable password length (8–64)
- Uppercase, lowercase, digits, symbols, and similar-character exclusion
- Multiple password generation and clipboard copy
- No backend, analytics, accounts, or password storage

## Run locally
Open `index.html` in a modern browser, or serve this folder with any static web server.

## Deploy
Import this repository into Vercel. No build command or framework preset is required; the project is a static HTML app.

## Security notes
Generation is performed locally in the user's browser. Use a trusted, updated device and browser. The strength indicator is an estimate, not a guarantee of security. Do not use this tool on a shared or compromised device.

## License
MIT
