# BlazeXiters — Implementation Tasks

## Component 1: Core Headers
- [ ] Create `Offsets.h` — All OB53 ARM64 offsets
- [ ] Create `GameStructs.h` — Il2cpp types, Vector3, player cache

## Component 2: Game Hooks
- [ ] Rewrite `Main.cpp` — Real il2cpp hooks with OB53 offsets

## Component 3: ESP Rendering
- [ ] Create `ESP.h` — ESP header
- [ ] Create `ESP.cpp` — ESP line/box/name/health/distance drawing

## Component 4: Aimbot Engine
- [ ] Create `Aimbot.h` — Aimbot header
- [ ] Create `Aimbot.cpp` — Target selection, bone, FOV, smoothness

## Component 5: Menu Enhancement
- [ ] Modify `ImGuiMenu.h` — Add new state variables
- [ ] Modify `ImGuiMenu.cpp` — New toggles, weapon section, status
- [ ] Modify `ImGuiHook.cpp` — ESP call, DPI, frame timing

## Component 6: Build & Java
- [ ] Modify `Android.mk` — Add new source files
- [ ] Verify build compiles
