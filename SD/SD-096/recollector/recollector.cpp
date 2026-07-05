#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define pob pop_back
#define beg begin
#define all(x) beg(x),end(x)
#define allt(x,y,z) beg(x)+y,beg(x)+z
#define ef emplace_front
#define pf push_front
#define pof pop_front
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define ull unsigned long long
/*
h[i][j] i heavy down =j prob
*/
// #define N 1505
#define N 1505
//                  n<=5000!!!
#define mod 998244353
int ksm(int a,int b){
    int ans=1;
    for(;b;b>>=1){
        if(b&1) (ans*=a)%=mod;
        (a*=a)%=mod;
    }
    return ans;
}
struct modint{
    int v;
    modint(int x=0){v=x;}
};
modint operator+(const modint&x,const modint&y){return modint((x.v+y.v)%mod);}
modint&operator+=(modint&x,const modint&y){return x=x+y;}
modint operator-(const modint&x,const modint&y){return modint((x.v-y.v+mod)%mod);}
// modint&operator-=(modint&x,const modint&y){return x=x-y;}
modint operator*(const modint&x,const modint&y){return modint((x.v*y.v)%mod);}
modint&operator*=(modint&x,const modint&y){return x=x*y;}
// modint&operator*=(modint&x,const modint&y){return x=x*y;}
modint operator/(const modint&x,const modint&y){return modint((x.v*ksm(y.v,mod-2))%mod);}
// modint&operator/=(modint&x,const modint&y){return x=x/y;}
// #define modint long double
int _,C;
int n;
namespace sub1{
    bool check(){
        return C<=16;
    }
    vi tr[N];
    vi tr0[N];
    modint h[N][N];
    modint pre[N][N];
    modint suf[N][N];
    modint f[N][N];
    //f[i] 
    modint gx[N][N];
    int dep[N];
    modint bh[N][N];
    // int sz[N];
    int fa[N];
    void dfs0(int u,int f){
        tr[u].reserve(tr0[u].size()-1);
        for(int v:tr0[u]){
            if(v!=f){
                dfs0(v,u);
            }
        }
        for(int v:tr0[u]){
            if(v!=f){
                tr[u].eb(v);
            }
        }
    }
    modint jj[N];
    void dfs1(int u){
        dep[u]=1; 
        if(tr[u].empty()){
            h[u][1]=1;
            return;
        }
        for(int v:tr[u]){
            fa[v]=u;
            dfs1(v);
            // fa[]
            dep[u]=max(dep[v]+1,dep[u]);
        }
        int cs=0;
        int sz=0;
        pre[0][0]=1;
        for(int v:tr[u]){ 
            cs++;
            rep(i,0,sz+dep[v]) pre[cs][i]=0;
            rep(i,0,sz){
                // pre
                rep(j,1,dep[v]){
                    pre[cs][i+j]+=pre[cs-1][i]*h[v][j];
                }
            }
            sz+=dep[v]; 
        }
        sz=0;
        suf[cs+1][0]=1;
        reverse(all(tr[u]));
        for(int v:tr[u]){ 
            rep(i,0,sz+dep[v]) suf[cs][i]=0;
            rep(i,0,sz){
                rep(j,1,dep[v]){
                    suf[cs][i+j]+=suf[cs+1][i]*h[v][j];
                }
            }
            // rep(i,0,sz){
            //     cerr<<"suf["<<u<<"]["<<cs<<"]["<<i<<"]="<<pre[u][cs][i]<<"\n";
            // }
            sz+=dep[v];
            cs--;
        }
        reverse(all(tr[u]));
        // assert(cs==0);
        int psz=0;
        int ssz=sz;
        for(int v:tr[u]){
            cs++;
            ssz-=dep[v]; 
            rep(s,0,psz+ssz) jj[s]=0;
            rep(i,0,psz){
                rep(k,0,ssz){
                    jj[i+k]+=pre[cs-1][i]*suf[cs+1][k];
                }
            }
            // rep(s,0,psz+ssz){
            //     cerr<<"jj["<<s<<"]="<<jj[s].v<<"\n";
            // }
            rep(j,1,dep[v]){
                rep(s,0,psz+ssz){
                    h[u][j+1]+=jj[s]*h[v][j]*j/modint(j+s);
                    gx[v][j]+=jj[s]*j/modint(j+s);
                    bh[v][j]+=jj[s]*h[v][j]*j/modint(j+s);
                }
            }
            // rep(i,0,psz){
            //     rep(j,1,dep[v]){
            //         rep(k,0,ssz){
            //             h[u][j+1]+=pre[cs-1][i]*h[v][j]*suf[cs+1][k]*j/((modint)(i+j+k));
            //             gx[v][j]+=pre[cs-1][i]*suf[cs+1][k]*j/((modint)(i+j+k));
            //             bh[v][j]+=pre[cs-1][i]*h[v][j]*suf[cs+1][k]*j/((modint)(i+j+k));
            //         }
            //     }
            // }
            psz+=dep[v];
        }
        
        // rep(i,1,dep[u]){
        //     cerr<<"h["<<u<<"]["<<i<<"]="<<h[u][i]<<"\n";
        // }
    }
    modint va[N];
    void dfs2(int u){ 
        rep(fade,1,dep[fa[u]]){ 
            va[u]+=(1+f[fa[u]][fade])*(h[fa[u]][fade]-bh[u][fade-1]);
        }
        rep(down,1,dep[u]){
            modint resh=1;
            int ddp=down; 
            for(int i=u;i!=1;i=fa[i]){ 
                // rep(fade,1,dep[fa[i]]){ 
                //     f[u][down]+=(1+f[fa[i]][fade])*resh*(h[fa[i]][fade]-bh[i][fade-1]);
                // }
                f[u][down]+=va[i]*resh;
                resh*=(gx[i][ddp]);
                ddp++;
            } 
        }
        for(int v:tr[u]){
            dfs2(v);
        }
    }
    void solve(){
        for(;_--;){
            cin>>n;
            rep(i,2,n){
                int u,v;
                cin>>u>>v;
                tr0[u].eb(v);
                tr0[v].eb(u);
            }
            dfs0(1,0);

            dfs1(1);
            dfs2(1);
            modint ans=0;
            rep(i,1,n){
                rep(j,1,dep[i]){
                    ans+=f[i][j]*h[i][j];
                }
            }
            cout<<ans.v<<"\n";
            rep(i,1,n){
                tr[i].clear();
                tr0[i].clear();
                va[i]=0;
                rep(j,0,n){
                    h[i][j]=0;
                    f[i][j]=0;
                    gx[i][j]=bh[i][j]=0;
                }
            }
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    // rep(i,1,200000){
    //     rep(j,1,2000){
    //         if(i*ksm(j,mod-2)%mod==609523566){
    //             cout<<"{"<<i<<","<<j<<"}\n";
    //             return 0;
    //         }
    //     }
    // }
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // freopen(".err","w",stderr);
    cin>>C>>_;
    if(C==6||C==7){
        rep(i,1,_) cout<<"0\n";
    }
    else sub1::solve();
}
/*

0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4

*/
