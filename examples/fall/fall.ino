#include <Led8x8x8.h>

Led8x8x8 myCube(2, 3, 4);

void setup()
{
    myCube.init();
}

void loop()
{
    myCube.fall();
}