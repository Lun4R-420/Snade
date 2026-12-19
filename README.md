# Snade

My own snake game in C with SDL2.

The snake is a linked list that works like a queue: the tail is at the front and the head at the back, so every move adds a new head and removes the tail. When it eats an apple the tail just stays, so it grows by one. There's also a grid array that marks which cells the snake is on, so checking if it hit itself or finding a free spot for the apple is a single lookup instead of walking the whole list.

Stuff I had to figure out along the way:
- the snake moves on a timer (every 240 ms) and the arrow keys only change the direction, so it doesn't move faster when you spam keys
- you can't turn straight back into yourself, even if you press two keys really fast between moves
- the screen gets cleared every frame, so I never have to erase anything, I just redraw from the current state
- restarting frees the whole snake and clears the grid so nothing from the last game is left over

Controls: arrow keys to move, R to restart.

Build and run (on linux / wsl):

```
gcc -g -Wall main.c -o snade $(sdl2-config --cflags --libs)
./snade
```
