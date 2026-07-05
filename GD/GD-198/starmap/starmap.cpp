#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,s,t) for(int i=s;i<=t;++i)
#define dep(i,s,t) for(int i=s;i>=t;--i)
#define endl '\n'
#define pb push_back
#define fst first
#define scd second
#define file(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);

using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;

const int N=500+10;

int C;
void init(int c,int t){
    C=c;
}
int t[N][N];
struct sub1{
    struct _{
        int a,b,c;
    };
    int flg[N];
    void __solve(int n,int m,int k,int p){
        memset(flg,0,sizeof(flg));
        int ans=0;
        vector<_> ve;
        rep(ttttttt,1,n){
            int now=0;
            rep(i,1,n) if(!flg[i]){
                // cerr<<i<<endl;
                now=i;
                int cnt=0;
                rep(j,1,n) cnt+=t[i][j];
                if(cnt%2==0){
                    now=i;
                    break;
                }
            }
            // cerr<<now<<endl;
            int lst=0;
            rep(i,1,n) if(!flg[i]&&!t[now][i]&&i!=now){
                if(!lst) lst=i;
                else{
                    ve.pb({i,now,lst});
                    t[i][lst]^=1;t[lst][i]^=1;
                    t[now][i]^=1;t[now][lst]^=1;
                    t[i][now]^=1;t[lst][now]^=1;
                    lst=0;
                }
            }
            flg[now]=1;
            // rep(i,1,n) rep(j,1,n) cerr<<t[i][j]<<" \n"[j==n];
            // cerr<<endl;
        }
        rep(i,1,n)
            rep(j,i+1,n) ans+=t[i][j];
        // cerr<<ans;
        report(ans);
        for(auto i:ve){
            // cerr<<i.a<<' '<<i.b<<' '<<i.c<<endl;
            invert(vector<int>({i.a,i.b,i.c}));
        }
    }
};
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    memset(t,0,sizeof(t));
    rep(i,0,m-1) t[u[i]][v[i]]=t[v[i]][u[i]]=1;
    if(k==3){
        sub1 qwq;
        qwq.__solve(n,m,k,p);
        // cerr<<"OK";
    }


}
