#include "Utils.h"

double lerp(double n, double start1, double end1, double start2, double end2){
    double ratio = (n - start1) / (end1 - start1);
    return start2 + (ratio * (end2 - start2));
}


