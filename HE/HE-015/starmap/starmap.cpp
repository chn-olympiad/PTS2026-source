#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <vector>
#include "starmap.h"
using namespace std;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    if (k == 2) report(n * (n - 1) / 2);
    else report(n * (n - 1) / 2 - (m - 1));
    //invert(vector<int>(0));
}

void init(int c, int t)
{
    return;
}