#include<bits/stdc++.h>
#define pr pair
#define f first
#define s second
#define mp make_pair
#define ll long long
#define pii pr<int,int>
#define piii pr<int,pii>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
}
bool vd[30004];
int qry(int l,int r)
{
    if(l>r) return 0;
    return query(l,r);
}
vector<int> perm(int n)
{
    vector<int> rt(n,-1);
    for(int i=0;i<n;i++) vd[i]=0;
    int ci=n;
    for(int i=0;i<n;i++)
    {
        int g=qry(i+1,n-1);
        if(g<ci) vd[g]=1,rt[i]=g,ci=g;
        if(ci==0) break;
    }
    ci=n;
    for(int i=n-1;i>=0;i--)
    {
        if(rt[i]==0) break;
        int g=qry(0,i-1);
        if(g<ci) vd[g]=1,rt[i]=g,ci=g;
    }
    queue<int> al;
    for(int i=n-1;i>=0;i--) if(!vd[i]) al.push(i);
    ci=rt[0];
    int cj=rt[n-1],i=0,j=n-1;
    while(i<j)
    {
        if(ci<cj)
        {
            j--;
            if(rt[j]==-1) rt[j]=al.front(),al.pop();
            else cj=rt[j];
        }
        else
        {
            i++;
            if(rt[i]==-1) rt[i]=al.front(),al.pop();
            else ci=rt[i];
        }
    }
    return rt;
}
