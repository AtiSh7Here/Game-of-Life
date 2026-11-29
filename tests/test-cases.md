# Test Plan

Run each test from a clean program start unless the test says otherwise. The program starts with:
- A fixed world of 120 rows × 160 columns (19,200 cells)
- A random world of about 30% density (roughly 5,760 living cells; the exact number differs every run)
- State RUNNING, speed 5.0 generations per second, theme Turquoise

## Notes before testing
- Press `SPACE` to pause before drawing or stepping. Pressing `C` also pauses.
- Draw cells with the left mouse button; erase with the right button.
- Rows and columns are counted from the top-left corner of the world. Use the middle mouse button to drag the camera and the mouse wheel to zoom when you need to see an edge or corner.
- Patterns below are written as `X` (living) and `.` (dead).
- The key for increasing cell size is `=` (the code uses the `=` key; on many keyboards `+` needs Shift).

| Test | Action / input | Expected result | Pass condition |
|---|---|---|---|
| T1 | Launch the program | Window opens; a random world is visible; HUD shows RUNNING, SPEED 5.0 and THEME Turquoise | Generation counter increases over time |
| T2 | Press `SPACE`, then `R` | World is re-randomised; generation resets to 0; state stays PAUSED | LIVING CELLS is roughly 5,760 (within about 10%) |
| T3 | Press `SPACE` twice, watching the generation counter | First press pauses, second press resumes | Counter stops while PAUSED and increases while RUNNING |
| T4 | Press `C` | Grid is cleared and paused | LIVING 0, DEAD 19,200, GENERATION 0, PAUSED; no cells visible |
| T5 | Press `C`, draw one cell, press `N` | Single cell dies (underpopulation) | LIVING changes from 1 to 0; GENERATION is 1 |
| T6 | Press `C`, draw an L-shape (`XX` / `X.`), press `N` twice | Dead cell with exactly 3 neighbours is born, forming a 2 × 2 block, which then stays | LIVING changes from 3 to 4 after the first step and stays 4 |
| T7 | Press `C`, draw a 2 × 2 block, press `N` five times | Block does not change | LIVING stays 4; GENERATION is 5 |
| T8 | Press `C`, draw three cells in a row, press `N` twice | Row turns into a column, then back into a row | LIVING stays 3; original shape returns after 2 steps |
| T9 | Press `C`, draw a glider (`.X.` / `..X` / `XXX`) away from the edges, press `N` four times | Same shape appears shifted one cell down and one cell right | LIVING stays 5; shape matches after 4 steps |
| T10 | Press `C`, draw a 2 × 2 block in the top-left corner (rows 0–1, columns 0–1), press `N` three times | Block does not change | LIVING stays 4 |
| T11 | Press `C`, draw three cells in the top row (row 0, columns 0–2), press `N` twice | Dead border behaviour: pattern does not wrap or oscillate | LIVING is 3, then 2, then 0 |
| T12 | Press `C`, draw any cell, press `N` three times | Each press advances exactly one generation | GENERATION is 3 |
| T13 | Press `UP` 30 times, then `DOWN` 40 times | Speed is limited to a range | HUD shows 30.0 at the top limit and 1.0 at the bottom limit |
| T14 | Press `]` 15 times, then `R`; then press `[` 25 times, then `R` | Density is limited to a range | At the upper limit LIVING is about 18,240; at the lower limit about 960 (each within about 10%) |
| T15 | Press `C`; left-click three different cells; left-click one of them again; right-click one cell; click outside the world | Cells are created and erased; clicks outside the grid are ignored | LIVING goes 3, stays 3, then becomes 2 |
| T16 | Pause; drag with the middle mouse button; scroll the wheel in and out fully | View moves and zooms; zoom stops at its limits | GENERATION and LIVING CELLS do not change |
| T17 | Pause; press `-` many times, then `=` several times | Cell size shrinks to a minimum, then grows | World stops shrinking at the minimum; GENERATION and LIVING CELLS do not change |
| T18 | Press `M` four times | Theme cycles Turquoise, Purple, Green, Amber and back to Turquoise | HUD theme name matches the colours; counts do not change |
| T19 | Press `H` twice | Controls panel is hidden, then shown again | Bottom hint line stays visible in both states |
| T20 | Press `F` twice | Display toggles between fullscreen and windowed | Panels stay inside the window; simulation state is unchanged |
| T21 | After running T2, T4, T5 and T15, check the HUD each time | Counts stay consistent | LIVING + DEAD = 19,200 every time |
| T22 | Press `ESC` | Program closes | Window closes without an error |

## Results recording

