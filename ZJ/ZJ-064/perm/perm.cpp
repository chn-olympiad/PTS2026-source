#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef pair<int,int> pii;
#define fi first
#define se second
#define pb push_back
#define eb emplace_back
const int N=3e4+5;
const int inf=1e9+7;
int tid;
void init(int Tid,int T){
    tid=Tid;
}
inline int qiu(int l,int r){
    return query(l-1,r-1);
}
set<int> se;
typedef set<int>::iterator si;
int n,p[N],pre[N],suf[N];
bool vis[N];
inline void push(int l,int r,int x){
    if(vis[x]) return;
    vis[x]=1;
    si it=se.lower_bound(l);
    p[(*it)]=x,se.erase(it);
}
vi ans;
vi perm(int nn){
    //puts("000");
    n=nn,se.clear();
    for(int i=1;i<=n;i++) se.insert(i);
    for(int i=0;i<=n;i++) vis[i]=0;
    int pos=1;
    pre[n]=suf[1]=n;
    for(int i=n-1;i;i--){
        pre[i]=qiu(1,i);
        if(pre[i]==0){
            pos=i+1;
            break;
        }
    }
    for(int i=pos;i>1;i--) suf[i]=qiu(i,n);
    push(pos,pos,0);
    //printf("pos:%d\n",pos);
    //for(int i=pos;i<=n;i++) printf("pre:%d %d\n",i,pre[i]);
    //for(int i=pos;i>=1;i--) printf("suf:%d %d\n",i,suf[i]);
    for(int i=pos+1;i<=n;i++) if(pre[i]>pre[i-1]) push(i,i,pre[i-1]);
    for(int i=pos-1;i;i--) if(suf[i]>suf[i+1]) push(i,i,suf[i+1]);
    suf[0]=inf,pre[n+1]=inf;
    for(int i=1,nl=pos,nr=pos;i<n;i++){
        while(suf[nl]<=i) nl--;
        while(pre[nr]<=i) nr++;
        push(nl,nr,i);
    }
    //for(int i=0;i<n;i++) if(!vis[i]) printf("vis:%d\n",i);
    ans.clear();
    for(int i=1;i<=n;i++) ans.eb(p[i]);
    //puts("111");
    return ans;
}