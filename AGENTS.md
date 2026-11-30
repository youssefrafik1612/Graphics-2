# Rules for AI coding agents

This repo is a university team project (DMET 502 Project 2). Every commit must come from a team member.

## Git: never write to the repository

* **Never** run `git commit`, `git push`, `git merge`, `git rebase`, `git reset`, `git tag`,
  `git stash`, `git checkout`/`git switch` to another branch, or anything else that changes
  history, branches or the remote.
* **Never** use `gh` or the GitHub API to create, edit or close PRs, issues, releases or branches.
* Read-only commands are fine: `git status`, `git diff`, `git log`, `git show`, `git branch`.
* When the work is ready, **stop and tell the human which commands to run**, for example:
  ```
  git status
  git add src/player/Player.cpp src/camera/CameraController.cpp
  git commit -m "WP1: boundaries and third-person camera"
  git pull --rebase origin main
  git push origin main
  ```
  Name the exact files to add (never `git add -A`, so stray files don't slip in), and suggest a short
  commit message that starts with the work package (WP1-WP4).
* Do **not** put AI attribution lines (`Co-Authored-By: ...`, "Generated with ...") in suggested
  commit messages or in code comments.

## Working on the code

* Before suggesting a commit, make sure it compiles: `cmake --build --preset mingw`
  (a compile error in the submission = grade 0).
* Each file has an `Owner: WP#` line. Only change the files of the person you are helping, and
  their `TODO(WP#)` items. Headers are a contract shared by the team: you may add to them, but never
  rename or remove an existing signature.
* Keys go only in `src/core/Config.h`. Don't edit `src/vendor/` or `external/`.
* See `README.md` for the build steps, the work packages and the asset list.
