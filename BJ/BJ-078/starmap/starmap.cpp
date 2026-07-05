#include<bits/stdc++.h>
#include"starmap.h"
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
typedef vector<int> arr;
constexpr int N=20;
random_device engine;
mt19937_64 rnd(engine());
int Case;
vector<arr> tot;
arr tmp,seq;
int ans;
bool e[N][N],e2[N][N];
int n,m,k,p;
void init(int c,int t){
    Case=c;
}
void sa(){
    arr sub;
    double T=2008,rate=0.993,eps=1e-9;
    int num=tot.size();
    double zp=pow(2,64);
    int _tp=0;
    memcpy(e2,e,sizeof(e));
    while(T>eps){
        if(_tp==p)break;
        int id=rnd()%num;
        arr x=tot[id];
        int cnt=0;
        rep(i,0,k-1)rep(j,i+1,k-1){
            if(e2[x[i]][x[j]])cnt--;
            else cnt++;
        }
        bool acc;
        if(cnt>0)acc=1;
        else{
            double sdf=1.0*rnd()/zp;
            if(sdf*10<exp(cnt/T))acc=1;
            else acc=0;
        }
        if(acc){
            _tp++;
            rep(i,0,k-1)rep(j,i+1,k-1){
                e2[x[i]][x[j]]^=1;
                e2[x[j]][x[i]]^=1;   
            }
            sub.pb(id);
            // cout<<x[0]<<" "<<x[1]<<" $\n";
            // cout<<"#\n";rep(i,1,n){rep(j,1,n)cout<<e2[i][j]<<" ";cout<<"\n";}
        }
        T*=rate;
    }
    // cout<<"#\n";rep(i,1,n){rep(j,1,n)cout<<e2[i][j]<<" ";cout<<"\n";}
    int fn=0;
    rep(i,1,n)rep(j,i+1,n)fn+=e2[i][j];
    if(fn>ans){
        ans=fn;
        seq=sub;
    }
}
void dfs(int d,int last){
    if(d==k){
        tot.pb(tmp);
        return;
    }
    rep(i,last+1,n-(k-1-d)){
        tmp[d]=i;
        dfs(d+1,i);
    }
}
void starmap(int nn,int mm,int kk,int pp,arr u,arr v){
    // freopen("starmap.out","w",stdout);
    n=nn,m=mm,k=kk,p=pp;
    tot.clear();
    tmp.resize(k);
    dfs(0,0);
    memset(e,0,sizeof(e));
    rep(i,0,m-1)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    // rep(i,1,n){rep(j,1,n)cout<<e[i][j]<<" ";cout<<"\n";}
    ans=0;
    seq.clear();
    rep(i,1,n)rep(j,i+1,n)ans+=e[i][j];
    rep(i,1,30)sa();
    // cout<<ans<<" !\n";
    // for(int id:seq){
        // for(int x:tot[id])cout<<x<<" ";
        // cout<<'\n';
    // }
    report(ans);
    for(int id:seq)invert(tot[id]);
}