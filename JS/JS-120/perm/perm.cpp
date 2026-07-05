#include<bits/stdc++.h>
#include"perm.h"
using namespace std;

int C,T;
int m;

map<int,int>mp[30010];
int qry(int l,int r){
    if(l==0&&r==m-1){
        return m;
    }
    if(mp[l][r]){
        return mp[l][r]-1;
    }
    int ret=query(l,r);
    mp[l][r]=ret+1;
    return ret;
}

int zr(int l,int r){
    if(l==r){
        return l;
    }
    int mid=(l+r)/2;
    if(qry(l,mid)!=0){
        return zr(l,mid);
    }
    return zr(mid+1,r);
}

int getexpos(int cl,int cr,int x){
    if(qry(cl,cr)!=x){
        return -1;
    }
    if(qry(0,cr)!=x){
        int l=0,r=cl-1;
        while(l<=r){
            int mid=(l+r)/2;
            // cout<<cl<<' '<<cr<<' '<<mid<<' '<<qry(mid,cr)<<endl;
            if(qry(mid,cr)==x){
                r=mid-1;
            }
            else{
                l=mid+1;
            }
        }
        if(r>=0&&r<=cl-1){
            return r;
        }
    }
    else{
        int l=cr+1,r=m-1;
        while(l<=r){
            int mid=(l+r)/2;
            if(qry(cl,mid)==x){
                l=mid+1;
            }
            else{
                r=mid-1;
            }
        }
        if(l>=cr+1&&l<=m-1){
            return l;
        }
    }
    return -1;
}

void init(int c,int t){
    C=c,T=t;
}

vector<int>perm(int n){
    for(int i=0;i<30000;++i){
        mp[i].clear();
    }
    m=n;
    vector<int>ans;
    ans.resize(n);
    for(auto&i:ans){
        i=-1;
    }
    //find 0
    int pos0=zr(0,n-1);
    ans[pos0]=0;
    //main section
    int l=pos0,r=pos0;
    for(int i=1;i<n;++i){
        int ps=getexpos(l,r,i);
        if(ps==-1){
            for(int j=l;j<=r;++j){
                if(ans[j]==-1){
                    ans[j]=i;
                    break;
                }
            }
            continue;
        }
        else{
            ans[ps]=i;
            l=min(l,ps);
            r=max(r,ps);
        }
    }
    return ans;
}