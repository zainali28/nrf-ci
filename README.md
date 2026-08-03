# nRF Connect SDK CI/CD Starter

A generic nRF Connect SDK app (a blinky, built like a real project) wired to a
5-stage GitHub Actions pipeline. Push it, and GitHub automatically:

1. **Sets up the dev env** - runs inside Nordic's official NCS toolchain container
2. **Checks syntax/format** - `clang-format` against Zephyr style
3. **Runs static analysis** - `cppcheck`
4. **Builds** - `west build` -> produces `zephyr.hex`
5. **Flashes** - to your nRF52840 DK (via a self-hosted runner, see below)

Stages 1-4 run for free on GitHub's cloud. Stage 5 runs on your own machine
because flashing needs a physical board.

---

## Part A: Get stages 1-4 working (do this first)

You need `git` and a GitHub account. That's it. The toolchain lives in the
cloud container, so you don't install anything else.

1. Create an empty repo on GitHub (no readme/gitignore).
2. In a terminal inside this folder:

       git init
       git add .
       git commit -m "nRF CI starter"
       git branch -M main
       git remote add origin https://github.com/YOU/YOUR-REPO.git
       git push -u origin main

3. Open the **Actions** tab on GitHub. Watch the `build` job run through
   format check -> static analysis -> SDK fetch -> build. First run is slow
   (it downloads the SDK, ~10 min); later runs are faster.
4. Green check = your firmware built in the cloud. Download the `.hex` from
   the run's "Artifacts" section.

The `flash` job will show as skipped/waiting - that's expected until Part B.

---

## Part B: Enable stage 5 (flashing your DK)

Flashing can't happen in the cloud (no board there). You install a small
GitHub program called a **self-hosted runner** on a PC that has your DK
plugged in. GitHub then sends the flash job to that PC.

### One-time setup on the PC with the DK

1. Install the flashing tools on that PC:
   - `nrfutil` (Nordic's tool) with the `device` command installed, OR
   - the older `nrfjprog` (part of the nRF Command Line Tools)
   - the J-Link drivers (the DK's onboard debugger is a J-Link)

   Verify: plug in the DK, run `nrfutil device list` - it should show your DK.

2. Register the runner:
   - On GitHub: repo -> **Settings** -> **Actions** -> **Runners** ->
     **New self-hosted runner**.
   - Pick your OS, then copy-paste the commands GitHub shows you. They
     download the runner and connect it to your repo.
   - When it asks for **labels**, add: `nrf52840dk`
     (the workflow routes the flash job using `runs-on: [self-hosted, nrf52840dk]`)

3. Start the runner (`./run.sh` on Linux/Mac, or install it as a service so
   it's always on). Leave the DK plugged in.

### Now the loop works end to end

Push to `main` -> cloud builds (stages 1-4) -> your PC flashes the DK (stage 5).
You change code, `git push`, and moments later your board is running the new
firmware. That's the full CI/CD loop for firmware.

> Safety note: the flash job only runs on direct pushes to `main`, never on
> pull requests, so random PRs can't reprogram your board.

---

## Try the learning exercises

**Break the formatter (stage 2):** mess up the indentation in `src/main.c`,
push, watch the `build` job go red at "Check code formatting". Run
`clang-format -i src/*.c src/*.h` locally to auto-fix, push again -> green.

**Trigger static analysis (stage 3):** in `src/blink.c`, add a bug like an
unused variable or a `return base / 0;`. Push and watch cppcheck catch it.

**Break the build (stage 4):** misspell a function name. Watch it fail at the
build step with a compiler error - same error you'd see in the IDE, but caught
automatically.

---

## Mapping this to your real firmware later

- Change `revision:` in `west.yml` to the SDK version your product uses.
- Change the board in the build step (`-b nrf52840dk/nrf52840`) to your real
  board target.
- Point `target_sources` in `CMakeLists.txt` at your actual source files.
- Everything else - the 5 stages, the container, the runner - stays the same.

The hard part of moving your real project off Simplicity Studio is getting it
to build with `west`/CMake instead of the IDE button. Once `west build` works
locally, this pipeline builds it in the cloud unchanged.
