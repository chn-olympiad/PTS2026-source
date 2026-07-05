#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
bool ist;
void init(int c,int t){
    ist=(c==9||c==10);
}
const int MAXN=3e4+10;
int l,r,mid,a[MAXN],poi[MAXN],s[MAXN];
int f[MAXN];
bool v[MAXN];
int F(int x){
    if(x==f[x]) return x;
    return f[x]=F(f[x]);
}
vector<int> perm(int n){
    l=1,r=n;
    memset(v,0,sizeof(v));
    for(int i=0;i<=n;i++) a[i]=poi[i]=0,f[i]=i,s[i]=0;
    if(ist){
        l=r=1;
    }
    else{
        while(l<r){
            mid=l+r>>1;
            if(query(l-1,mid-1)) r=mid;
            else l=mid+1;
        }r=l;
    }
    poi[0]=l;
    bool t=(2*l<=n);
    for(int i=1;i<=n-1;){
        int c,q;
        if(t){
            if(v[l]) q=s[l];
            else s[l]=q=query(l-1,n-1),v[l]=1;
        }
        else{
            if(v[r]) q=s[r];
            else s[r]=q=query(0,r-1),v[r]=1;
        }
        if((q>i)^(!t)){
            for(int x=r+1;x<=n;x++){
                c=query(l-1,x-1);
                if(c>i){
                    a[x]=i;
                    poi[i]=x;
                    f[x]=x+1;
                    r=x;
                    i=c;
                    break;
                }
            }
        }
        else{
            for(int x=l-1;x>=1;x--){
                c=query(x-1,r-1);
                if(c>i){
                    a[x]=i;
                    poi[i]=x;
                    f[x]=x+1;
                    l=x;
                    i=c;
                    break;
                }
            }
        }
    }
    int c=0;
    vector<int> vec;
    int Mn=poi[0];
    for(int i=1;i<n;i++){
        if(poi[i]){
            Mn=min(Mn,poi[i]);
            continue;
        }
        int j=F(Mn);
        a[j]=i;
        poi[i]=j;
        f[j]=j+1;
        Mn=min(Mn,poi[i]);
    }
    for(int i=1;i<=n;i++){
        vec.push_back(a[i]);
    }
    return vec;
}
