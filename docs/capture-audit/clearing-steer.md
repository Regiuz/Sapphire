# Clearing Steer | Battleleve packet audit

The most useful regression case is **a retry followed by a +4 start, an escort, and an accepted return warp**. The first client command for leve 628 is retry. The capture ends near the levemete after the warp. It contains neither the first acceptance nor reward collection.

Source is `levequest_clearing_steer_CENSORED.xml`, recorded 15 November 2018. All 3,353 game packets have matching declared and decoded lengths. The recording spans 175.639 seconds. Its XML version field describes the capture format. The 4.x attribution comes from the supplied context. The exact client patch is unverified.

[Selected packet trace](clearing-steer.csv) uses zero-based XML order, seconds from the first `SystemMsTime`, and body offsets after the 32-byte envelope. Words are little-endian. The trace omits unrelated traffic and ignores unused argument slots, censored identifiers and noisy padding. Packet timings include batching.

The comparisons use Sapphire at `fa79c755` plus the local ARR quest additions, the 3.3 English sheets and client event scripts, and the earlier [3.3 capture audit](../capture-audit.md). A second pass over the 3.3 XML directory found no BattleLeve director in the sampled init, update, variables, notices or event logs. The protocol changes below are candidates for 3.3 client tests. Keep the existing 3.3 IPC numbers.

## Implementation and verification

The comparison below describes the pre-change server. The offline implementation now separates the director handle from the leve ID, stages actors until the ready reply, anchors the timer to the original start epoch and sends individual journal entries between login snapshots. A successful leve stays in the journal until redemption. Scene 2 can return the player to the local levemete. The server holds the event and director through the warp and releases both on decline or timeout.

Clearing Steer is available after Leves of Costa del Sol. The Transporter, Tail in Tow and The Law Won also use Guide. Target the friendly NPC and use `/beckon` within 20 yalms. Each accepted Beckon sends it toward the player's position at that moment. Protect it through the ambushes and keep it alive for five seconds at the destination.

[QuestTests.cpp](../../tests/xiv_offline/QuestTests.cpp) exercises staged spawns, journal encoding, duplicate ready signals, cancellation, retry, the first movement, checkpoint waves, regional quest completion, accepted and declined returns, timeout and single redemption. The checkpoint tests reposition actors after the first movement. They do not validate a continuous run over the terrain or client rendering.

### Remaining checks on a 3.3 client

- Check the title, timer, progress display and map markers after start, another ready signal and a difficulty reduction. The offline server reuses the observed handle `0x80010002` for one active leve. The retail allocation rule remains unknown.
- Compare +0 and +4 active and completed entries. The current wire conversion sends difficulty in bits 3–5. It leaves the extra bits in the captured clear value `0x6C` unresolved. Save data keeps the existing internal representation.
- Walk each route. The route and wave configuration uses 3.3 level rows and BattleLeve entries. The precise checkpoint radii, progress formula, placement of attackers, separation limit and regional landing offsets are estimates. The capture establishes the Costa del Sol landing position.
- Check the native reward screen. Clearing Steer uses provisional base rewards of 5,928 EXP and 360 gil before offline multipliers. Longarm gets separate wanted-target messages. The capture ends before payout and does not establish a bounty bonus.
- Identify the two director-associated objects and the calf's `0x020D` messages before adding them to the 3.3 exchange.

## P0. Verify the director identity and opening exchange

| Packet | 4.x observation | Sapphire difference |
|---|---|---|
| 15–17 | Command `0x323(628)`, allowance, slot 6 update | Retry command matches. Sapphire publishes the entire journal before sending the allowance. |
| 73–74 | `0x324(628, 4)`, then `0x2BF(2, 628)` | Start arguments match. Keep journal configuration separate from starting the attempt. |
| 78–83 | Self control `0x64(0x80010002, 628)`, slot, level warning, revised slot, director-associated object | Sapphire would send `0x64(0x80010274, 628)` and publishes its active journal before init. |
| 84–87 | Client `0x321`, self control `0x6B(4167322)`, notice 0 with **four** arguments `[1, 1, 1542284488, 1200]` | Sapphire waits for the acknowledgement, then sends variables, two generic updates and notice 0 with `[1, 0]`. |
| 88–91 | Variables, log 1357 with leve 628, self control `0x6D(0x80010002, 2, 1200, 1542284488)`, then `0x68(4)` | Sapphire uses update orders `0x80000000` and `0x40000004` without the start epoch. |
| 92–96 | Wanted-target announcement, repeated variables, calf and Longarm spawn | Sapphire pushes its whole enemy group immediately after init, before the client acknowledgement. |

**Identity.** The same director ID appears in the init, variables, NPCs, emote events, log messages, result, scene return and clear. The low word 2 differs from leve 628, journal slot 6, rule 9 and the low word of BattleLeve 65726. One sample cannot tell us whether 2 is constant or allocated per attempt. [Director.cpp](../../src/world/Event/Director.cpp) currently constructs the ID from the same content ID passed as context. [QuestTests.cpp](../../tests/xiv_offline/QuestTests.cpp) hardcodes that assumption for Bentbranch. Separate the two fields in a leve-specific test fixture and verify a second attempt before changing the allocator.

