#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int cid,n;
void init(int c, int t){ 
    cid=c;
}
map<pair<int,int>,int> a; 
int get(int x,int y){
    if(a.count({x,y})) return a[{x,y}];
    else{
        int num=query(x,y);
        a[{x,y}]=num;
        return num;
    }
}
namespace solveA{
    int b[N],ans[N];
    bool vis[N];
    vector<int> solve(){
        for(int i=1;i<n;i++) b[i]=get(0,i);
        for(int i=0;i<n;i++){
            ans[i]=0;
            vis[i]=0;
        }
        ans[0]=0;vis[0]=1;
        int nd=1;
        for(int i=1;i<n;i++){
            if(b[i]>nd){
                vis[nd]=1;
                ans[i]=nd;
                nd=b[i];
            }
        }
        int can=0;
        for(int i=1;i<n;i++){
            while(can<n-1&&vis[can]) can++;
            if(ans[i]==0){
                ans[i]=can;
                can++;
            }
        }
        vector<int> res;
        for(int i=0;i<n;i++) res.push_back(ans[i]);
        return res;
    }
}
int ans[N];
bool vis[N];
int ps0; 
int Fnd(int l,int r,int op,int fr,int nd){
    if(l==r) return l;
    int mid=l+r>>1;
    if(op==1){
        int num=get(fr,mid);
        if(num>nd) return Fnd(l,mid,op,fr,nd);
        else return Fnd(mid+1,r,op,fr,nd);
    }
    else{
        int num=get(mid+1,fr);
        if(num>nd) return Fnd(mid+1,r,op,fr,nd);
        else return Fnd(l,mid,op,fr,nd);
    }
}
pair<int,pair<int,int> > ad[N];
int tot;
void solve(){
    int num=get(0,ps0);
    int nd=num;
    int lst=ps0;
    while(lst<n-1){
        int pos=Fnd(lst+1,n-1,1,0,nd);
        vis[nd]=1;ans[pos]=nd;
        if(lst+1<pos){
            tot++;
            ad[tot]={nd,{lst+1,pos-1}};
        } 
        lst=pos;
        if(lst==n-1) break;
        nd=get(0,lst);
    }
    lst=ps0;
    nd=get(ps0,n-1);
    while(lst>0){
        int pos=Fnd(0,lst-1,2,n-1,nd);
        vis[nd]=1;ans[pos]=nd;
        if(pos+1<lst){
            tot++;
            ad[tot]={nd,{pos+1,lst-1}};
        }
        lst=pos;
        if(lst==0) break;
        nd=get(pos,n-1);
    }
} 
vector<int> perm(int nnn){
    a.clear();n=nnn;tot=0;
    if(cid<=10&&cid>=9){
        return solveA::solve();
    }
    for(int i=0;i<=n;i++) ans[i]=0,vis[i]=0;
    ps0=Fnd(0,n-1,2,n-1,0); 
    vis[0]=1;
    ans[ps0]=0; 
    solve();
    int can=1;
    sort(ad+1,ad+tot+1);
    for(int i=1;i<=tot;i++){ 
        for(int j=ad[i].second.first;j<=ad[i].second.second;j++){
            while(can<n-1&&vis[can]) can++;
            ans[j]=can;
            vis[can]=1;
            can++;
        } 
    }
    vector<int> res;
    for(int i=0;i<n;i++) res.push_back(ans[i]); 
    return res;
}