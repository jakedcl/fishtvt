# Contributing to fishtvt

This guide is for Jake, Tom, and Nick — and anyone else helping on the bobber. You do not need to be a git expert.

## Before you start

1. Read [README.md](README.md) and skim [docs/build-plan.md](docs/build-plan.md) for what phase the team is on.
2. Install git. On a Mac, `xcode-select --install` or use [git-scm.com](https://git-scm.com/).

## Clone the repo (first time only)

```bash
git clone https://github.com/jakedcl/fishtvt.git
cd fishtvt
```

## One branch per feature or fix

Do **not** push directly to `main`. Branch as `jake/short-topic` or `nick/short-topic` (cloud agents use the same prefixes):

```bash
git checkout main
git pull origin main
git checkout -b jake/short-topic
```

Examples: `jake/uno-200k-settings`, `nick/puck-measurements`. Tom can use `tom/…` if he is contributing.

## Make changes, commit, push

```bash
# edit files, then:
git status
git add path/to/file
git commit -m "Short sentence: what changed and why"
git push -u origin jake/short-topic
```

Write commit messages in plain English so someone can read the log six months later.

## Open a pull request (PR)

1. Go to [github.com/jakedcl/fishtvt](https://github.com/jakedcl/fishtvt) after you push.
2. GitHub usually shows a **Compare & pull request** button for your branch. Click it.
3. Give the PR a title and a few sentences: what you did, what still needs bench testing.
4. **Jake merges.** Do not merge to `main` unless Jake says to.

After merge, delete the branch on GitHub if it offers to — keeps the repo tidy.

## Decisions and bench results

When you make a decision the team should remember (parts, settings, wiring), add a row to [docs/decision-log.md](docs/decision-log.md).

When you run a bench test (echo in a tub, MT3608 voltage, Wi‑Fi range), capture what you tried, what you saw, and what you changed — in the PR description, an issue, or a short note in the relevant doc. Future you will thank present you.

## Neumi OpenEcho

We start from [Neumi/open_echo](https://github.com/Neumi/open_echo) for shield firmware and viewers. Clone that repo separately; we keep fishtvt-specific changes under `firmware/` here rather than copying their whole tree. Check their README and repository terms before redistributing their code; link back when you borrow files or ideas.

## Questions?

Open a **Task** or **Bench test / bug** issue (templates on GitHub), or message the group chat.