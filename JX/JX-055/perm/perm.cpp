#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5,M=20;
int C,a[N],b[N],us[N],jl[M][M],fl,tot[N];
vector<int>v;
void init(int c,int t) {
    C=c;
    return;
}
int Mex(int l,int r,int n){
    for(int i=0;i<=n;i++)tot[i]=0;
    for(int i=l;i<=r;i++)tot[b[i]]=1;
    for(int i=0;i<=n;i++){
        if(!tot[i])return i;
    }
}
int ck(int n){
    for(int l=0;l<n;l++){
        for(int r=l;r<n;r++){
            if(jl[l][r]!=Mex(l,r,n))return 0;
        }
    }
    return 1;
}
void dfs(int p,int n){
    if(fl)return;
    if(p>=n){
        if(ck(n)){
            fl=1;
            for(int i=0;i<n;i++)a[i]=b[i];
        }
        return;
    }
    for(int i=0;i<n;i++){
        if(!us[i]){
            us[i]=1;
            b[p]=i;
            dfs(p+1,n);
            us[i]=0;
        }
    }
}
vector<int>perm(int n) {
    if(C==9||C==10){
        queue<int>q;
        for(int i=0;i<n;i++)us[i]=0,a[i]=0;
        for(int i=0;i<n;i++){
            b[i]=query(0,i);
            if(i)q.push(i);
        }
        for(int i=1;i<n;i++){
            if(b[i]!=b[i-1]){
                a[i]=b[i-1];
                us[b[i-1]]=1;
                for(int j=i-1;j>0;j--){
                    while(1){
                        if(us[q.front()])q.pop();
                        else break;
                    }
                    if(q.front()>=b[i])break;
                    if(a[j])continue;
                    a[j]=q.front();
                    q.pop();
                    us[a[j]]=1;
                }
            }
        }
        for(int i=n-1;i>0;i--){
            if(!a[i]){
                while(1){
                    if(us[q.front()])q.pop();
                    else break;
                }
                a[i]=q.front();
                us[a[i]]=1;
                q.pop();
            }
        }
        v.clear();
        for(int i=0;i<n;i++){
            v.push_back(a[i]);
        }
        return v;
    }
    if(C==11||C==12){
        int l=0,r=n-1,x=0;
        while(l<=r){
            int mid=(l+r)/2;
            int rt=query(l,mid);
            if(rt==0){
                l=mid+1;
            }
            else{
                x=mid;
                r=mid-1;
            }
        }
        l=r=x;
        a[x]=0;
        for(int i=1;i<n;i++){
            int ok=1;
            if(l==0){
                for(int j=r+1;j<n;j++){
                    a[j]=j;
                }
                ok=0;
            }
            else if(r==n-1){
                for(int j=l-1;j>=0;j--){
                    a[j]=n-j-1;
                }
                ok=0;
            }
            if(!ok)break;
            int rt=query(l-1,r);
            if(rt==r-l+1){
                a[r+1]=rt;
                r++;
            }
            else{
                a[l-1]=rt-1;
                l--;
            }
        }
        v.clear();
        for(int i=0;i<n;i++){
            v.push_back(a[i]);
        }
        return v;
    }
    fl=0;
    for(int l=0;l<n;l++){
        us[l]=0;
        for(int r=l;r<n;r++){
            jl[l][r]=query(l,r);
        }
    }
    dfs(0,n);
    v.clear();
    for(int i=0;i<n;i++){
        v.push_back(a[i]);
    }
    return v;
}
