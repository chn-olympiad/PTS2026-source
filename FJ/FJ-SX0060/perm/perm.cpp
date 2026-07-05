#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int C,T;
int ans[N],maxl,maxr;
void init(int c, int t) {
    C=c,T=t;
    return;
}
int fid(int l,int r)
{
    if(l>=r) return r;
    int mid=(l+r)/2;
    if(query(l,mid)) return fid(l,mid);
    else return fid(mid+1,r);
}
vector<int> perm(int n) {
    for(int i=0;i<n;i++) ans[i]=-1;
    int f=fid(0,n-1);
    maxl=f,maxr=f;
    ans[f]=0;
    int num=1;
    while(num<n)
    {
        if(query(maxl,maxr)>num) f=-1;
        else if(query(0,maxr)>num)
        {
            int l=maxl,r=maxl;
            l/=2;
            while(query(l,maxr)<=num&&l) r=l,l/=2;
            if(l)
            {
                while(l<r)
                {
                    int mid=(l+r)/2;
                    if(query(mid+1,maxr)>num) l=mid+1;
                    else r=mid;
                }
                f=l;
                maxl=l;
            }
            else f=maxl=0;
        }
        else if(query(maxl,n-1)>num)
        {
            int l=maxr,r=maxr;
            r=(r+n)/2;
            while(query(maxl,r)<=num&&r<n-1) l=r,r=(r+n)/2;
            if(r<n-1)
            {
                while(l<r)
                {
                    int mid=(l+r)/2;
                    if(query(maxl,mid)>num) r=mid;
                    else l=mid+1;
                }
                f=r;
                maxr=r;
            }
            else f=maxr=n-1;
        }
        //cout<<f<<" "<<maxl<<" "<<maxr<<endl;
        //for(int i=0;i<n;i++) cout<<ans[i]<<" ";
        //cout<<endl;
        if(f==-1)
            for(int i=maxl;i<=maxr;i++)
            {
                if(ans[i]==-1)
                {
                    ans[i]=num;
                    break;
                }
            }
        else
            ans[f]=num;
        num++;
        if(maxl==0&&maxr==n-1) break;
    }
    vector<int> re;
    for(int i=0;i<n;i++)
    {
        if(ans[i]==-1) ans[i]=num,num++;
        re.push_back(ans[i]);
    }
    return re;
}
