Recreation of Pixel Dungeon for PSP-1000 (of course, it requires custom firmware) in C using the PSPDEV SDK. (Check out the original one: https://github.com/watabou/pixel-dungeon)

Update: Since I'm seeing a huge number of downloads (which really impresses and shocks me), I'm gonna create a draft release for every commit from now on. Sorry for not giving it attention before.

Since I've seen a somewhat similar project for PS Vita, I'm making mine public too. It's not finished yet, and there is a lot of broken or sloppy stuff that I'm going to rewrite over time. I've been working on it as a hobby since July 2026, in my free time, and I don't have any big ambitions for it - I'm just having fun coding this bullshit.

In its current state, you can fully go through all dungeon floors and get the Amulet of Yendor at the end.

It will be easier to list the major stuff I haven't done yet:

1. There is no save system at all.
2. There is no sound at all.
3. There is no interaction with NPCs yet (quests, shops, etc.).
4. Improved mob AI + added respawning. Some features are still missing (especially regarding bosses).
5. Not all particles and graphical interfaces have been ported yet.
6. Not all items are functional yet (most of them are already done).
7. Improved item spawning. Items don't have enchantments, etc.
8. I hate my primitive renderer... So, i think that it's gonna be redone fully...
... Maybe I forgot to mention something important, whatever...

One more thing to know - right now, ALL game resources are loaded when the game starts, so on real hardware it takes around 30 seconds. (IT'S TEMPORARY, I'LL REDO IT WHEN I'M IN THE MOOD FOR IT)

If, for some reason, you want to compile it yourself, you will need the PSPDEV SDK. (You might want to check out this guide: https://pspdev.github.io/)

This creation is distributed under the GNU General Public License v3.0. (The game's assets are under this license too.)

Controls:

On the start screen, just tap the Start button to begin (I know, very logical).

Then use □, ✕, ○, or △ to choose a hero, in the order shown on screen (It's temporary, I'll redo it after adding the save system).

Movement is controlled with the D-pad everywhere.

✕ - attack a KNOWN target.
□ - quick slot.
○ - search.
△ - wait when tapped / rest after holding.

L - map zoom.
R - targeting.

SELECT - inventory.
START - info.

In inventory:
✕ - equip/unequip, set quick slot. (✕ + R/L to equip rings in different slots)
□ - consume.
○ - enter targeting mode for throwing/zapping.
△ - drop.
L, R - switch between inventory pages.
START - item description.

In targeting mode:
R - exit targeting mode.
○ - exit targeting mode (return to inventory).
□ - zap with wand.
✕ - throw.

Special thanks to my svåger for giving me his old PSP a year ago. Without it, this project wouldn't exist!

Contact info of the project, in case if u wanna write me: [vlad.pspixeldungeon@gmail.com](mailto:vlad.pspixeldungeon@gmail.com)