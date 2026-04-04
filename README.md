<div align="center"><img src="/.github/logotype-dark.png" width="400" title="Happy Coder" alt="Happy Coder"/></div>

<h1 align="center">
  Mobile and Web Client for Claude Code & Codex
</h1>

<h4 align="center">
Use Claude Code or Codex from anywhere with end-to-end encryption.
</h4>

<div align="center">
  
[📱 **iOS App**](https://apps.apple.com/us/app/happy-claude-code-client/id6748571505) • [🤖 **Android App**](https://play.google.com/store/apps/details?id=com.ex3ndr.happy) • [🌐 **Web App**](https://app.happy.engineering) • [🎥 **See a Demo**](https://youtu.be/GCS0OG9QMSE) • [📚 **Documentation**](https://happy.engineering/docs/) • [💬 **Discord**](https://discord.gg/fX9WBAhyfD)

</div>

<img width="5178" height="2364" alt="github" src="/.github/header.png" />


<h3 align="center">
Step 1: Download App
</h3>

<div align="center">
<a href="https://apps.apple.com/us/app/happy-claude-code-client/id6748571505"><img width="135" height="39" alt="appstore" src="https://github.com/user-attachments/assets/45e31a11-cf6b-40a2-a083-6dc8d1f01291" /></a>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;<a href="https://play.google.com/store/apps/details?id=com.ex3ndr.happy"><img width="135" height="39" alt="googleplay" src="https://github.com/user-attachments/assets/acbba639-858f-4c74-85c7-92a4096efbf5" /></a>
</div>

<h3 align="center">
Step 2: Install CLI on your computer
</h3>

```bash
npm install -g happy-coder
```

<h3 align="center">
Step 3: Start using `happy` instead of `claude` or `codex`
</h3>

```bash

# Instead of: claude
# Use: happy

happy

# Instead of: codex
# Use: happy codex

happy codex

```

## System Requirements

- **Node.js**: >= 18.0.0
- **npm**: >= 9.0.0
- **Operating Systems**: macOS, Linux, Windows
- **Claude Code or Codex** installed on your system

## How does it work?

On your computer, run `happy` instead of `claude` or `happy codex` instead of `codex` to start your AI through our wrapper. When you want to control your coding agent from your phone, it restarts the session in remote mode. To switch back to your computer, just press any key on your keyboard.

## 🔥 Why Happy Coder?

- 📱 **Mobile access to Claude Code and Codex** - Check what your AI is building while away from your desk
- 🔔 **Push notifications** - Get alerted when Claude Code and Codex needs permission or encounters errors  
- ⚡ **Switch devices instantly** - Take control from phone or desktop with one keypress
- 🔐 **End-to-end encrypted** - Your code never leaves your devices unencrypted
- 🛠️ **Open source** - Audit the code yourself. No telemetry, no tracking
- 🌐 **Web and Desktop** - Access from web browsers or desktop app

## 📦 Project Components

- **[Happy App](https://github.com/slopus/happy/tree/main/packages/happy-app)** - Web UI + mobile client (Expo + Tauri)
- **[Happy CLI](https://github.com/slopus/happy/tree/main/packages/happy-cli)** - Command-line interface for Claude Code, Codex, and Gemini
- **[Happy Agent](https://github.com/slopus/happy/tree/main/packages/happy-agent)** - Remote agent control CLI (create, send, monitor sessions)
- **[Internal Documentation](https://github.com/slopus/happy/tree/main/docs)** - Protocol, backend architecture, and more

## Run From Source (Repo Checkout)

```bash
# from repository root
yarn install
yarn cli --help
yarn cli codex
```

## Release (Maintainers)

```bash
# from repository root
yarn release
```

## 🛠️ Development Setup

For detailed development setup instructions, including iOS, Android, and macOS desktop variant builds, see [CONTRIBUTING.md](CONTRIBUTING.md).

## 🤝 Contributing

We welcome contributions! Here are some ways you can help:

1. Report bugs and suggest features on our [Discord](https://discord.gg/fX9WBAhyfD)
2. Submit pull requests for bug fixes or new features
3. Improve documentation
4. Help translate the app to more languages

See [CONTRIBUTING.md](CONTRIBUTING.md) for more information.

## ❓ Frequently Asked Questions

**Q: Is Happy Coder free?**  
A: Yes! Happy Coder is open source and free to use.

**Q: Do I need Claude Code or Codex to use Happy Coder?**  
A: Yes, Happy Coder is a wrapper around Claude Code and Codex, so you need to have them installed.

**Q: Is my code secure?**  
A: Yes! All communication is end-to-end encrypted. Your code never leaves your devices unencrypted.

**Q: Can I use Happy Coder with multiple AI models?**  
A: Yes! Happy Coder supports Claude Code, Codex, and Gemini.

## 🏠 Who We Are

We're engineers scattered across Bay Area coffee shops and hacker houses, constantly checking how our AI coding agents are progressing on our pet projects during lunch breaks. Happy Coder was born from the frustration of not being able to peek at our AI coding tools building our side hustles while we're away from our keyboards. We believe the best tools come from scratching your own itch and sharing with the community.

## 📚 Documentation & Contributing

- **[Documentation Website](https://happy.engineering/docs/)** - Learn how to use Happy Coder effectively
- **[CONTRIBUTING.md](CONTRIBUTING.md)** - Development setup including iOS, Android, and macOS desktop variant builds
- **[Edit docs at github.com/slopus/slopus.github.io](https://github.com/slopus/slopus.github.io)** - Help improve our documentation and guides
- **[Internal Docs](https://github.com/slopus/happy/tree/main/docs)** - Protocol, architecture, and implementation details

## Community & Support

- **[Discord Server](https://discord.gg/fX9WBAhyfD)** - Join our community for support and discussions
- **[GitHub Issues](https://github.com/slopus/happy/issues)** - Report bugs and request features
- **[Twitter/X](https://twitter.com/happy_engineering)** - Follow us for updates

<div align="center"><img src="/.github/mascot.png" width="200" title="Happy Coder" alt="Happy Coder"/></div>

## License

MIT License - see [LICENSE](LICENSE) for details.
