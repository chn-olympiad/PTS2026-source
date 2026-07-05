#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
#define fo(i,a,b) for(int i=a;i<=b;i++)
#define re(i,a,b) for(int i=a;i>=b;i--)
void init(int c, int t) {
    return;
}
const int N=510,M=10010;
int nn,mx,K,ok,pp[M];
bitset<N> idt[M];
bitset<M> t[M],tmp,it[M];
int to(int u,int v){
    u--,v--;
    if(u>v)swap(u,v);
    return v*(v-1)/2+u;
}
void out(bitset<M> x){
    fo(i,0,mx){
        cerr<<x[i];
    }
    cerr<<'\n';
}
int insert(bitset<M> tt){
    bitset<M> tmpit=0;
    fo(i,0,mx){
        if(tt[i]){
            if(!t[i][i]){
                t[i]=tt;
                tmpit[i]=1;
                it[i]=tmpit;
                ok++;
                return i;
            }else{
                tmpit^=it[i];
                tt^=t[i];
            }
        }
    }
    return -1;
}
void upd(){
    re(i,mx,0){
        int idx=-1;
        re(j,mx,0){
            if(t[j][i]){
                idx=j;
                break;
            }
        }
        if(idx==-1)continue;
        fo(j,0,mx){
            if(j==idx)continue;
            if(t[j][i]){
                t[j]^=t[idx];
            }
        }
    }
}
int a[N];
void dfs(int x){
    if(ok==mx+1)return;
    if(x==K+1){
        bitset<M> now;
        fo(i,1,K){
            fo(j,i+1,K){
                now[to(a[i],a[j])]=1;
            }
        }
        int x=insert(now);
        if(x!=-1){
            fo(i,1,K){
                idt[x][a[i]-1]=1;
            }
            /*
            fo(i,1,K){
                cerr<<a[i]<<' ';
            }
            cerr<<'\n';
            */
        }
        return;
    }
    fo(i,a[x-1]+1,nn){
        a[x]=i;
        dfs(x+1);
    }
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    nn=n;
    mx=n*(n-1)/2-1;
    tmp=0;
    K=k;
    fo(i,0,mx)t[i]=0,idt[i]=0;
    fo(i,0,m-1){
        tmp[to(u[i],v[i])]=1;        
    }
    ok=0;
    dfs(1);
    //cerr<<'!'<<n<<' '<<k<<'\n';
    //cerr<<' '<<mx<<' '<<ccc<<'\n';
    /*
    fo(i,0,mx)out(t[i]);
    upd();
    fo(i,0,mx)out(t[i]);
    fo(j,0,mx){
    fo(i,0,mx){
        if(t[i][i]){
            if(tmp.count()<(tmp^t[i]).count()){
                tmp^=t[i];
            }
        }
    }
    }
    */
    mt19937 rd(random_device{}());
    fo(i,0,mx)pp[i]=i;
    int ans=m;
    bitset<M> ot=0;
    int lim=200;
    while(lim--){
        shuffle(pp,pp+mx+1,rd);
        bitset<M> now=tmp,qq=0;
        fo(i,0,mx){
            int x=pp[i];
            if(t[x][x]&&!now[x]){
                now^=t[x];
                qq^=it[x];
            }
            int ss=now.count();
            if(ss>ans){
                ans=ss;
                ot=qq;
            }
        }
    }
    report(ans);
    fo(i,0,mx){
        if(ot[i]){
           // cerr<<i<<'\n';
            vector<int> toout;
            fo(j,0,n-1){
                if(idt[i][j]){
                    toout.push_back(j+1);
                }
            }
            invert(toout);
        }
    }
}
