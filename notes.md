to-do
1. test temperature conductivity
2. add blue/red color filter to see temp, map to sigmoid maybe.

red in rgb increases with temp, blue decreases. both start at 128 maybe.

3. multiple sized cursors, change color to green or something
4. currently line 110 of Simulation.cpp causes a crash

grid_[y][x]->setTemp(updateTemp(x,y));
likely the reason is the updateTemp function. I will need to do further testing when it isn't 2am.

Process finished with exit code -1073741819 (0xC0000005)