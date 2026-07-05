
#include "starmap.h"
#include<bits/stdc++.h>
#define vi vector<int>
#define pii pair<int,int>
#define F first
#define S second
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
// #define int long long
using namespace std;
// const int MOD=998244353,INF=10000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
// void FIO(string s=""){
//     freopen((s+".in").c_str(),"r",stdin);
//     freopen((s+".out").c_str(),"w",stdout);
// }
int pid;
void init(int c,int t){
    pid=c;
}
const int C=80,M=C*(C-1)/2;
bitset<M>bs[M],bs2[M];
int op[C][C];
pii id[M];
void pre(int n){
    rep(i,M)bs[i].reset(),bs2[i].reset();
    int m=0;
    rep(i,n)rept(j,i+1,n){
        op[i][j]=m;
        id[m++]={i,j};
    }
    rep(i,n)rept(j,i+1,n){
        bitset<M>tmp,tmp2;
        tmp2[op[i][j]]=1;
        int c=0;
        rep(x,n)rept(y,x+1,n){
            if(x!=i&&x!=j&&y!=i&&y!=j)tmp[op[x][y]]=1;
        }
        rep(x,m)if(tmp[x]){
            if(!bs[x][x]){
                bs[x]=tmp;
                bs2[x]=tmp2;
                break;
            }
            tmp^=bs[x];
            tmp2^=bs2[x];
        }
    }
    rep(i,m)if(bs[i][i]){
        rep(j,i)if(bs[j][i]){
            bs[j]^=bs[i];
            bs2[j]^=bs2[i];
        }
    }
    rep(i,m)if(!bs[i][i]){
        // cout<<"NE "<<id[i].F<<" "<<id[i].S<<"\n";
    }
    // rep(i,m)cout<<bs[i]<<"\n";
    // cout<<"\n\n";
    // rep(i,m)cout<<bs2[i]<<"\n";
}
const int N=505;
vi v[N];
int tp;
bitset<N>ed[N];
vector<vi>ans;
void calc(vi v){
    if(!tp)re;
    tp--;
    bitset<N>tmp;
    for(int i:v)tmp[i]=1;
    for(int i:v)ed[i]^=tmp,ed[i][i]=0;
    // cout<<"INV ";for(int i:v)cout<<i<<" ";cout<<"\n";
    for(int &i:v)i++;
    ans.pb(v);
}
int ok[N][N];
void FLIP(int x,int y){
    ed[x].flip(y);
    ed[y].flip(x);
}
void ADD(int x,int y){
    ok[x][y]^=1;ok[y][x]^=1;
}
void calc2(int k){
    int n=k+2;
    rep(i,n)rep(j,n)ok[i][j]=0;
    int tf=0;
    for(int i=n-1;i>=3;i--){
        vi vv;
        rep(j,i)if(!ed[i][j])vv.pb(j);
        rep(j,sz(vv)/2){
            int x=vv[j*2],y=vv[j*2+1];
            int z=0;while(z==x||z==y)z++;
            FLIP(i,x);
            FLIP(x,z);
            FLIP(z,y);
            FLIP(y,i);
            ADD(i,x);
            ADD(x,z);
            ADD(z,y);
            ADD(y,i);
        }
        if(sz(vv)%2){
            int x=vv.back();
            // if(k%4==0){
                int z=0;while(z==x)z++;
                rep(j,n)if(j!=i&&j!=x&&j!=z){
                    ADD(j,i);
                    ADD(j,z);
                }
                FLIP(i,x);
                FLIP(x,z);
            // }
            // else{
            //     rep(j,n)if(j!=i&&j!=x){
            //         ADD(j,i);
            //         ADD(j,x);
            //     }
            //     FLIP(i,x);
            // }
        }
    }
    if(k%4==3){
        if(!ed[0][1]){
            rep(i,k+1)rept(j,i+1,k+1)if(j>=3){
                ADD(i,j);
            }
            FLIP(0,1);
            FLIP(0,2);
            FLIP(1,2);
        }
    }
    if(k%4==0){
        if(!ed[0][1]){
            rept(i,3,n){
                ADD(0,i);
                ADD(2,i);
            }
            FLIP(0,1);
            FLIP(1,2);
        }
        if(!ed[1][2]){
            rept(i,3,n){
                ADD(0,i);
                ADD(1,i);
            }
            FLIP(0,2);
            FLIP(2,1);
        }
    }
    if(k%4==2){
        if(!ed[0][1]){
            rep(i,n)rept(j,i+1,n)if(i!=0&&i!=1&&j!=0&&j!=1){
                ADD(i,j);
            }
            FLIP(0,1);
        }
        if(!ed[0][2]){
            rep(i,n)rept(j,i+1,n)if(i!=0&&i!=2&&j!=0&&j!=2){
                ADD(i,j);
            }
            FLIP(0,2);
        }
        if(!ed[1][2]){
            rep(i,n)rept(j,i+1,n)if(i!=1&&i!=2&&j!=1&&j!=2){
                ADD(i,j);
            }
            FLIP(1,2);
        }
    }
    rep(i,n)rept(j,i+1,n)if(ok[i][j]){
        vi vv;
        rep(k,n)if(k!=i&&k!=j)vv.pb(k);
        calc(vv);
    }
    for(auto i:ans)invert(i);
}
void starmap(int n,int m,int k,int p,vi vx,vi vy){
    // de(k);
    tp=p;
    ans.clear();
    rep(i,n)v[i].clear(),ed[i].reset();
    rep(i,m){
        int x=vx[i],y=vy[i];x--;y--;
        v[x].pb(y);v[y].pb(x);
        ed[x][y]=ed[y][x]=1;
    }
    int dl=0;
    vector<pii>vp;
    if(k%2){
        vi vv;
        rep(i,n)if((n-1-sz(v[i]))%2)vv.pb(i);
        rep(i,sz(vv)/2){
            int x=vv[i*2],y=vv[i*2+1];
            vp.pb({x,y});
        }
        if(k%4==1){
            if((n*(n-1)/2-m-sz(vp))%2){
                if(sz(vp)){
                    pii p=vp.back();vp.erase(vp.end()-1);
                    int x=0;
                    while(x==p.F||x==p.S)x++;
                    vp.pb({x,p.F});
                    vp.pb({x,p.S});
                }
                else{
                    vp={{0,1},{1,2},{0,2}};
                }
            }
        }
    }
    else if((k*(k-1)/2)%2==0){
        dl=(n*(n-1)/2-m)%2;
        if(dl)vp.pb({0,1});
    }
    dl=sz(vp);
    // for(pii p:vp)cout<<"F "<<p.F<<" "<<p.S<<"\n";
    for(pii p:vp){
        ed[p.F].flip(p.S);
        ed[p.S].flip(p.F);
    }
    // pre(k+2);
    for(int i=n-1;i>=k+2;i--){
        vi ve(i,0);
        int cnt=0;
        rep(j,i)if(!ed[j][i])ve[j]=1,cnt++;
        if(cnt%2&&k%2==0){
            vi vv;
            rep(j,i)if(ve[j])vv.pb(j);
            rep(j,i)if(!ve[j])vv.pb(j);
            vv.resize(k-1);
            for(int j:vv)ve[j]^=1;
            vv.pb(i);
            calc(vv);
        }
        vi vv;
        rep(j,i)if(ve[j])vv.pb(j);
        rep(tt,sz(vv)/2){
            int x=vv[tt*2],y=vv[tt*2+1];
            vi vvv;
            rep(j,i)if(j!=x&&j!=y)vvv.pb(j);
            vvv.resize(k-2);vvv.pb(i);
            vvv.pb(x);calc(vvv);
            vvv[k-1]=y;calc(vvv);
        }
    }
    // cout<<"EEE\n";
    report(n*(n-1)/2-dl);
    // if(k>70)re;

    calc2(k);re;

    bitset<M>tmp,tmp2;
    rep(i,k+2)rept(j,i+1,k+2)if(!ed[i][j]){
        tmp[op[i][j]]=1;
    }
    rep(i,M)if(tmp[i]&&bs[i][i]){
        tmp^=bs[i];tmp2^=bs2[i];
    }
    // cout<<tmp<<"\n"<<tmp2<<"\n";
    rep(i,M)if(tmp2[i]){
        int x=id[i].F,y=id[i].S;
        vi vv;
        rep(j,k+2)if(j!=x&&j!=y)vv.pb(j);
        calc(vv);
    }
    for(auto i:ans)invert(i);
    // rep(i,n)rept(j,i+1,n)if(!ed[i][j])cout<<"E "<<i<<" "<<j<<"\n";
}