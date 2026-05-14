# Penguin Deep Dive

Final Submission

## Controls

- **START** - Start Game / Return to Start
- **D-Pad** - Move Walter (Up, Down, Left, Right)
- **SELECT** - View Instructions (Start Screen only)
- **B** - Freeze the screen (Paused) and resume

## How to Play

1. Press **START** on the main menu to begin the dive.
2. Use the **D-Pad** to navigate Walter through the water. When you aren't pressing any buttons you will begin to float.
3. Avoid the **Jellyfish, Fish, and Walter**; colliding with one will send you to the Lose Screen.
4. Press **B** at any time to be taken to the pause screen
5. Press **SELECT** on the Start Screen if you need to review the controls.
6. Every 3 coins collected **Walter** comes zooming across trying to catch you.
7. You have 12 seconds to complete the game, but collect airtanks to add 6 seconds.

## Winning & Losing

- **Win:** Collect all 10 coins and return them to the bottom treasure chest
- **Lose:** If you touch any enemy or run out of air

## New from last time

- **Parallax Background** on the instructions screen
- **Air** you have more time to collect coins, and airtanks give you more time (2 seconds to 6)
- **Analog Sound** where collecting airtanks and every 3 coins will make a sound
- **Cheat** where when you click **Left Shoulder** you get unlimited air
- **Pink Screen** no longer any pink between transitions

## Known Issues

- **Hitbox Precision**: Because Walter is a wide 32x16 sprite, his "nose" and "tail" are part of the collision box.
- **Start Song**: Sometimes the song on the start screen will stop or sometimes it will play static noise.
