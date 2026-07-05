#include "starmap.h"
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static

*/
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
    report(n*(n-1)/2-(n*(n-1)/2-u.size())%k);
}