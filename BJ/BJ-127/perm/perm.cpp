#include "perm.h"
#include<map>
#include<iostream>
using namespace std;
int C;
void init(int c, int t){
    C=c;
    return;
}
map<pair<int,int>,int> mp;
int qq(int l,int r){
    pair<int,int> tp;
    tp.first=l,tp.second=r;
    if(mp.count(tp)){
        return mp[tp];
    }
    else{
        mp[tp]=query(l,r);
        return mp[tp];
    }
}
int find(int l,int r,int x){
    if(l==r){
        return l;
    }
    int mid=(l+r)/2;
    int t=qq(l,mid);
    if(t==x){
        return find(mid+1,r,x);
    }
    else{
        return find(l,mid,x);
    }
}
int pl[30005];
int a[30005];
int findl(int l,int r,int d,int x){
    while(l<=r){
        int mid=(l+r)/2;
        int t=qq(mid,d);
        if(t>x){
            l=mid+1;
        }
        else{
            r=mid-1;
        }
    }
    return r;
}
int findr(int l,int r,int d,int x){
    while(l<=r){
        int mid=(l+r)/2;
        int t=qq(d,mid);
        if(t>x){
            r=mid-1;
        }
        else{
            l=mid+1;
        }
    }
    return l;
}
std::vector<int> perm(int n){
    map<pair<int,int>,int> tt;
    swap(tt,mp);
    for(int i=0;i<n;i++){
        pl[i]=0;
        a[i]=-1;
    }
    pl[0]=find(0,n-1,0);
    a[pl[0]]=0;
    int minn=pl[0],maxn=pl[0];
    int L=minn,R=maxn;
    for(int i=1;i<n;i++){
        int t1=qq(0,maxn);
        int t2=qq(minn,n-1);
        if(t1>i&&t2<=i){
            pl[i]=findl(0,minn-1,maxn,i);
            minn=pl[i];
            a[pl[i]]=i;
            //cout<<i<<' '<<pl[i]<<'\n';
        }
        else if(t2>i&&t1<=i){
            pl[i]=findr(maxn+1,n-1,minn,i);
            maxn=pl[i];
            a[pl[i]]=i;
            //cout<<i<<' '<<pl[i]<<'\n';
        }
        else{
            bool suc=0;
            while(R+1<=maxn){
                R++;
                if(a[R]==-1){
                    a[R]=i;
                    pl[i]=R;
                    suc=1;
                    break;
                }
            }
            if(suc){
                continue;
            }
            while(L-1>=minn){
                L--;
                if(a[L]==-1){
                    a[L]=i;
                    pl[i]=L;
                    suc=1;
                    break;
                }
            }
        }
        //cout<<i<<' '<<minn<<' '<<maxn<<'\n';
    }
    vector<int> v;
    for(int i=0;i<n;i++){
        v.push_back(a[i]);
        //cout<<a[i]<<' ';
    }
    return v;
}
