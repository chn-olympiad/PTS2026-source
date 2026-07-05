#include "perm.h"
#include <bits/stdc++.h>
#define int long long
using namespace std;
unordered_map<int,int> mp[30005];
int C,T,a[30005],jl2[30005];
void init(int c,int t){
    C=c,T=t;
    return;
}
vector<int> perm(int n){
    for(int i=0;i<=n-1;i++)a[i]=-1,jl2[i]=0;
    int l=1,r=n-1,mid,tmp,wz=0;
    if(C==9||C==10)wz=0;
    else{
        while(l<=r){
            mid=(l+r)/2;
            if(!mp[0].count(l))mp[0][l]=query(0,l);
            tmp=mp[0][l];
            if(tmp==0)l=mid+1;
            else wz=mid,r=mid-1,jl2[tmp]=1;
        }
    }
    a[wz]=0;
    int le=wz,ri=wz,dq=1,kl=wz-1,kr=wz+1,jl;
    while(le!=0||ri!=n-1){
        if(le==0){
            l=ri+1,r=n-1;
            while(l<=r){
                mid=(l+r)/2;
                if(!mp[le].count(mid))mp[le][mid]=query(le,mid);
                tmp=query(le,mid);
                if(tmp==dq)l=mid+1;
                else wz=mid,jl=tmp,r=mid-1,jl2[tmp]=1;
            }
            a[wz]=dq;
            for(int i=dq+1;i<=jl-1;i++){
                while(kr<=n-1&&a[kr]!=-1)kr++;
                a[kr]=i;
            }
            ri=wz,dq=jl;
        }
        else if(ri==n-1){
            l=0,r=le-1;
            while(l<=r){
                mid=(l+r)/2;
                if(!mp[mid].count(ri))mp[mid][ri]=query(mid,ri);
                tmp=query(mid,ri);
                if(tmp==dq)r=mid-1;
                else wz=mid,jl=tmp,l=mid+1,jl2[tmp]=-1;
            }
            a[wz]=dq;
            for(int i=dq+1;i<=jl-1;i++){
                while(kl>=0&&a[kl]!=-1)kl--;
                a[kl]=i;
            }
            le=wz,dq=jl;
        }
        else{
            l=ri+1,r=n-1;
            while(l<=r){
                mid=(l+r)/2;
                if(!mp[le].count(mid))mp[le][mid]=query(le,mid);
                tmp=query(le,mid);
                if(tmp==dq)l=mid+1;
                else wz=mid,jl=tmp,r=mid-1,jl2[tmp]=1;
            }
            if(wz!=-1){
                a[wz]=dq;
                for(int i=dq+1;i<=jl-1;i++){
                    while(kr<=n-1&&a[kr]!=-1)kr++;
                    a[kr]=i;
                }
                ri=wz,dq=jl;
            }
            else{
                l=0,r=le-1;
                while(l<=r){
                    mid=(l+r)/2;
                    if(!mp[mid].count(ri))mp[mid][ri]=query(mid,ri);
                    tmp=query(mid,ri);
                    if(tmp==dq)r=mid-1;
                    else wz=mid,jl=tmp,l=mid+1,jl2[tmp]=-1;
                }
                a[wz]=dq;
                for(int i=dq+1;i<=jl-1;i++){
                    while(kl>=0&&a[kl]!=-1)kl--;
                    a[kl]=i;
                }
                le=wz,dq=jl;
            }
        }
    }
    vector<int> ans;
    for(int i=0;i<=n-1;i++)ans.push_back(a[i]),mp[i].clear();
    return ans;
}
