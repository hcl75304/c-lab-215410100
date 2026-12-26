#include "bonus.h"
#include <math.h>

int curve(int score)
{
    return (int)(sqrt((double)score) * 10.0);
}
