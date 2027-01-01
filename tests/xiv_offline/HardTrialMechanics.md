# ARR Hard trial mechanics

These duties use their existing encounters, rewards, enrage deadlines and reset logic. The HardTrial object belongs to one active encounter. Death or reset drops pending work and clears its statuses, markers and navigation hints. Companion positioning uses the same danger regions and cast objects as the rest of the offline party system.

| Duty | Mechanics and companion behavior |
|---|---|
| Bowl of Embers | Sear and Radiant Plume use native damage actions. Alternating perimeter and inner rings give way to a mixed pattern with an opening near Ifrit. Each circle has its own cast. |
| Navel | Three Geocrush jumps lead to the heart. Rock Throw marks a player before Granite Gaol forms. Native Bomb Boulders appear in a ring before the heart and alternate rows and rings after Earthen Fury. |
| Howling Eye | Razor plumes and Friction wear down the four pillar positions. Mistral Song checks the segment from Garuda to each player. Companions seek surviving cover. Great Whirlwind and a shrinking safe eye apply pressure later. |
| Thornmarch | Both phases have role-specific attacks, a delayed Pom Cure, a timed guard damage buff and forced target selection. Companions can tank different linked guards. |
| Whorleater | Damage on either end reaches the head once. Physical ranged players should target the tail and spellcasters the head. Whorl reflection uses direct hit results. The deck sequence gives side warnings, displacement and a lane strike. Companions seek the safe side and can operate the converter beyond the usual regroup distance. |
| Striking Tree | Chaotic Strike assigns a rescuer. A nearby lightning hit releases the captive. Rolling Thunder links a pair through Causality. Completed combat actions cause backlash. Either member can collect three orbs for Surge Protection and release both. A companion runner seeks the nearest available orb. |
| Akh Afah Amphitheatre | Shiva changes weapons on one attack clock. Staff and sword gate different actions. Hailstorm snapshots the party, Icicle Impact leaves an escape sector, Permafrost extends movement, and Dreams of Ice increases damage. Companions seek the interior while the floor is slippery. |

## Cast and phase boundaries

- Mistral Song checks cover at cast completion. Chaotic Strike, Rolling Thunder, Dreams of Ice and Permafrost wait for their casts to finish. Interruptions cancel those effects. A short retry gives the boss another opportunity after a cancelled cast.
- Interrupting Radiant Plume, Weight of the Land or Hailstorm also cancels that attack's ground warnings. Titan snapshots up to three free players before Earthen Fury and five afterward. Each visible boulder owns its Burst cast and circular damage area.
- Pom Cure checks its original patient on completion. A dead patient receives no heal and another guard cannot inherit the cast. March applies once on completion and restores the original damage when it expires.
- Converter protection drops outstanding Body Slam, dive and tide warnings. Companions move across the deck at their own position along its length. Ramuh's orb runner is excluded from lightning rescue assignments.

## Heavensward timing reference

The local 3.3 Action rows supply cast lengths. For example, Radiant Plume has a 2.2 s setup and a 3 s ground warning, Weight of the Land has a 2 s setup and a 2.5 s impact, Aerial Blast takes 4 s, Judgment Bolt takes 3 s and Diamond Dust takes 9 s. Ground warnings start with their parent cast. The client data gives no boss rotation. The following references supply the order of events. Later wiki summaries are cross-checks and may describe other patches.

