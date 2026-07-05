#include "starmap.h"

void init(int c,int t) {}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    int one = k * (k - 1) / 2;
    int last = n * (n - 1) / 2 - u.size();
    if(last % 2 == 1 && one % 2 == 0)
        report(n * (n - 1) / 2 - 1);
    else report(n * (n - 1) / 2);
}