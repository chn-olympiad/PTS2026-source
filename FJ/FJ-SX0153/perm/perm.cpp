#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int T)
{
    return;
}
const int N=30005;
vector<int> a,los;
int pos[N];
vector<int> perm(int n)
{
    a.clear();
    a.resize(n);
    for(int i=0;i<n;i++) pos[i]=-1;
    int now=n;
    for(int i=n-2;1;i--)
    {
        int tmp=query(0,i);
        if(tmp<now)
        {
            a[i+1]=tmp;
            pos[tmp]=i+1;
            now=tmp;
        }
        if(now==0) break;
    }
    now=n;
    for(int i=1;i<=pos[0];i++)
    {
        int tmp=query(i,n-1);
        if(tmp<now)
        {
            a[i-1]=tmp;
            pos[tmp]=i-1;
            now=tmp;
        }
    }
    // for(int i=0;i<n;i++) cout << a[i] << ' ';
    // cout << endl;
    // for(int i=0;i<n;i++) cout << pos[i] << ' ';
    // cout << endl;
    los.clear();
    for(int i=0;i<n;i++) if(pos[i]==-1) los.push_back(i);
    // for(int j:los) cout << j << ' ';
    // cout << endl;
    int j=0;
    int l=pos[0],r=pos[0];
    for(int i=1;i<n;i++) if(pos[i]>=0)
    {
        if(pos[i]<l)
        {
            l--;
            while(l>pos[i])
            {
                a[l]=los[j];
                j++;
                l--;
            }
        }
        else
        {
            r++;
            while(r<pos[i])
            {
                a[r]=los[j];
                j++;
                r++;
            }
        }
    }
    // for(int i=0;i<n;i++) cout << a[i] << ' ';
    // cout << endl;
    return a;
}