#include <bits/stdc++.h>
#include "starmap.h"
void init(int c, int t){
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    std::vector<int> ans;
    int book[1005][1005];
    for(int i=0;i<u.size();i++) book[u[i]][v[i]]=1,book[v[i]][u[i]]=1;
    report((n*n-n)/2);
    for(int i=1;i<=k;i++) ans.push_back(i);
    invert(ans);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
0 1
4 2 2 20
1 2
2 3
*/
