# Mothlight

**West or C** switches between **Lantern Gardens** and **Night Flight** on the title screen. Up and Down change difficulty. Press South or Space to play. Both modes have separate records and medals, and winning either one opens Remix.

## Night Flight

Wake every flower before time runs out. Start at Silk Orchard and fly through Wildfire Fen, Amber Vale and Dawn Chorus. Each pond gets a fresh clock. Arcade gives you one minute per pond.

![The closing line catches two flowers at Silk Orchard](../../art/moth/screenshot-4.png)

| Action | Controller | Keyboard |
|---|---|---|
| Fly | Left stick or D-pad | Arrows |
| Draw silk | Hold South | Hold Space |
| Close the loop | Release South | Release Space |
| Dash and shield | East | X |
| Pause | Start | Enter |

**Try the pair at the upper left.** Fly above the two flowers. Hold the draw button, fly around both blooms, then release when both turn mint. The dotted line previews the last side of the loop. It counts against the silk meter, so you can save thread by moving back toward your starting point. If you run out, the loop closes automatically. Release before drawing again.

Each new flower earns 100 points. Each additional flower in the same loop pays a 75-point bonus. A two-flower loop pays 275. A successful bloom refreshes your dash. You earn ten points per remaining second when a pond is complete.

| Amber Vale | Dawn Chorus |
|---|---|
| ![Flying under the autumn canopy](../../art/moth/screenshot-5.png) | ![Returning to a flower at sunrise](../../art/moth/screenshot-6.png) |

**Trap a spider** in your loop to immobilize it for 3½ seconds, earn 60 points and double the silk available for your next loop. A gold ring appears around a spider inside your thread. Contact with an active spider breaks the thread and costs four seconds. Dash through it to stay safe.

## Lantern Gardens

**Light every flower by connecting it to the red root.** Your moth marks the selected tile. Turning a tile rotates all its branches together. Two neighbors connect only when their branches point toward each other.

Use Up or Down on the title screen to choose difficulty. Left and Right select a garden you have unlocked. Press the bottom face button or Space to begin.

| Wildfire Fen | Dawn Chorus |
|---|---|
| ![Gold branches on a five by five board](../../art/moth/screenshot-2.png) | ![The last seven by seven garden](../../art/moth/screenshot-3.png) |

| Action | Controller | Keyboard |
|---|---|---|
| Move the moth | D-pad | Arrows |
| Turn a tile | Bottom face button | Space |
| Undo the last turn | Tap right face button | Tap X |
| Find a tile to work on | Hold right face button | Hold X |
| Pause | Start | Enter |

### Try a corner first

Tap a direction to move one tile, or hold it to cross the board. A corner has only two neighbors. If it has two branches, turn them both toward the board. Then turn the adjacent tiles until their branches meet. Follow the glowing path out from the red root and work on the first dark flower along it.

Hold the hint button until the moth lands on a tile that differs from the generated solution. Keep holding to see how many turns it needs. The tile stays put until you turn it. Any layout that lights every flower wins. **Par** is a turn target, with no time limit. Finish at or below par without hints to earn a permanent perfect mark and 150 bonus points.

### Grow a chain

Try building a branch while it’s still dark. Turn its last connecting tile to wake several flowers at once. A second moth flies over to the garden name when you set a new chain of two or more.

Your **chain** is the biggest increase over your previous best lit count in a single turn. Raising the garden record from 5 to 9 lights gives you a chain of 4. At the end of the garden your best chain pays 10 points per flower after the first, so that chain earns 30 points. Undoing a turn or reconnecting the same flowers won’t earn extra points.

### Across the lake

From Honeybank to Dawn Chorus, each garden has its own wildflowers and moth colors. There are 12 gardens per difficulty. Easy begins at 3 × 3, Arcade at 4 × 4 and Expert at 6 × 6. Cleared gardens unlock the next starting point. Finish the last garden to unlock Remix. Tiles marked **CCW** turn counterclockwise there.

[Puzzles](../moth.c) · [Flight and loops](silk.h) · [Pond shader](pond.fs) · [All games](../../README.md)
