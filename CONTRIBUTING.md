# Contributing

Thanks for your interest in contributing to DeskTag!

Ask questions, report bugs and suggest features in the [issues](../../issues). Please search the existing ones first. Before you work on something bigger, such as a new board, open an issue so we can discuss it.

## Setup

The README in each folder explains how to set it up and run the tests:

- [firmware/README.md](firmware/README.md)
- [web/README.md](web/README.md)
- [mounts/README.md](mounts/README.md)

## Pull requests

- Branch off `main` and keep each pull request to one fix or feature.
- Run the tests of the folder you changed.
- Format the code: `clang-format` for the firmware, `npm run format` for the website, `uv run ruff format` for the mounts.
- The firmware and the website each have their own copy of the screens and texts, so change them in both.

Write commit messages as [Conventional Commits](https://www.conventionalcommits.org/), for example `feat: add a vacation screen` or `fix: keep the status after a tap`.

## Security

Do not report vulnerabilities in public issues. See [SECURITY.md](SECURITY.md).

## License

By contributing, you agree that your contribution is under the [MIT license](LICENSE).
