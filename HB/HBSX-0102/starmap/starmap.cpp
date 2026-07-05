#include<bits/stdc++.h>
#include "starmap.h";
using namespace std;
void init(int c, int t);
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v);
void report(int c);
void invert(std::vector<int> s);
signed main()
{
    freopen("starmap.in","r",stdin);
    freopen("starmap.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--)cout<<(c+t*10)/2<<1;
}