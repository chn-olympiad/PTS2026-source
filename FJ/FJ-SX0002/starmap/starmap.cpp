#include "starmap.h"
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
const int N=600;
bool a[N][N],d[N];
vector<int>s;
vector<vector<int> >ss;
void init(int c, int t)
{

}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v)
{
    int i,j,ans;
    for (i=1;i<=n;i++) for (j=1;j<=n;j++) a[i][j]=0;
    for (i=0;i<m;i++) a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    if (k==3)
    {
        ss.clear();
        for (i=2;i<=n;i++) for (j=i+1;j<=n;j++) if (!a[i][j])
        {
            a[1][i]^=1;
            a[i][1]^=1;
            a[1][j]^=1;
            a[j][1]^=1;
            a[i][j]^=1;
            a[j][i]^=1;
            s.clear();
            s.push_back(1);
            s.push_back(i);
            s.push_back(j);
            ss.push_back(s);
        }
        for (i=2;i<=n;i++) for (j=i+1;j<=n;j++) if (!(a[1][i]||a[1][j]))
        {
            a[1][i]^=1;
            a[i][1]^=1;
            a[1][j]^=1;
            a[j][1]^=1;
            a[i][j]^=1;
            a[j][i]^=1;
            s.clear();
            s.push_back(1);
            s.push_back(i);
            s.push_back(j);
            ss.push_back(s);
        }
        ans=0;
        for (i=1;i<=n;i++) for (j=i+1;j<=n;j++) if (a[i][j]) ans++;
        report(ans);
        for (i=0;i<ss.size();i++) invert(ss[i]);
        return;
    }
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/
/*
0 1
6 1 3 20
1 2
*/