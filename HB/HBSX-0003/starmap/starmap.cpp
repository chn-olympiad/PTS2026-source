#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
void init(int c,int t){}
const int N=505,M=72*72/2;
int deg[N];
typedef bitset<M*2>bset;
bset S[M];
int lim;
vector<int>opt[M<<1];
int nw_ct;
bool insert(bset v){
    for(int i=lim-1;i>=0;i--)if(v[i]){
        if(S[i][i]){
            v^=S[i];
        }else{
            S[i]=v;
            return 1;
        }
    }
    return 0;
}
mt19937 rd(19302794);
vector<int>st[N];
bool G[N][N];
int n,k;
void chg(int a,int b,int c){
    deg[a]--,deg[b]--;
    deg[a]--,deg[c]--;
    if(G[b][c])deg[b]--,deg[c]--;
    else deg[b]++,deg[c]++,st[b].push_back(c),st[c].push_back(b);
    G[b][c]^=1;G[c][b]^=1;
    vector<int>vec({a,b,c});
    invert(vec);
}
int find(int x){
    while(!G[x][st[x].back()])st[x].pop_back();
    return st[x].back();
}
int esdeg[N];
int id[N][N];
int tmp[N];
int rk[N],pos[N];
vector<int>get_rd(){
    for(int i=1;i<=n;i++)tmp[i]=i;
    shuffle(tmp+1,tmp+1+n,rd);
    vector<int>res(k);
    for(int i=0;i<k;i++)res[i]=tmp[i+1];
    return res;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    ::n=n;
    ::k=k;
    int ans=0;
    memset(deg,0,sizeof(deg));
    memset(G,1,sizeof(G));
    for(int i:u)deg[i]++;
    for(int i:v)deg[i]++;
    for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=0;
    if(k&1){
        for(int i=1;i<=n;i++){
            if((n-1-deg[i])&1)ans+=n-2,esdeg[i]=n-2;
            else ans+=n-1,esdeg[i]=n-1;
        }
        ans/=2;
    }else{
        ans=n*(n-1)/2;
        for(int i=1;i<=n;i++)esdeg[i]=n-1;
    }
    if(!((k*(k-1)/2)&1)){
        if((ans-m)&1){
            if(ans==n*(n-1)/2&&(k&1)){
                ans-=3;
                esdeg[1]-=2,esdeg[2]-=2,esdeg[3]-=2;
            }else{
                int mx=0,ct=0;
                for(int i=1;i<=n;i++)mx=max(mx,esdeg[i]),ct+=(esdeg[i]==n-1);
                if(!(k&1)){
                    if(mx==n-2){
                        esdeg[1]--,esdeg[2]--;
                    }else if(ct==1){
                        for(int i=1;i<=n;i++)if(esdeg[i]==n-2){
                            esdeg[i]--;
                            break;
                        }
                        for(int i=1;i<=n;i++)if(esdeg[i]==n-1)esdeg[i]--;
                    }else{
                        for(int i=1;i<=n;i++)if(esdeg[i]==n-1){
                            esdeg[i]--;
                            break;
                        }
                        for(int i=1;i<=n;i++)if(esdeg[i]==n-1){
                            esdeg[i]--;
                            break;
                        }
                    }
                }else{
                    for(int i=1;i<=n;i++)if(esdeg[i]==mx){
                        esdeg[i]-=2;
                        break;
                    }
                }
                ans--;
            }
        }
    }
    report(ans);
    if(k==3){
        queue<int>q;
        memset(deg,0,sizeof(deg));
        for(int i=1;i<=n;i++)st[i].clear();
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i^j)if(G[i][j]){
            deg[i]++;
            st[i].push_back(j);
        }
        for(int i=1;i<=n;i++)if(deg[i]>=2)q.push(i);
        while(q.size()){
            int x=q.front();q.pop();
            if(deg[x]<2)continue;
            int a=find(x);
            G[x][a]=G[a][x]=0;
            int b=find(x);
            G[x][b]=G[b][x]=0;
            chg(x,a,b);
            if(deg[x]>=2)q.push(x);
            if(deg[a]>=2)q.push(a);
            if(deg[b]>=2)q.push(b);
        }
        return;
    }
    if(n<=70){
        bset ret;
        int cur=0;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)id[i][j]=id[j][i]=cur++;
        lim=n*(n-1)/2;
        for(int i=0;i<lim;i++)S[i].reset();
        ret.reset();
        for(int i=1;i<=n;i++)rk[i]=i;
        sort(rk+1,rk+1+n,[](int x,int y){return esdeg[x]>esdeg[y];});
        for(int i=1;i<=n;i++)pos[rk[i]]=i;
        for(int i=0;i<m;i++)ret[id[u[i]][v[i]]]=1;
        for(int i=1;i<=n;i++)if(esdeg[rk[i]]){
            int x=rk[i];
            int w=esdeg[rk[i+esdeg[x]]];
            assert(w);
            for(int j=i+1;j<=n;j++)if(esdeg[rk[j]]>w){
                esdeg[rk[j]]--;
                ret.flip(id[x][rk[j]]);
                esdeg[x]--;
            }
            for(int j=n;j>=1;j--)if(esdeg[rk[j]]==w&&esdeg[x]){
                esdeg[rk[j]]--;
                ret.flip(id[x][rk[j]]);
                esdeg[x]--;
            }
        }
        nw_ct=lim;
        while(1){
            auto vec=get_rd();
            bset nw;nw.reset();
            for(int i=0;i<k;i++)for(int j=i+1;j<k;j++)nw[id[vec[i]][vec[j]]]=1;
            nw[nw_ct]=1;
            if(insert(nw)){
                opt[nw_ct]=vec;
                nw_ct++;
                bset tmp=ret;
                bool fl=1;
                for(int i=lim-1;i>=0;i--)if(tmp[i]){
                    if(S[i][i])tmp^=S[i];
                    else{
                        fl=0;
                        break;
                    }
                }
                if(fl){
                    for(int i=lim;i<nw_ct;i++)if(tmp[i])invert(opt[i]);
                    return;
                }
            }
        }
        return;
    }
}