| Hard duty and reference | Timing used in the simulation | Remaining approximation |
|---|---|---|
| [Ifrit](https://www.ffxivinfo.com/trials/ifrit-hard) and [Ifrit strategy](https://ffxivguild.com/ffxiv-arr-ifrit-hard-mode-guide-strategy/) | Introduce plumes and a second Cyclone lane around 75%. Four nails at 50%. Start a new outer, inner and mixed plume cycle after Hellfire. Add the third Cyclone lane after Hellfire. | Ifrit and untargetable doubles cross the warned lanes in 1.5 s. The line emitters own the hits so the visible doubles cannot apply them a second time. The 900 ms offset and 3.6 s plume spacing are estimates. |
| [Titan](https://www.fflogs.com/reports/fhxY6G2nzMwLRCcg#fight=22) | Titan moves with the exposed heart. The two recorded heart kills precede Fury by 9.291 and 9.132 s. The first nine bombs cast at half-second intervals. The first post-heart rows cast at +30.4, +31.9 and +33.4 s. Tumult uses three hits before Fury and four afterward, about 1.15 s apart. | The exact bomb starting positions, 5.5 s gaol warning, 20% penalty strength and longer rotations are estimates. |
| [Garuda](https://www.gameskinny.com/tips/ffxiv-garuda-hard-mode-fight-guide/) and [pillar effects](https://consolegameswiki.com/wiki/The_Howling_Eye_%28Hard%29) | First cover check begins around 90%. One Aerial Blast at or below 50% after opening plumes. Only after completion does the storm eye start. | Each lost stone layer adds one twelfth of base potency to Aerial Blast. On slower pulls Garuda alternates a north Song and a center Shriek before Aerial Blast. The damage curve, storm timings and exact positions are estimates. |
| [Thornmarch](https://www.ffxivinfo.com/trials/thornmarch-hard) | Whiskerwall opens alone. Archer and caster, then axe, healer and knife, then bard arrive by 20, 50 and 90 seconds respectively. | Defeating all seven starts the summoning sequence early. At 150 s any survivors are counted and retired. The King summons seven fresh guards. The first Memento uses the survivor count. Damage scaling is estimated at half base potency per survivor and a lethal hit for four or more. A King retry clears the previous count. |
| [Leviathan](https://ffxiv.consolegameswiki.com/wiki/The_Whorleater_%28Hard%29) | Opening Body Slam from the west after 90% HP or a timeout. Subsequent cycles telegraph a dive before the slam. | The 25 s timeout, 3 s dive warning, 3.8 s slam warning and later cadence are estimates. The head crosses the warned lane in 1.6 s. The head and tail then surface on opposing sides before Body Slam. |
| [Ramuh](https://www.ffxivinfo.com/trials/ramuh-hard) and [lightning rescue](https://consolegameswiki.com/wiki/The_Striking_Tree_%28Hard%29) | Three Arbiters at 60%. Only a completed Judgment Bolt unlocks Rolling Thunder. Thunderspark and Thunderstorm can release Chaos. | The rescue fallback, orb schedule, link lifetime and 1.5 s delay are estimates. A possible later individual Arbiter is unconfirmed for 3.3. |
| [Shiva](https://www.gameskinny.com/tips/ffxiv-guide-shiva-primal-battle/) and [ice patterns](https://ffxiv.consolegameswiki.com/wiki/The_Akh_Afah_Amphitheatre_%28Hard%29) | Five early circles. Four soldiers at 60%, then Deep Freeze during Diamond Dust. Nine staggered circles and Permafrost follow the transition. Dreams of Ice starts before the rotating circles and stacks again after Permafrost, up to 16. | Circle spacing, freeze duration within the transition, weapon rotation and slide length are estimates. Shiva circles inward for 4 s before Diamond Dust. An [ice boulder](https://www.thonky.com/final-fantasy-xiv/duties/akh-afah-amphitheatre-hard) traps anyone crossing the wall after that cast, including a player sliding across it. |

The November 2016 index has Leviathan segments of 31-132 s, Titan segments of 57-246 s and Shiva segments of 96-115 s. Segments may include wipes or encounter splits. Party gear, damage and completion status are unknown. No HP or DPS multiplier has been fitted to these durations.

## Assumptions

The [November 2016 report](https://www.fflogs.com/reports/wQR8y24DmhndbGxZ) includes Titan, Leviathan and Shiva. The earlier review also used indexes from 2019-2021. The checks below use archived patch 3.3 NPC casts and HP observations for all nine Hard duties. Report-wide action lists and the 3.3 client identify actions, but they do not supply a frame-by-frame rotation. Timers, hit strength, orb locations, cover durability, slide length, target counts and pattern geometry are approximations. The movement paths use native movement packets, warps and the existing action casts. The exact client animation blends remain unverified. The lightning link uses paired statuses and a message. The tests do not establish native animation or visual parity.

## Prison and movement boundaries

Each party member can have one boulder. The eight independent supporting layouts use base 3103 and name 3218. A wall contact at 19 yalms anchors the boulder at 16 yalms for melee access. Each has 3,361 HP in the encounter definition. The captive cannot move or act. Destroying the matching boulder removes Deep Freeze, and the 15 s vulnerability can outlast the rescue. Position and vulnerability strength are estimates. If a captive dies, the server retires the boulder even if the actor still has HP. Boulders are priority targets, excluded from victory requirements and removed on reset or victory.

The third Thornmarch pull holds the last guard alive through the timer. All three groups continue into the King phase without a travel break, repositioning or a manual pull. The test requires seven live guards and an opening Memento. The test counts the surviving guards before the transition and expects 225 potency plus 112 per survivor.

The third Shiva pull places the player and a companion on the wall in the same update. The test checks two distinct priority targets, independent release and status cleanup. Movement checks sample actual actor positions during the casts and crossings. Two Ifrit groups can clear at full speed. The third keeps Ifrit alive after Hellfire until both doubles have crossed the middle and despawned.

## Hard trial helpers and Garuda transitions

The six duties with ground emitters register 65 invisible actors. Each cast keeps its own source ID. Ifrit's two Cyclone slots are helpers. His moving doubles are separate visible enemies. The route checks inspect spawn packets and verify that Great Whirlwind deals damage at its marker and excludes the arena center.

[Pull 30](https://www.fflogs.com/reports/9JngwZphTcq4Qb2F#fight=30) and [pull 18](https://www.fflogs.com/reports/qVAtZvJwa647CgXf#fight=18) show Garuda gaining HP from roughly 47.4 and 47.3 seconds after Aerial Blast. The first sister Downbursts follow at 55.2 and 54.0 seconds. A three-second heal interval suggests a link near +44.3 seconds. The green sister heals and the red sister increases damage. Either sister can receive either link. The initial red target favors a second tank when available.

At +91.1 seconds in pull 18 Chirada is at the center. Both surviving sisters start Shriek at +91.6 seconds. They depart after the impact. The later Eye summon uses a new pair. The [period guide](https://eu.finalfantasyxiv.com/lodestone/character/2056782/blog/169538) describes Great Whirlwind pushing victims away from the tornado. The eight-yalm radius comes from the action data. The ten-yalm displacement, tether strengths, sister approach delay and late repeats remain estimates.

## Titan Hard video comparison

The [February 2015 recording](https://www.youtube.com/watch?v=rDuM5QrDZFU) predates the 3.3 logs. It fills in a slower phase and shows the player status bar.

- [2:03](https://www.youtube.com/watch?v=rDuM5QrDZFU&t=123s) shows the second Geocrush warning. Weight begins near 2:47.8 and the player is trapped near 2:56.7. The script schedules these at +44.4 and +53.3 s. The exact mark time is inferred.
- [3:02](https://www.youtube.com/watch?v=rDuM5QrDZFU&t=182s) shows the gaol still present after lift-off. Fetters ends around the red Geocrush warning at 3:05. Players may also destroy the gaol before that point.
- [3:52](https://www.youtube.com/watch?v=rDuM5QrDZFU&t=232s) shows the heart shattering. A marked gaol appears about 1.5 s later and can be attacked during the transition. The bright Earthen Fury impact near 4:04 includes animation time. The 9.2 s delay to the action and 2.133 s to damage are separate.
- [6:02](https://www.youtube.com/watch?v=rDuM5QrDZFU&t=362s) shows Fetters and Damage Down starting together. The timer reads 59 s. At 6:11 Fetters ends with 50 s of Damage Down left. Leeches is visible near 6:39 and the penalty disappears before expiry.

## Thornmarch Hard

The [original encounter video](https://www.youtube.com/watch?v=fXrqygdoues&t=717s) shows the seven guards gathering before the King's arrival. They remain in formation during his opener. The simulation stages them for 18.5 seconds and releases them 8.2 seconds after the King appears. He is targetable during Memento. The guard count saved at the end of the first phase determines opening damage.

The [strategy guide](https://www.mmogah.com/news/ffxiv/final-fantasy-xiv-trail-strategy-thornmarch-hard) describes guard kill order and inherited abilities. Companions focus Pomburner, Furryfoot, Shaggysong, Tailturner, Woolywart, Whiskerwall and Ruffletuft. Tank assignments take precedence. Meteor, Holy and Moogle-Go-Round unlock for the King when their respective guards die.

The second Memento uses living guards and triggers at 65% HP. In [pull 24](https://www.fflogs.com/reports/8wGFx7nbvLkzyB9f#fight=24), [26](https://www.fflogs.com/reports/8wGFx7nbvLkzyB9f#fight=26), [28](https://www.fflogs.com/reports/8wGFx7nbvLkzyB9f#fight=28) and [76](https://www.fflogs.com/reports/1Dm7NFwaRX8Q6v9y#fight=76), the cast starts 0.19 to 0.55 seconds before the first recorded HP sample at or below that threshold. Cast times span 66 to 83 seconds into the phase.

Each complete Moogle Eye Shot burst in the archived pulls has one targeting action and four damaging casts, about 1.1 seconds apart. Mograin of Death warns four targets before firing. [The video at 13:34](https://www.youtube.com/watch?v=fXrqygdoues&t=814s) shows multiple crosshairs. The server uses lock-on 38, an estimated visual match. Check it in the client along with the summoning formation. The ten-yalm March range, inherited attack delays, formation positions and damage scaling remain estimates.

Use `XIV_ARR_HARD_TRIAL_TEST_ONLY=20011` to run the three Thornmarch party seeds in isolation.

## Additional patch 3.3 checks

- [Thornmarch, pull 26](https://www.fflogs.com/reports/8wGFx7nbvLkzyB9f#fight=26) shows Pom Cure and Provoke in the King phase. The caster now signals the selected patient or provoked player. Healing still depends on the original patient surviving until completion.
- [Leviathan, pull 206](https://www.fflogs.com/reports/4gtKXJZTcNhwa7yF#fight=206) and [pull 27](https://www.fflogs.com/reports/D9AbLCQ6qw2YHGMm#fight=27) show paired spouts 11.3 seconds after Dread Tide and about 33 seconds apart. The five-second pause on leaving converter protection is an estimate.
- [Ramuh, pull 14](https://www.fflogs.com/reports/4gtKXJZTcNhwa7yF#fight=14) shows two large and three small fields in the opening storms. The server selects distinct targets where available. Field positions and orb lifetime are estimates. Interrupting the parent cancels both sizes and prevents that cast from spawning orbs.
- [Shiva, pull 2](https://www.fflogs.com/reports/MmWhLwDNtv9aZr3K#fight=2) places Dreams of Ice, rotating Icicle Impact, staff and Permafrost at 13.3, 19.5, 32.1 and 65.5 seconds after Diamond Dust. Hailstorm before the transition cannot advance this clock.
- [Ravana, pull 33](https://www.fflogs.com/reports/37dMZBy1GPWcX84t#fight=33) and [pull 12](https://www.fflogs.com/reports/ApvV69dx8mzYbyr1#fight=12) show Pillars of Heaven around 19 seconds after Chandrahas. Surpanakha fires three times, then ten more starting 19 seconds after the first shot. The server uses the shorter observed recovery after Bloody Fuller. Knockback distance and later repeats remain estimates.
- [Bismarck, pull 50](https://www.fflogs.com/reports/37dMZBy1GPWcX84t#fight=50) and [pull 69](https://www.fflogs.com/reports/arCn7qvThH3Y12Jz#fight=69) show the first post-Breach Blast warnings at approximately 15.4, 44 and 51 seconds. The simulation still simplifies simultaneous multi-target warnings.

## Verification

The PRIMAL_ROUTE test interrupts Bloody Fuller and checks its retry, the follow-up timings, both volleys and the Sanuwa phase. It uses a protected player to isolate the rotation from party damage.

Run the Release runner with one selector at a time in the isolated lab.

- `XIV_TITAN_HARD_TEST_ONLY=1` runs seeds 20005, 20105 and 20205. The second pull holds the phase through Rock Throw and checks that Geocrush frees the captive at the warning. The third triggers Geocrush during a Burst cast, breaks the heart during the next pending Rock Throw and holds Titan through the second post-heart bomb set. It checks cancellation, row spacing, cast origins, separate boulder actors, the late ring, Weight count, the delay before imprisonment and cleansable Damage Down. Companions consider Burst in the last 2.2 s of each fuse so earlier explosions leave a path through later rows. `XIV_PRIMAL_ROUTE_TEST_ONLY=1` also covers all three platform breaks, heart failure, retry and completion.
- `XIV_PRIMAL_PAIR_TEST_ONLY=1` runs the three Ifrit and three Garuda Hard pulls in isolation. The third pulls check the Hellfire jump, staggered Cyclone lanes, the visible landing and a full repeat through the next charge. Garuda checks include pillar cover, the south return before Slipstream, sister links, overlapping wind fields, four late plume pairs and the Eye. Run `python -B tests/xiv_offline/testEnemySkills.py` to check animation impact delays.
- `XIV_ARR_HARD_TRIAL_TEST_ONLY=1` runs each of seven duties with three seeds. The two Thornmarch encounters account for 24 pulls. Checks include actual combat events across the seeds, tank engagement, linked HP, companion rescue, orb collection, status cleanup and completion. The suite checks the timing of post-ultimate mechanics, freeze application and cleanup, a second Cyclone lane, groups of five early icicles, a complete late sequence and nine simultaneous bomb warnings. A controlled hit verifies that Shock Strike leaves Chaos intact and Thunderspark breaks it. The third seed interrupts the first plume pattern, Thunderstorm, Chaotic Strike and Permafrost in their respective duties. All five Thunderstorm fields must cancel. Chaotic Strike and Permafrost must resolve on a later cast. The third King pull holds one guard at 1 HP until Pom Cure and checks the exact HP increase before releasing the guard. A fast clear can skip a later mechanic.
- `XIV_ACTION_TEST_ONLY=1` exercises the attack profiles and checks reflected-hit packets for both parts and five player actions, with territory 359 as the control.
- `XIV_SERVER_PATH_TEST_ONLY=1` covers duty objectives, waves, resets, exits and the floor and music transitions during Titan's jumps.

For the next client pass, check that the Cyclone doubles match their warning lines, Garuda faces the pillars, Leviathan crosses the marked lane, and Shiva's spiral starts at the center and proceeds around the rim. Check that ice boulders are visible and selectable and that controls return on rescue. Confirm the King and seven guards appear together without a new pull. Server positions and combat assertions alone cannot verify client rendering.