**These results are logical estimates, not recorded runs.** Each one was worked out by hand from Conway's rules and from reading `simulation.h`, `rendering.h` and `main.cpp`. The program was not executed to produce them. "Pass" here means "expected to pass"; "Uncertain" means the result depends on behaviour that cannot be confirmed from the code alone. Replace the estimates with real observations after running the program.

| Test | Date run | Actual result (estimated) | Pass/Fail (estimated) |
|---|---|---|---|
| T1 | Not run | Window opens with a random world; HUD shows RUNNING, SPEED 5.0, THEME Turquoise; generation climbs by about 5 per second. | Pass |
| T2 | Not run | Paused at GENERATION 0; LIVING CELLS about 5,760 (likely 5,500–6,000); DEAD CELLS = 19,200 minus living. | Pass |
| T3 | Not run | First press pauses and the counter freezes; second press resumes and it counts up again. | Pass |
| T4 | Not run | LIVING 0, DEAD 19,200, GENERATION 0, PAUSED; screen shows an empty grid. | Pass |
| T5 | Not run | A lone cell has 0 neighbours and dies: LIVING 1 → 0; GENERATION 1. | Pass |
| T6 | Not run | LIVING 3 → 4 (the empty corner cell has exactly 3 neighbours and is born), then stays 4 as a 2 × 2 block. | Pass |
| T7 | Not run | Each block cell has 3 neighbours and survives; no empty cell has 3 neighbours. LIVING stays 4; GENERATION 5. | Pass |
| T8 | Not run | Row becomes a column after step 1 and a row again after step 2. LIVING stays 3; GENERATION 2. | Pass |
| T9 | Not run | After 4 steps the same glider shape appears one cell down and one cell right. LIVING stays 5; GENERATION 4. | Pass |
| T10 | Not run | Each corner-block cell has exactly 3 neighbours, so the block survives. LIVING stays 4. | Pass |
| T11 | Not run | Centre cell survives; end cells die; one cell below the centre is born. LIVING 3 → 2 → 0 (no wrap-around). | Pass |
| T12 | Not run | Each N press adds exactly 1: GENERATION 3. The cell dies at generation 1, so LIVING is 0 afterwards. | Pass |
| T13 | Not run | Speed reaches 30.0 after 25 presses of UP and stays there; DOWN reaches 1.0 after 29 presses and stays there. | Pass |
| T14 | Not run | Density reaches 0.95 after 13 presses of `]`, then stays; LIVING about 18,240 (likely 18,150–18,330). At 0.05, LIVING about 960 (likely 870–1,050). | Pass |
| T15 | Not run | LIVING goes 3, stays 3 (re-clicking the same cell adds nothing), then 2 after the right-click. Clicks outside the world do nothing. | Pass |
| T16 | Not run | View moves and zooms smoothly; zoom stops at its limits. GENERATION and LIVING CELLS unchanged. | Pass |
| T17 | Not run | World shrinks until cell size 5 and then stops; `=` grows it again. Each change re-centres the camera. Counts unchanged. | Pass |
| T18 | Not run | Turquoise → Purple → Green → Amber → Turquoise; HUD name and cell colours match. Counts unchanged. | Pass |
| T19 | Not run | Controls panel disappears and reappears; the bottom hint line stays visible both times. | Pass |
| T20 | Not run | Display should toggle, but the view and panels may be off-centre for a moment if the window size is not updated straight after the toggle. Needs checking on the real program. | Uncertain |
| T21 | Not run | LIVING + DEAD equals 19,200 after R, C, N and mouse edits, because DEAD is always computed as 19,200 minus LIVING. | Pass |
| T22 | Not run | Window closes cleanly when ESC is pressed. | Pass |

## Estimation notes
- **Random-start tests (T1, T2, T14):** living counts follow a binomial distribution. At 30% density the expected count is 5,760 with a standard deviation of about 63; at 95% it is 18,240 and at 5% it is 960, each with a standard deviation of about 30. The ranges above cover roughly three to four standard deviations.
- **Rule tests (T5–T12):** these depend only on the neighbour counts and Conway's rules, so the estimates are exact. The code applies the rules to the current grid and writes into a second grid, so already-updated cells cannot change a neighbour count.
- **Limit tests (T13, T14, T17):** the clamps for speed (1–30), density (0.05–0.95) and cell size (minimum 5) are in `handleKeyboard()` and run every frame. The press counts assume the starting values of 5.0 and 0.30.
- **T20:** `updateScreenSize()` is called straight after `ToggleFullscreen()`. If raylib has not yet applied the new window size at that moment, the camera offset will use the old size. This is the one result that could differ from the estimate.
- **Known limitation, not tested:** a fast mouse stroke can skip cells because only the cell under the cursor is set each frame.
