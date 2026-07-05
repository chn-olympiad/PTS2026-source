#include<bits/stdc++.h>
#include "starmap.h"
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;

void init(int c, int t) {
    return;
}
const int N=505;
int e[N][N];

il void change3(int x,int y,int z){
    assert(x!=y&&x!=z);
    e[x][y]^=1,e[y][x]^=1,e[x][z]^=1,e[z][x]^=1,e[y][z]^=1,e[z][y]^=1;
}
il void change2(int x,int y,int z){
    assert(x!=y&&x!=z);
    e[x][y]^=1,e[y][x]^=1,e[x][z]^=1,e[z][x]^=1;
}
// #define B bitset<200>
// vector<B>upd;
// B edge;
// int nmx,kmx;
// vector<int>nd;
// il void dfs(int x){
//     if(x>nmx){
//         if(nd.size()!=kmx)return;
//         B b;b.reset();
//         for(int x:nd)for(int y:nd)if(x<y)b[e[x][y]]=1;
//         upd.eb(b);
//         return;
//     }
//     dfs(x+1);
//     if(nd.size()<kmx)nd.eb(x),dfs(x+1),nd.pop_back();
// }
il void upd(int x,int y){e[x][y]^=1,e[y][x]^=1;}
mt19937 rnd(random_device{}());
int dx[N],te[N][N];
il void sf(int n){
    forto(i,1,n)dx[i]=i;
    shuffle(dx+1,dx+n+1,rnd);
    forto(i,1,n)forto(j,1,n)te[i][j]=e[i][j];
    forto(i,1,n)forto(j,1,n)e[i][j]=te[dx[i]][dx[j]];
}
int ecnt[N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    memset(e,0,sizeof(e));
    if(k==2){
        report(n*(n-1)/2);
        forv(i,m)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        forto(i,1,n)forto(j,i+1,n)if(!e[i][j])invert(std::vector<int>{i,j});
        return;
    }else if(k==3){
        forto(i,1,n)forto(j,1,n)e[i][j]=1;
        forv(i,m)e[u[i]][v[i]]=e[v[i]][u[i]]=0;
        vector<vector<int>>op;
        forto(i,1,n){
            vector<int>t;
            forto(j,1,n)if(i!=j&&e[i][j])t.eb(j);
            for(int j=0;j+1<t.size();j+=2){
                change3(i,t[j],t[j+1]),op.eb(std::vector<int>{i,t[j],t[j+1]});
            }
        }
        // forto(i,1,n)forto(j,i+1,n)if(e[i][j])cerr<<i<<' '<<j<<'\n';
        int ans=0;
        forto(i,1,n)forto(j,i+1,n)if(!e[i][j])ans++;
        report(ans);
        forv(i,op.size())invert(op[i]);
        return;
    }
    forto(i,1,n)forto(j,1,n)e[i][j]=1;
    forv(i,m)e[u[i]][v[i]]=e[v[i]][u[i]]=0;
    sf(n);
    if(k%2==0){
        forto(i,1,n){
            vector<int>t;
            forto(j,1,n)if(i!=j&&e[i][j])t.eb(j);
            for(int j=0;j+1<t.size();j+=2){
                change2(i,t[j],t[j+1]);
            }
        }
        sf(n);
        int ans=0;
        forto(i,1,n)forto(j,i+1,n)if(!e[i][j])ans++;
        // cerr<<n*(n-1)/2-ans<<'\n';
        if(k<n-2){
            while(ans+2<=n*(n-1)/2)ans+=2;
            if((k*(k-1)/2)&1)ans=n*(n-1)/2;
        }
        // cerr<<ans<<'\n';
        report(ans);
    }else{
        forto(i,1,n)forto(j,1,n)if(i!=j&&e[i][j])forto(k,1,n)if(i!=k&&j!=k&&e[j][k]){
            forto(l,1,n)if(i!=l&&j!=l&&k!=l&&e[k][l]){
                e[i][j]^=1,e[j][i]^=1,e[j][k]^=1,e[k][j]^=1,e[k][l]^=1,e[l][k]^=1,e[l][i]^=1,e[i][l]^=1;
            }
        }
        int ans=0;
        // forv(__,1){
            sf(n);
            // forto(i,1,n){
            //     int c=0;
            //     forto(j,1,n)c+=(i!=j&&e[i][j]);
            //     cerr<<c<<' ';
            // }
            // cerr<<'\n';
            forto(rt,1,1){
                forv(__,2){
                forto(i,1,n)if(i!=rt){
                    vector<int>v;
                    forto(j,1,n)if(i!=j&&j!=rt&&e[i][j]&&!e[rt][j])v.eb(j);
                    while(v.size()>=2){
                        int a=v.back();v.pop_back();
                        int b=v.back();v.pop_back();
                        upd(a,i),upd(b,i),upd(a,rt),upd(b,rt);
                    }
                }
                forto(i,1,n){
                    int c=0;
                    forto(j,1,n)c+=(i!=j&&e[i][j]);
                    // cerr<<c<<' ';
                }
                // cerr<<'\n';
                forv(_,2){
                    forto(i,1,n){
                        vector<int>v;
                        forto(j,1,n)if(i!=j&&e[i][j])v.eb(j);
                        shuffle(v.begin(),v.end(),rnd);
                        while(v.size()>=4){
                            int a=v.back();v.pop_back();
                            int b=v.back();v.pop_back();
                            int c=v.back();v.pop_back();
                            int d=v.back();v.pop_back();
                            upd(a,i),upd(b,i),upd(c,i),upd(d,i),upd(a,b),upd(c,d);
                        }
                        while(v.size()>=3){
                            int a=v.back();v.pop_back();
                            int b=v.back();v.pop_back();
                            int c=v.back();v.pop_back();
                            int d=-1;
                            forto(j,1,n)if(j!=i&&!e[i][j]){
                                bool c=1;
                                forto(k,1,n)if(j!=k&&e[j][k]){c=0;break;}
                                if(c){d=j;break;}
                            }
                            if(d==-1)break;
                            upd(a,i),upd(b,i),upd(c,i),upd(d,i),upd(a,b),upd(c,d);
                        }
                    }
                }
                // forto(i,1,n){
                //     int c=0;
                //     forto(j,1,n)c+=(i!=j&&e[i][j]);
                //     cerr<<c<<' ';
                // }
                // cerr<<'\n';
                }
                int res=0;
                forto(i,1,n)forto(j,i+1,n)if(!e[i][j])res++;
                ans=max(ans,res);
            }
            // cerr<<'\n';
            forto(i,1,k)forto(j,i+1,k)e[i][j]^=1,e[j][i]^=1;
        // }
        report(ans);
    }
    // else if(n<=18){
    //     cerr<<"n<=18\n";
    //     nmx=n,kmx=k,edge.reset();
    //     vector<B>().swap(upd),nd.clear();
    //     int tot=0;
    //     forto(i,1,n)forto(j,i+1,n)e[i][j]=tot++;
    //     forv(i,m)edge[e[u[i]][v[i]]]=1;
    //     dfs(1);
    //     // cerr<<edge.count()<<'\n';
    //     while(1){
    //         bool ok=0;int cnt=edge.count();
    //         for(B& b:upd){
    //             if((edge^b).count()>cnt){
    //                 edge^=b;
    //                 ok=1;break;
    //             }
    //         }
    //         if(!ok)break;
    //     }
    //     report(edge.count());
    // }
}
/*
猜测: 任何状态都只需要 n(n-1)/2 步
忽略 2~n 两两连边，相当于 1 一次修改两个邻居

ABCD EBCD AEBC
e 1 0 0 1 0
d 1 0 0 0
c 0 1 0
b 0 0
a 0
  a b c d e

k 团 = k-2 团

只需处理 2,3,4


*/