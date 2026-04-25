# Karios — Design Document

> Living design doc. Source of truth for scope, pillars, and anti-goals.
> When the design changes, update this file before changing code.

## Elevator Pitch

A parkour arena-fighter battle royale with an open-world ninja survival mode.
Movement freedom of **Shinobi Striker / Xenoverse 2**. Close-combat tightness
of **Jump Force**. Lethality and tone of **CoD Warzone**. Serious. Weighty.
Not corny.

## Two Modes, One Engine

| Mode | Description | Scope phase |
|---|---|---|
| **Survival / RPG** | Open-world ninja village. Learn jutsu, do missions, fight bandits, grow clan. | Vertical slice (now) |
| **Battle Royale** | Squads of 3 drop into "The Withering" — a distorted reality zone that shrinks. | After combat engine is proven |

Same combat and movement engine powers both modes.

## Pillars

1. **Chakra-gated freedom, not free flight.** Bursts of ninja mobility, never
   sustained. Gravity always wins eventually.
2. **Combat tightens, it doesn't mode-switch.** Exploration and fighting are
   the same controller state, with subtle tightening when enemies are close.
3. **Clash moments stay brief.** ~0.6s window, single input, no cinematic
   camera swings.
4. **Earned power, not picked power.** Jutsu are loot scrolls. No awakened
   transformations. No hero-shooter character abilities.
5. **Tone: moonlit, not neon.** Ninja Gaiden weight, not Naruto anime woosh.

## Movement Kit

| Verb | Cost | Behavior |
|---|---|---|
| Walk / Sprint | Stamina | Standard CoD-grounded locomotion. |
| Slide | Free | From sprint, holds momentum, low profile. |
| Mantle / Vault | Free | Auto-detected ledges and obstacles. |
| Wall Run | 10 chakra/s | Up to 2.5s, 1.2x speed boost. |
| Chakra Dash | 15 chakra | 0.35s directional burst, 2.8x speed. |
| Shunshin (vanish) | 40 chakra | Teleport up to 15m, 0.12s travel. |
| Double Jump | 10 chakra | Chakra-powered second air input. |

**Explicitly excluded**: flight, hover, ki blasts, floating idle.

## Combat Core

- **Light / heavy melee** — 3-hit chain into finisher.
- **Guard** — reduces damage, breaks at full posture loss.
- **Clash** — heavy-vs-heavy triggers 0.6s window, single timing input decides.
- **Substitution Jutsu** — dodge ability, 25 chakra, short i-frame window.
- **Ranged** — kunai (physics projectile), shuriken (multi), bow (precision).
- **Jutsu slots** — 2 ability buttons, filled by looted scrolls.

## Close-Combat Tightening

When an enemy is within **5m** with a weapon drawn:

- Camera zooms slightly, FOV tightens
- Soft auto-face toward nearest threat
- Light/heavy chain unlocks on attack inputs
- Stamina regen slows
- Clash detection activates

No mode button. No UI indicator. Feel, not signal.

## Chakra Economy

- Max 100, regen 8/s after 1.5s of non-use.
- Wall running drains per-second (10/s) — can't camp on walls.
- Shunshin is the most expensive single action (40) — scarcity = tactical.
- Consumables: chakra pill (+50 instant), soldier pill (+100 but -max-HP for 30s).

## Anti-Goals

Things we will **not** build, even if asked:

- Sustained flight or hover
- Awakened / transformation cinematics
- Tag-team character switching
- Ki blasts as primary attack
- Cinematic clash camera swings
- Buy stations (Warzone-style currency)
- Hero-shooter "character abilities" (Marvel Rivals)
- Chibi proportions or cartoon color palette
- 4v4 arena mode (Shinobi Striker's structure)

## Vertical Slice Scope (First Milestone)

- 1 playable character, full movement kit
- 1 small test map (Tilted Towers size, ninja village biome)
- Combat core: light/heavy chain, guard, substitution, kunai throw
- 2 jutsu (1 offensive, 1 utility) via GAS
- 1 bandit NPC (basic behavior tree)
- Chakra system with regen
- Diegetic chakra UI (forearm seal glow)
- **Single-player only.** No networking yet.

Deferred: multiplayer, BR zone, village building, clan system, biomes, missions, progression.

## Tech Stack

- **UE 5.4**, hybrid C++ + Blueprint
- **Enhanced Input** for all bindings
- **GAS (Gameplay Ability System)** for jutsu + chakra
- **Custom CharacterMovementComponent** for parkour states
- **Niagara** for VFX
- **MetaSounds** for adaptive audio

## BR Match Loop (Future — not in slice)

- Squads of 3, 60 players per match
- Drop via summoned hawks
- Loot: weapons, jutsu scrolls, consumables
- Zone: **The Withering** — creeping genjutsu storm
- Revive: **Rinne Rebirth** — hold shrine 15s to revive downed squadmate
- Match phases:
  1. Drop-in (0–2 min): Shinobi Striker feel
  2. Midgame (2–15 min): Warzone feel
  3. Final circle (15+ min): Jump Force feel

## Verification Checklist

The vertical slice ships when a tester can:

1. Traverse the test map using all parkour verbs without fighting controls
2. Engage a bandit and feel controls tighten automatically at close range
3. Land a 3-hit combo, get clashed on heavy, feel the 0.6s window
4. Throw a kunai with real physics
5. Cast a jutsu, see chakra drain + regen
6. Die and feel combat was readable and fair, not RNG
