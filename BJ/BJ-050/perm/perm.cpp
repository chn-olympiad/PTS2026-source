#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t){
    return ;
}
vector<int> perm(int n){
    const int N=3e4+5;
    int a[N],l=0,r=n-1,mid,jz,jz1,cnt,res,vis[N],ls,cnl,cnr,vi[N];
    for(int i=0;i<n;++i) vis[i]=vi[i]=a[i]=0;
    while(l<r){
        mid=(l+r)/2;
        if(query(l,mid)==0){
            l=mid+1;
        }else{
            r=mid;
        }
    }
    jz=r;
    a[jz]=0;
    vis[jz]=1;
    vi[0]=1;
    if(query(0,jz)==1){
        l=jz+1,r=n-1;
        while(l<r){
            mid=(l+r)/2;
            if(query(jz,mid)==1){
                l=mid+1;
            }else{
                r=mid;
            }
            //cout<<l<<r<<endl;
        }
        jz1=r;
    }else{
        r=jz-1,l=0;
        while(l<r){
            mid=(l+r+1)/2;
            if(query(mid,jz)==1){
                r=mid-1;
            }else{
                l=mid;
            }
            //cout<<l<<r<<endl;
        }
        jz1=l;
    }
    a[jz1]=1;
    vis[jz1]=1;
    vi[1]=1;
    if(jz<jz1) res=query(jz,jz1);
    else{
        res=query(jz1,jz);
        swap(jz,jz1);
    }
    cnl=cnr=jz;
    l=2;
    while(res<n){
        ls=res;
        for(;l<res&&cnl>jz;){
            if(vis[cnl]){
                --cnl;
                continue;
            }
            if(vi[l]){
                ++l;
                continue;
            }
            a[cnl]=l;
            vis[cnl]=1;
            vi[l]=1;
            ++l;
            --cnl;
        }
        for(;l<res&&cnr<jz1;){
            if(vis[cnr]){
                ++cnr;
                continue;
            }
            if(vi[l]){
                ++l;
                continue;
            }
            a[cnr]=l;
            vis[cnr]=1;
            vi[l]=1;
            ++l;
            ++cnr;

        }
        if(query(jz,n-1)==res){
            while(res==ls&&jz>0){
                --jz;
                res=query(jz,jz1);
            }
            a[jz]=ls;
            vis[jz]=1;
            vi[ls]=1;
        }else{
            while(res==ls&&jz1<n){
                ++jz1;
                res=query(jz,jz1);
            }
            a[jz1]=ls;
            vis[jz1]=1;
            vi[ls]=1;
        }
    }

    for(;l<n&&cnl>jz;){
        if(vis[cnl]){
            --cnl;
            continue;
        }
        if(vi[l]){
            ++l;
            continue;
        }
        a[cnl]=l;
        vis[cnl]=1;
        vi[l]=1;
        ++l;
        --cnl;

    }
    for(;l<n&&cnr<jz1;){
        if(vis[cnr]){
            ++cnr;
            continue;
        }
        if(vi[l]){
            ++l;
            continue;
        }
        a[cnr]=l;
        vis[cnr]=1;
        vi[l]=1;
        ++l;
        ++cnr;

    }
    vector<int> ans;
    for(int i=0;i<n;++i) ans.push_back(a[i]);
    return ans;
}
