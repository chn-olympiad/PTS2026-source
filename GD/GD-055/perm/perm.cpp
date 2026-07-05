#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=30005;
int a[maxn];
bool vis[maxn];
queue<int>las;
stack<int>las1;
void init(int c, int t) {
    return;
}
int ask(int l,int r){return query(l-1,r-1);}
std::vector<int> perm(int n) {
    int l=1,r=n;
    for(int i=1;i<=n;i++)a[i]=-1,vis[i]=0;
    while(l<=r)
    {
        int mid=l+r>>1;
        if(ask(1,mid))r=mid-1;
        else l=mid+1;
    }
    int o=l,q=1,p=0;
    a[o]=0;
    r=o;
  //  cout<<o<<"\n";
    while(q<n)
    {
        if(l==1 && r==n)break;
        p=q;
        if(l==1)
        {
            for(int j=r+1;j<=n;j++)
            {
                int x=ask(l,j);
                if(x>q){q=x,r=j;break;}
                las1.push(j);
            }
            a[r]=p;
        }
        else if(r==n)
        {
            for(int j=l-1;j>=1;j--)
            {
                int x=ask(j,r);
                if(x>q){q=x,l=j;break;}
                las1.push(j);
            }
            a[l]=p;//cout<<q<<" "<<l<<" "<<114<<"\n";
        }
        else{
            int y=ask(l,n);
            if(y>q)
            {
                for(int i=r+1;i<=n;i++)
                {
                    int x=ask(l,i);
                    if(x>q){q=x,r=i;break;}
                    las1.push(i);
                }
                a[r]=p;
            }
            else{
                for(int i=l-1;i>=1;i--)
                {
                    int x=ask(i,r);
                    if(x>q){q=x,l=i;break;}
                    las1.push(i);
                }
                a[l]=p;
            }
        }
        for(int j=p+1;j<q;j++)las.push(j);
        while(!las.empty() && !las1.empty())
        {
            if(a[las1.top()]!=-1){las1.pop();continue;}
            if(vis[las.front()]){las.pop();continue;}
            a[las1.top()]=las.front();
            las.pop(),las1.pop();
        }
    }
    vector<int>ans;
    for(int i=1;i<=n;i++)ans.push_back(a[i]);
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static