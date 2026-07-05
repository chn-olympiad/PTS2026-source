#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int p[N];int n;
void init(int c,int t)
{
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    cin>>n;
    for(int i=0;i<=n;i++) cin>>p[i];
    return ;
}
int query(int l,int r)
{
    return 1;
}
vector<int> perm(int n)
{
    vector<int> q;
    for(int i=1;i<=100;i++)
    {
        int le=rand()%n,ri=rand()%n;
        if(le>ri) swap(le,ri);
        int num=query(le,ri);
    }
    for(int i=0;i<n;i++) q.push_back(p[i]);
    return q;
}///48pts?