**Timing.** The epoch equals the start packet's UTC second. 1,200 seconds matches the 3.3 time limit of 20 minutes. The two values appear in reverse order in the timer control. The local 3.3 `game_script/leve/LeveDirector.luab` start handler reads arguments 1 and 2, calls `LeveStart` and branches for animation and help. This supports checking the first two arguments independently. It leaves the 3.3 requirement for arguments 3 and 4 open. The timer control deserves a separate test. [EventMgr.cpp](../../src/world/Manager/EventMgr.cpp) already selects Notice4 for four arguments.

**Side controls.** `0x6B` first carries the calf's spawn range 4167322. On the first accepted beckon, packets 362–363 send `0x6C(4167322)` and `0x6B(4167336)`, the far endpoint. A marker switch is plausible. The single `0x68(4)` matches the difficulty value. Verify both visually. All 31 command `0x328` requests here target `0x0003xxxx` handlers like the earlier gathering traffic. None targets this director. Keep the `0x321` ready signal distinct.

## P0. Separate the saved journal state from its network representation

Four server `0x01C6` bodies fit a slot byte, three padding bytes, a ten-byte entry at offset 4 and trailing alignment. This matches the size of [LeveEntry](../../src/world/Quest/LeveJournal.h). Offsets below refer to the full 16-byte body.

| Packet | Stage | +0 slot | +4 ID | +6 seq | +8 u16 | +10 u16 | +12 byte |
|---|---|---|---|---|---|---|---|
| 17 | Retry | 6 | 628 | 1 | 0 | 0xCDCC | 0 |
| 79 | Init | 6 | 628 | 1 | 0 | 0xCDCC | 21 |
| 81 | After level warning | 6 | 628 | 1 | 0x20 | 0xCDCC | 21 |
| 3083 | Clear | 6 | 628 | 255 | 0x6C | 0xCDCC | 21 |

[BattleLeve.cpp](../../src/world/Quest/BattleLeve.cpp) writes internal Active = 2 to the wire, packs difficulty in bits 0–2, and fills clearClass at completion for parent trials. This trace keeps sequence 1 while active and sets byte 12 at start. The +4 run is consistent with `4 << 3` in the active update. The clear value differs again. These four rows cannot establish the bitfield, seed semantics, failure sequence, or whether byte 12 is always class.

The retry response contains UTC refresh boundary 1542283200 (12:00 UTC) and balance byte 98. There is no preceding balance to measure the cost. There is no second allowance packet at start or clear. Test the existing 3.3 single-slot opcode `Guildleve` separately from the full login snapshot. Keep persistence unchanged while comparing +0, +1 and +4 at the same level. Do not copy padding from the capture.

## P1. Implement the Guide rule as an escort

The 3.3 chain is `Leve[628] → BattleLeve[65726] → BattleLeveRule[9] → BattleLeveGuide`. This is a level 30 leve in Eastern La Noscea. [battleLeves.json](../../data/battleLeves.json) omits 628 and implements **The Transporter (573), Tail in Tow (580) and The Law Won (588)** as kill counts. All three use rule 9 in 3.3. **Too Close to Home (546)** uses rule 3, Pursuit. Its kill counter must stay separate.

- The 3.3 Guide script selects an event item when entry 1 has a drop item. Otherwise it registers the guide emote. `LeveSystemDefine` gives emote 8, initial and guide ranges 20, guide distance 2, and a five-second completion wait. `Emote[8]` is Beckon.
- There are 17 ordinary emote commands and 13 distinct start-emote events for the calf. Each of those 13 has an event push and pop. Ten produced log 1821 (movement started) and three produced 1823 (already moving). Route the director event through [ScriptMgr.cpp](../../src/world/Script/ScriptMgr.cpp) to the live attempt. Validate owner, active director, target entity, range and movement state. Processing both paths would double-count. Two talk requests received separate replies without moving the calf.
- The generic 60-yalm abandonment check would interrupt this route. Relative to the 3.3 start marker 4167320, the first client position beyond 60 is 60.99 at 49.522 seconds, and the maximum before success is 189.68. Check the escort route and the calf's proximity separately from the initial start radius.
- The director sends 26 variable packets. Byte 6 stays `0x50` (AH = 5). Byte 7 (B) tracks percentage, including intermediate updates. The 3.3 Guide script reads AH as target sequence and B as distance rate, and clamps reached points to `[0, AH - 1]` using sequence minus two. [BattleLeve.cpp](../../src/world/Quest/BattleLeve.cpp) currently puts defeated count in AH and uses sequences 1 and 2 for hunt progress.

