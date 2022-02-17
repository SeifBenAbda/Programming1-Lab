#include <iostream>
#include "board.h"

using namespace std;

int main()
{
    Board b;
    b.play();

    {
        Board c = b;
        c.play();
    }

    return 0;

}
