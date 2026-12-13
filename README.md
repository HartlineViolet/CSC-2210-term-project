# CSC 2210 term project

Everything should come ready to go from the zip file.

Instructions on how to compile from github:

This project uses a library called SDL 3, and requires that it be installed locally in a folder called "vendored". 

1. open the terminal in the main project directory
2. run "git clone https://github.com/libsdl-org/SDL.git vendored/SDL"
3. Right click on the CMake file and click "Reload CMake Project" (this will take a minute)
4. Click run (this will also take a minute)

How to play the game:

This game uses key binds to swap between tools, and this is what they are

1: sand
2: stone
3: water
4: steel
5: coal
6: copper powder
7: gold powder
8: mimic liquid

q: heat up
w: cool down

limitations:
currently the saving loading system doesn't work on some systems and I ran out of time to find out why

Runs on windows C++ 17 with CMake