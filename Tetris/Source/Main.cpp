// handles everything
#include "Application.h"
// program entry point
int main()
{
	Application tetris;
	if (tetris.Init()) {
		if (tetris.Run()) {
			return tetris.Shutdown() ? 0 : 1;
		}
	}
	return 1;
}