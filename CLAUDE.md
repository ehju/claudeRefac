# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project overview

This is a refactoring exercise project: the codebase is a single-file Windows console C++ application (`assmblyCar.cpp`) that simulates a step-by-step "car assembly" configurator (user picks a car type, engine, brake system, and steering system via a numbered CLI menu, then can "run" or "test" the resulting combination against a set of incompatibility rules). The goal of work here is to refactor this existing code to satisfy given requirements, not to build new features from scratch — preserve existing observable behavior unless a requirement explicitly says to change it.

Build system: Visual Studio project (`Project1.vcxproj`, MSBuild, `v145` toolset, C++20, VC++ Win32/x64 Debug/Release configurations).

## Build/test commands

This is a Visual Studio (MSBuild) project, not a CMake/Makefile project.

- Build (from a Developer Command Prompt / VS environment):
  ```
  msbuild Project1.vcxproj /p:Configuration=Debug /p:Platform=x64
  msbuild Project1.vcxproj /p:Configuration=Release /p:Platform=x64
  ```
- Or open `Project1.vcxproj` in Visual Studio and build/run normally (F5 / Ctrl+F5).
- NuGet package restore is required before building Debug: the project references `gmock 1.11.0` (`packages.config`) which must be restored into `..\packages\gmock.1.11.0\` (one directory above the project) before `gmock.targets` can be imported.
- Run the built executable directly for interactive use: `x64\Debug\Project1.exe` (or `x64\Release\Project1.exe`).

## Architecture

`assmblyCar.cpp` compiles to two entirely different programs depending on the `_DEBUG` preprocessor flag, controlled by `#ifdef _DEBUG` / `#else` at the top of the file:

- **Debug build**: `main()` runs the GoogleMock/GoogleTest suite (`testing::InitGoogleMock()` + `RUN_ALL_TESTS()`). No application logic is compiled in this branch — it's purely a test-runner entry point. Test cases themselves are not yet present in this repo.
- **Release build (or any non-`_DEBUG` build)**: `main()` runs the actual interactive car-configurator CLI.

Because both branches share one `main()` inside a single `#ifdef`, there's no way to run the interactive app and the test suite in the same binary — the Debug configuration is dedicated to tests, and Release is dedicated to the app. Keep this in mind when adding either new app features or new tests: app code changes belong in the `#else` branch, test code belongs in the `#ifdef _DEBUG` branch (or files it includes).

### Interactive CLI flow (Release branch)

The app is a simple state machine over the `QuestionType` enum (`CarType_Q → Engine_Q → brakeSystem_Q → SteeringSystem_Q → Run_Test`), driven by an `int step` variable in the main loop:

- User answers are validated by range per step, then stored into a global `int stack[10]` array indexed by `QuestionType` (e.g. `stack[CarType_Q]`, `stack[Engine_Q]`).
- Entering `0` at any step (except the first) goes back one step; `0` at `Run_Test` restarts from `CarType_Q`.
- Typing `exit` quits the loop.
- Once all four parts are selected, `Run_Test` lets the user either "run" (`runProducedCar`) or "test" (`testProducedCar`) the assembled car.

### Compatibility rules

Both `isValidCheck()` (used by `runProducedCar`) and `testProducedCar()` independently encode the same set of incompatible part combinations against the `stack[]` values:

- Sedan + Continental brakes → invalid
- SUV + Toyota engine → invalid
- Truck + WIA engine → invalid
- Truck + Mando brakes → invalid
- Bosch brakes (`BOSCH_B`) + any steering system other than Bosch (`BOSCH_S`) → invalid

If these rules change, update both functions — they are not shared/deduplicated in the current code.

## Repository notes

- `pdf/` contains an unrelated reference/training document, not project source.
- `x64/` (build output) and `*.vcxproj.user` are gitignored; don't expect them to be tracked.
