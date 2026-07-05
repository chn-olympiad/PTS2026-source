#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=31000;
int n;
int a[N];
bool o[N];
inline int ask(int l,int r){
    return query(l-1,r-1);
}
vector <int> perm(int nn){
    n=nn;
    for(int i=1;i<=n;i++)
        a[i]=-1;
    for(int i=0;i<n;i++)
        o[i]=0;
    vector <int> p;
    int l=1,r=n;
    a[l]=ask(2,n);
    a[r]=ask(1,n-1);
    while(l+1<r){
        if(a[l]<a[r]){
            int w=r-1;
            while(l<w){
                int x=ask(l,w-1);
                if(x==a[r]){
                    p.push_back(w);
                    w--;
                }
                else{
                    a[w]=x;
                    break;
                }
            }
            r=w;
        }
        else{
            int w=l+1;
            while(w<r){
                int x=ask(w+1,r);
                if(x==a[l]){
                    p.push_back(w);
                    w++;
                }
                else{
                    a[w]=x;
                    break;
                }
            }
            l=w;
        }
    }
    for(int i=1;i<=n;i++)
        if(a[i]!=-1)
            o[a[i]]=1;
    vector <int> q;
    for(int i=n-1;i>=0;i--)
        if(o[i]==0)
            q.push_back(i);
    for(int i=0;i<(int)p.size();i++)
        a[p[i]]=q[i];
    vector <int> ans;
    for(int i=1;i<=n;i++)
        ans.push_back(a[i]);
    return ans;
}
