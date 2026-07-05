#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define db double
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define pb push_back
#define eb emplace_back
#define MS(x,y) memset(x,y,sizeof(x))
#define MC(x,y) memcpy(x,y,sizeof(x))
#define lb(x) ((x)&(-(x)))
using namespace std;
const int N=1e5+20,M=1e5+20;
const ll INF=1e18,mod=998244353;
int C;
void init(int c,int t){
    C=c;
    return ;
}
int n,a[30020],K,p;
bool usd[N];
map<PII,int> mp;
int qry(int l,int r){
    if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
    return mp[{l,r}]=query(l-1,r-1);
}
vector<int> get_ans(){
    vector<int> ans;
    for(int i=1;i<=n;i++) ans.pb(a[i]);
    return ans;
}
int get(int x){
    int tp=0;
    while(x!=1) tp++,x=ceil((db)x/2.0);
    return tp;
}
int get_0(){
    int ql=qry(1,K);//???
    if(ql){
        for(int i=1;i<=K;i++) if(qry(1,i)) return i;
    }
    int qr=qry(n-(K)+1,n);
    if(qr){
        for(int i=n-(K)+1;i<=n;i++) if(qry(i,n)) return i;
    }
    int l=1,r=n;
    while(l<r){
        int mid=(l+r)>>1;
        if(qry(l,mid)) r=mid;
        else l=mid+1;
    }
    return l;
}
void Sub1(){
    p=get_0();
    int tp=0;
    for(int i=1;i<=n;i++) if(qry(1,i)>tp) usd[a[i]=tp]=1,tp=qry(1,i);
    int tk=0;
    for(int i=2;i<=n;i++){
        if(a[i]) continue;
        while(usd[tk]) tk++;
        a[i]=tk++;
    }
}
void Sub2(){
    p=get_0();
    if(p-1<=n-p){
        int L=p,R=n,tp=qry(L,R),tk=1;
        for(int i=L-1;i>=1;i--) if(qry(i,R)>tp) usd[a[i]=tp]=1,tp=qry(i,R);
        for(int i=p+1;i<=n;i++){
            if(a[i]) continue;
            while(usd[tk]) tk++;
            a[i]=tk++;
        }
    }
    else{
        int L=1,R=p,tp=qry(L,R),tk=1;
        for(int i=R+1;i<=n;i++){
            if(qry(1,i)>tp) usd[a[i]=tp]=1,tp=qry(1,i);
        }
        for(int i=p-1;i>=1;i--){
            if(a[i]) continue;
            while(usd[tk]) tk++;
            a[i]=tk++;
        }        
    }
}
void Sub0(){
    int pos=0,L=0,R=0;
    L=R=pos=get_0();
    for(int t=1;t<n;t++){
        if(t<qry(L,R)){
            for(int i=L;i<=R;i++){
                if(a[i] || i==pos) continue;
                else{a[i]=t,usd[t]=1;break;}
            }
            continue;
        }
        for(int i=L-1;i>=1;i--){
            if(t<qry(i,R)){a[L=i]=t;break;}
        }
        if(t<qry(L,R)) continue;
        for(int i=R+1;i<=n;i++){
            if(t<qry(L,i)){a[R=i]=t;break;}
        }
    }
}
vector<int> perm(int _n){
    n=_n;MS(a,0);mp.clear();K=get(n);MS(usd,0);
    if(n<=10) return Sub0(),get_ans();
    if(9<=C && C<=10) return Sub1(),get_ans();
    if(11<=C && C<=12) return Sub2(),get_ans();
    return Sub0(),get_ans();
    if(n<=100) return Sub0(),get_ans();
    p=get_0();
    int ql=qry(1,p);usd[0]=1;
    if(ql>1){
        int tp=1,lst=p,j=p+1;
        for(int i=p-1;i;i--){
            if(qry(i,p)>tp){
                usd[a[i]=tp]=1;
                for(;j<p;j++){
                    if(a[j]) continue;
                    while(usd[tp]) tp++;
                    if(tp<qry(i,p)) usd[a[j]=tp++]=1;
                    else break;
                }
                lst=i;
            }
            if(tp==ql) break;
        }
        tp=ql;lst=p;j=p-1;
        for(int i=p+1;i<=n;i++){
            if(qry(1,i)>tp){
                usd[a[i]=tp]=1;
                for(;j<=n;j++){
                    if(a[j]) continue;
                    while(usd[tp]) tp++;
                    if(tp<qry(1,i)) usd[a[j]=tp++]=1;
                    else break;
                }
                lst=i;
            }
        }
    }
    else{   
        ql=qry(p,n);
        int tp=1,lst=p,j=p+1;
        for(int i=p+1;i<=n;i++){
            if(qry(p,i)>tp){
                usd[a[i]=tp]=1;
                if(tp+1==qry(p,i)){
                    tp=qry(p,i);
                    continue;
                }
                for(;j<i && tp<qry(p,i);j++){
                    if(a[j]) continue;
                    while(usd[tp]) tp++;
                    if(tp<qry(p,i)) usd[a[j]=tp++]=1;
                    else break;
                }
            }
            if(tp==ql) break;
        }
        tp=ql;lst=p;j=n;
        int jj=p-1;
        for(int i=p-1;i;i--){
            if(qry(i,n)>tp){
                usd[a[i]=tp]=1;
                if(tp+1==qry(i,n)){
                    tp=qry(i,n);
                    continue;
                }
                for(int o=i+1;o<=n;o++){
                    if(a[o] || o==p) continue;
                    while(usd[tp]) tp++;
                    if(tp<qry(i,n)) usd[a[o]=tp++]=1;
                    else break;                    
                }
            }
        }
    }
    int tk=0;
    for(int i=1;i<=n;i++){
        if(a[i] || i==p) continue;
        while(usd[tk]) tk++;
        a[i]=tk++;
    }
    return get_ans();
}