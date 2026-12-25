# Choosing the first campaign for the FE10 editor

Research snapshot, 2026-12-16. **Recommend FE7, The Blazing Blade, US/Australia
(`AE7E`), Lyn Hard Mode.** Confirm the choice by testing the missing Seize action and
a chapter transition with original content first. The backup choice is FE8 US if
we want to exercise reinforcements early. FE9 is the stronger test of a 3D pipeline.

This ranks the first two playable maps for [M4.3](EDITOR_PLAN.md#5-m43-choose-a-donor-and-validate-the-first-slice).
The priority is hand authoring, then an importer. The relevant cost is what each opening
requires **beyond** the common work of loading a new map, deploying units, showing
dialogue, resolving objectives and restoring a campaign save.

## Comparison

| Rank | Candidate and reference version | What the opening tests | Additional work and decision |
|---|---|---|---|
| 1 | [FE7 US](https://github.com/7ucina/fireemblem7u/tree/cc25be0657bc83be7dff8c8c248967e068df0b65) · GBA | [Prologue](https://fireemblemwiki.org/wiki/A_Girl_from_the_Plains) and [Ch. 1](https://fireemblemwiki.org/wiki/Footsteps_of_Fate) are both 15 × 10. One player and two enemies, then three players and five enemies. Seize, then rout. | Add an explicit Seize command. Hard Mode removes the forced tutorial actions. The normal tutorial and its scripted outcomes would add a second project to the same test. |
| 2 | [FE8 US](https://github.com/FireEmblemUniverse/fireemblem8u/tree/9b69898c1e27fa9e17283372aeb46b6bd160ee17) · GBA | [Prologue](https://github.com/FireEmblemUniverse/fireemblem8u/blob/9b69898c1e27fa9e17283372aeb46b6bd160ee17/src/events/prologue-eventinfo.h) checks boss defeat. [Ch. 1](https://github.com/FireEmblemUniverse/fireemblem8u/blob/9b69898c1e27fa9e17283372aeb46b6bd160ee17/src/events/ch1-eventinfo.h) combines Seize, turn-two allies and conditional enemy reinforcements. | Excellent data reference. Requires trigger state, spawning and resuming without duplicate arrivals. Pick this first if event coverage outweighs speed to the first finish. |
| 3 | [FE9 US](https://github.com/Cenzo239/path-of-radiance-decomp/tree/8b3df88b2641a6d9fd6002927085c17f14fc673f) · GameCube | [Prologue](https://fireemblemwiki.org/wiki/Mercenaries) has successive training opponents. [Ch. 1](https://fireemblemwiki.org/wiki/The_Battle_Begins) combines Seize with village interactions and scripted destruction. | Best candidate for testing Tellius-style staging. Need encounter sequencing, tile state and eventually 3D scene conversion. [FE9 format notes](https://github.com/StanHash/FE9-DOC) and [FE10 layouts](../formats/maps_events.md) require a field-by-field comparison. Shared terminology alone cannot establish compatibility. |
| 4 | [FE6 JP](https://github.com/FireEmblemUniverse/fireemblem6j/tree/b0631906ac53a0765dc0862eb5e54ca86bcaa399) · GBA | Starts with [Ch. 1](https://github.com/FireEmblemUniverse/fireemblem6j/blob/b0631906ac53a0765dc0862eb5e54ca86bcaa399/src/chapterinfo/event_info/ch1.c) and [Ch. 2](https://github.com/FireEmblemUniverse/fireemblem6j/blob/b0631906ac53a0765dc0862eb5e54ca86bcaa399/src/chapterinfo/event_info/ch2.c). Both use Seize. | Strong source coverage. A faithful first pair adds visits, village changes, shops and a group arriving on turn two. It would also require accepting two numbered chapters in place of a playable prologue and Ch. 1. |
| 5 | [FE11 US](https://github.com/Eebit/fe11-us/tree/9667369a16ead02cc4764c7876dea3bb866bbc70) · DS | The [prologue has four parts](https://fireemblemwiki.org/wiki/List_of_chapters_in_Fire_Emblem%3A_Shadow_Dragon) before Ch. 1. | The first two parts would test Seize and party changes, but would leave most of the requested opening untested. Partial source coverage makes an independent behavioral reference more important. |

## How much is actually decompiled?

A matching build can link original assembly or include original data. Code coverage,
matching functions and matching bytes have different denominators. These figures are
upstream reports at the revisions above. No donor build or playthrough was reproduced here.

| Project | Evidence | Interpretation |
|---|---|---|
| FE7 US | The [maintainer's status](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/README.md#status) reports all game functions matching in C, including documented compiler workarounds. | Some libraries and audio remain in assembly. Assets and remaining data still need the matching ROM. [Event and data notes](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/docs/port-data.md) describe what is already structured. |
| FE6 JP | [FE Decomp Portal data](https://progress.deco.mp/data/fireemblem6/jp/?mode=all) at `b063190` reports 646,924 of 646,924 code bytes. | 100% on that metric. The project's [nonmatching notes](https://github.com/FireEmblemUniverse/fireemblem6j/blob/b0631906ac53a0765dc0862eb5e54ca86bcaa399/docs/NONMATCHING.md) also list workarounds. |
| FE8 US | [Portal data](https://progress.deco.mp/data/fireemblem8/us/?mode=all) at `9b69898` reports 856,212 of 858,300 code bytes, **99.76%**. | Both [opening map descriptors](https://github.com/FireEmblemUniverse/fireemblem8u/tree/9b69898c1e27fa9e17283372aeb46b6bd160ee17/graphics/map/layout) give 15 × 10. Layouts, deployment lists and events are distinct inputs. |
| FE9 US | [Round 38 notes](https://github.com/Cenzo239/path-of-radiance-decomp/blob/8b3df88b2641a6d9fd6002927085c17f14fc673f/docs/MATCHING.md#round-38) and [ByteMatch report](https://bytematch.dev/Cenzo239/path-of-radiance-decomp?commit=b503cd7d2496) give 8,555 of 9,251 exact functions (**92.48%**) and 1,787,396 of 2,508,828 exact code bytes (**71.24%**). | The project reports a byte-identical executable. Large unmatched functions still matter. The hand-written README numbers are older. |
| FE11 US | [OpenDecomp report](https://opendecomp.com/Eebit/fe11-us/YFEE01/9667369a16ead02cc4764c7876dea3bb866bbc70) at `9667369` shows **12.13%** matched code and **0.34%** fully linked. | [Deployment](https://github.com/Eebit/fe11-us/blob/9667369a16ead02cc4764c7876dea3bb866bbc70/src/ov000/disposition.cpp) is already a useful area to study. |

Regional projects need separate baselines. [FE7 JP](https://progress.deco.mp/data/fireemblem7j/jp/?mode=all)
at `074a89f` reports 19.09% code. [FE7 Europe](https://github.com/chromirked/fe7eu-decomp/tree/7c0323de967c11b2231a302b645c8b22ba84c9fd)
targets the English, French and German `AE7X` release with a partial C reconstruction.
Keep language resources separate from IDs and validate that revision independently if
French becomes a priority. [FE8 JP](https://github.com/curiosity-led-me-here/fireemblem8j/tree/55164fc79e6e8150c029c19d9ea37980733ef27b)
reports a self-contained matching build and 8,650 of 8,680 matching C functions.
The [GBA portal](https://laqieer.github.io/fe-decomp-portal/) tracks multiple revisions.

### Other games screened

- The public projects found for [FE1](https://github.com/StanHash/fe1),
  [FE2](https://github.com/minirop/fe2), [FE3](https://github.com/minirop/fe3),
  [FE4](https://github.com/ulti-mage/FireEmblem4) and [FE5](https://github.com/ZaneAvernathy/FireEmblem5)
  are disassemblies of varying completeness. They can inform later importers.
- FE10 is the host. For FE12 through FE15 and Engage, this search found no comparably
  mature matching decompilation to rank. [3DS editing tools](https://github.com/thane98/paragon)
  and [static recompilation](https://github.com/Zelkin1/fe-awakening-recomp) answer different questions.
- The [Three Houses project](https://github.com/CMApex/fe3h-decomp/tree/3bb5e2719409528a3a6bb48572faaf34e52aae49)
  has early camera work. [Fortune's Weave](https://github.com/vexcited/fefw/tree/21ac365cc93454d6b6a45f32174ff2091171857f)
  tracks behavior verified in emulation. Neither provides a stronger opening reference.

## Test the recommendation before committing to a donor

The FE7 US tree has [prologue events](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/src/events/ch00.c),
[chapter 1 events and placements](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/src/events/ch01.c),
[terrain tables](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/src/data/terrains.c)
and [save logic](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/src/bmsave.c).
These provide separate references for the designer, the future importer and the test suite.

1. **Check the reference.** Use a user-supplied `AE7E` copy matching the [documented hash](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/README.md).
   [Lyn Hard Mode requires a cleared game](https://fireemblemwiki.org/wiki/Gameplay_modes).
   The [existing prologue input](https://github.com/7ucina/fireemblem7u/blob/cc25be0657bc83be7dff8c8c248967e068df0b65/tests/inputs/prologue.txt)
   exercises the tutorial. Obtain a separate Hard Mode baseline before claiming fidelity.
2. **Check objective semantics.** With original test data, standing on the gate, waiting
   or sending another unit must leave the map active. Only the designated leader's
   Seize action wins. End the next map on the last enemy's defeat. Test leader loss on both.
3. **Check persistence.** Save before Seize, reopen, finish, carry progression and inventory
   into the next chapter, suspend mid-turn and reload. Check that events fire once, turn
   state survives and the default FE10 profile is unchanged. The [v1 format](../formats/campaign.md)
   currently gives each chapter its own placements. It has no persistent roster contract.
4. **Check differences explicitly.** Record the reference inputs and expected state for
   movement costs, AI, combat and RNG, EXP and growth, dialogue order and inventory.
   The [current SDK](../../sdk/luau/fe10.d.luau) can observe and change some results.
   It cannot guarantee GBA rules. Keep differences visible until each is tested.
5. **Keep the project independent.** Use these repositories as references. No project-wide
   licence file was visible at the inspected FE6, FE7 US, FE8 US or FE11 roots. FE9
   [declares CC0 for its own work](https://github.com/Cenzo239/path-of-radiance-decomp#license)
   with separate terms for third-party code. Review provenance before any reuse. Keep
   donor assets, scripts, extracted data, ROMs and saves out of this repository.

**Local evidence** — On macOS ARM64 at `3545d0b`, a temporary copy of the original
[River Post project](../../sdk/campaigns/river-post/) with two uniform 15 × 10 grids,
three and eight synthetic placements, and `reach` then `rout` passed
`fe10_campaign_check --fe10-limits`. Separate probes for `seize`, `defeat_boss`, a
`turn` trigger and a `reinforcements` field were each rejected, as expected from the
[reader](../../port/campaign/campaign.cpp). This checks source representation only.
No donor assets were used. No campaign was run in FE10.
