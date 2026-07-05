#include <bits/stdc++.h>
#include "perm.h"
// #include "grader.cpp"
using namespace std;
const int N = 30005;
vector<int> a;
int lst;bool vis[N];
void init(int c,int t){return ;}
int get(){while(vis[lst])lst--;return lst;}
void ass(int i,int x){a[i] = x;vis[x] = 1;}
vector<int> perm(int n)
{
    a.resize(n);lst = n-1;
    for(int i = 0;i < n;i++)vis[i] = 0;
    ass(0,query(1,n-1));ass(n-1,query(0,n-2));
    int l = 0,r = n-1;
    while(l+1 < r)
        if(a[l] < a[r])
        {
            int i = r-1;
            while(i > l)
            {
                int now = query(l,i-1);
                if(now == a[r])ass(i,get()),i--;
                else{ass(i,now);break;}
            }
            r = i;
        }
        else
        {
            int i = l+1;
            while(i < r)
            {
                int now = query(i+1,r);
                if(now == a[l])ass(i,get()),i++;
                else{ass(i,now);break;}
            }
            l = i;
        }
    return a;
}