| Time | Sequence | B | Activity |
|---|---|---|---|
| 8.830 s | 1 | 0 | Initialization |
| 19.280 s | 2 | 0 | Before first accepted beckon |
| 44.256 s | 3 | 22 | Two enemies announced |
| 69.445 s | 4 | 41 | Two enemies announced |
| 99.427 s | 5 | 63 | One enemy announced |
| 119.747 s | 6 | 80 | One enemy announced |
| 154.589 s | 6 | 100 | Safe arrival |
| 159.736 s | 254 | 100 | Completion scene already sent |

The four checkpoint logs (1824) agree with B exactly. Log 1369 announces the enemies. The observed wave sizes of 2, 2, 1 and 1 agree with the 3.3 entry counts for the four ambush stages. The observed percentages are samples during movement. Use map ranges and per-rule data to test triggers before making them fixed thresholds.

| Actor | 3.3 base / name | 3.3 level | Captured level / HP |
|---|---|---|---|
| Buffalo calf | 857 / 1061 | 24 | 28 / 373 |
| Bloodshore eyesore | 312 / 1069 | 28 | 32 / 1,003 |
| Wind sprite | 133 / 115 | 27 | 31 / 912 |
| Void mine | 327 / 1073 | 27 | 31 / 912 |
| Longarm | 850 / 1053 | Outside the four regular entries | 34 / 1,896 |

All four regular levels match the 3.3 per-entry level plus four. Sapphire already adds difficulty to individual levels when a target list is present. Keep captured HP as 4.x reference data. Longarm gets separate wanted-target messages 1826 and 1844. Count repeated spawns by entity ID. For example, packets 779 and 1075 both show entity `0x40001413`. The two director-associated object packets and six calf-related `0x020D` packets still need identification.

## P1. Preserve success through the return warp

1. Safe-arrival log 1833 at 154.585 s precedes the completed slot at 159.725 s by 5.140 s, consistent with the Guide wait. Packet 3084 is notice **1** with one argument **1**. This supports Sapphire's success result.
2. Event push 3086 has event byte 14 and flag byte 1. Scene 2 has flags `0x2001` and one argument, 1. Under 3.3 [EventDefs.h](../../src/world/Event/EventDefs.h) these flags mean NO_DEFAULT_CAMERA and HIDE_HOTBAR. Sapphire uses GameProgress (13), flag 0 and scene flags NONE. Event numbers may differ across versions. Test the flags and event type independently.
3. Packet 3149 returns scene 2 successfully with one answer, 1. The warp places the player at (453.79, 17.69, 470.45), about 3.6 yalms from 3.3 actor layout 3999029. Finish-loading command `0xC9` follows at 169.525 s. DirectorClear and event pop follow at 172.592 s. The trace establishes order, not a mandatory fixed delay.
4. Sapphire only offers the return for Bentbranch. Its callback calls `leave()` before requesting the warp to fixed coordinates. Other trial paths clear on update, and repeatables pay immediately and remove the slot. Keep success, travel and redemption independent. Test holding the director until warp completion with cleanup on decline, timeout, disconnect or failed warp. This run shows no reward conversation, so it cannot establish the payout protocol.

## Packet mapping for a 3.3 replay test

| 4.x direction and IPC | Candidate 3.3 IPC | Matching fields |
|---|---|---|
| C 0134 | 0191 Command | 32-byte command, leve ID, difficulty |
| S 0143 | 0143 OrderMySelf | Control in low 16 bits, arguments at +4 |
| S 0168 | 015A LeveAllowances | UTC seconds at +0, balance byte at +4 |
| S 01C6 | 01E5 Guildleve | Slot and entry, provisional |
| S 01CB / 01CA | 01EA Notice4 / 01E9 Notice2 | Handler, notice byte, count byte, arguments |
| S 01E1 | 0226 Director | Handler, sequence, flags, 12 variable bytes |
| S 01E6 / 01E7 | 0259 / 025A EventLogMessage2 / 4 | Handler, log ID, count byte, arguments at +12 |
| C 014C / 014B | 01C3 / 01C2 StartEmoteEvent / StartTalkEvent | Target, handler and event argument |
| S 01AB / 01AC | 01CC / 01CD PushEventState / PopEventState | Handler, type and event parameter |
| S 01A2 / C 0154 | 01C3 EventPlay2 / 01D7 ReturnEventScene2 | Scene 2, argument count and result |

Use the [3.3 server](../../src/common/Network/PacketDef/ServerIpcs.h) and [client](../../src/common/Network/PacketDef/ClientIpcs.h) definitions by direction. The same number can mean different things. Several messages have nonzero bytes around single-byte fields.

**Recommended test order.** First compare snapshots and single-slot updates, then replay init → acknowledgement → notice → variables → timer with independent director and leve IDs. Check the title, level, timer and objective in a 3.3 client. Next exercise the three existing Guide trials with the right escort actor, repeated beckons, movement and waypoint ambushes. Finally test travel acceptance and decline separately from reward claim. A second capture covering first acceptance, +0 difficulty, failure and retry, and actual redemption would resolve the largest remaining uncertainties.
