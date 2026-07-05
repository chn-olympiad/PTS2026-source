#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int ansl[1000005],ansr[1000005],nxt[1000005],pre[1000005],flg[1000005],ans[1000005];
vector<int> V;
void init(int c,int t){}
int query(int l,int r);
void del(int x){
    cout<<x<<" "<<pre[x]<<" "<<nxt[x]<<endl;
    nxt[pre[x]]=nxt[x];
    pre[nxt[x]]=pre[x];
}
inline int get(int l,int r){return min(ansl[r],ansr[l]);}
int find(int a,int b,int x,int n){
    if(get(a,n)>x){
        int l=b+1,r=n;
        while(l<r){
            int mid=(l+r)/2;
            if(get(a,mid)>x) r=mid;
            else l=mid+1;
        }
        return r;
    }
    else{
        int l=1,r=a-1;
        while(l<r){
            int mid=(l+r+1)/2;
            if(get(mid,b)>x) l=mid;
            else r=mid-1;
        }
        return l;
    }
}
std::vector<int> perm(int n){
    for(int i=1;i<=n;i++) ansl[i]=ansr[i]=0;
    for(int i=1;i<=n;i++) pre[i]=i-1,nxt[i]=i+1;
    int L,R;
    ansl[n]=ansr[1]=n;int flg=0;
    for(int i=1;i<n;i++){
        if(!flg){
            ansr[i+1]=query(i,n-1);
            if(ansr[i+1]==0) flg=1,L=R=i,ansl[i]=query(1-1,i-1);
            else ansl[i]=0;
        }
        else ansl[i]=query(1-1,i-1),ansr[i+1]=0;
    }
    int cur=1;ans[L]=0;del(L);
    while(L!=1||R!=n){
        int pos=find(L,R,cur,n);ans[pos]=cur;
        if(pos<L){
            int ton=get(pos,R)-1;L=pos;cur++;del(pos);
            for(;cur<=ton;cur++){
                pos=nxt[pos];ans[pos]=cur;del(pos);
            }
        }
        else{
            int ton=get(L,pos)-1;R=pos;cur++;del(pos);
            for(;cur<=ton;cur++){
                pos=pre[pos];ans[pos]=cur;del(pos);
            }
        }
    }
    for(int i=1;i<=n;i++) V.push_back(ans[i]);
    return V;
}