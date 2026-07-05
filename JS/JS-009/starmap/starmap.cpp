#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
void init(int cid,int Tc){

}
int vis[505][505],deg[505];
namespace k3{
    void solve(int n,int m,int k,int p,vector<int>U,vector<int>V){
    assert(k==3);
    int sum=0;
    for(int i=1;i<=n;i++)sum+=(deg[i]%2!=(n-1)%2);
    report(n*(n-1)/2-sum/2);
    int fl;
    do{
        fl=0;
        for(int i=1;i<=n;i++)if(deg[i]<=n-3){
            int u=-1,v=-1;
            for(int j=1;j<=n;j++)if(j!=i && !vis[i][j]){
                if(u==-1)u=j;
                else v=j;
            }
            vis[u][i]=vis[v][i]=vis[i][u]=vis[i][v]=1;
            deg[i]+=2,deg[u]++,deg[v]++;
            if(vis[u][v]){
                vis[u][v]=vis[v][u]=0;
                deg[u]--,deg[v]--;
            }
            else{
                vis[u][v]=vis[v][u]=1;
                deg[u]++,deg[v]++;
            }
            invert({i,u,v});
            fl=1;
            // printf("* %d %d\n",vis[2][3],vis[3][2]);
        }
    }
    while(fl);
}}
namespace n18{
    typedef bitset<160>st;
    int n;
    int id[25][25],fin[25][25];
    pair<int,int>di[255];
    st c[166],cp[166];
    int fr[166];
    void ins(st val,int F){
        st tmp=0;
        for(int i=155;i>=0;i--){
            if(val[i]){
                if(!c[i].any()){
                    c[i]=val;
                    fr[i]=F;
                    tmp.flip(i);
                    cp[i]=tmp;
                    // printf("ok\n");
                    // output(val);
                    return;
                }
                val^=c[i];
                tmp^=cp[i];
            }
        }
    }
    bool check(st val){
        // printf("check %lld\n",val);
        st tmp=0;
        for(int i=155;i>=0;i--){
            if(val[i]){
                if(c[i].any())val^=c[i],tmp^=cp[i];
                else return 0;
            }
        }
        for(int i=0;i<=155;i++)if(tmp[i]){
            vector<int>vt;
            for(int j=1;j<=n;j++)if((1<<j)&fr[i])vt.push_back(j);
            invert(vt);
        }
        return 1;
    }
    void solve(int n,int m,int k,int p,vector<int>U,vector<int>V){
        n18::n=n;
        memset(c,0,sizeof(c));
        int cnt=0;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
            id[i][j]=++cnt;
            id[j][i]=cnt;
            di[cnt]={i,j};
        }
        for(int i=0;i<(2<<n);i+=2)if(__builtin_popcount(i)==k){
            st val=0;
            for(int u=1;u<=n;u++)for(int v=u+1;v<=n;v++)if(((1<<u)&i) && ((1<<v)&i))val.flip(id[u][v]);
            ins(val,i);
        }
        st qwq;
        qwq.reset();
        for(int i=1;i<=cnt;i++)qwq.flip(i);
        if(k%4==2);
        else if(k%4==0){
            if(m%2!=(n*(n-1)/2)%2)qwq.flip(1);
        }
        else{
            int lst=-1,lu=-1,lv=-1;
            for(int i=1;i<=n;i++){
                if(deg[i]%2!=(n-1)%2){
                    if(lst==-1)lst=i;
                    else{
                        qwq.flip(id[lst][i]);
                        lu=lst,lv=i;
                        lst=-1;
                    }
                }
            }
            if(k%4==1){
                if(m%2!=qwq.count()%2){
                    if(lu==-1){
                        qwq.flip(id[1][2]);
                        qwq.flip(id[2][3]);
                        qwq.flip(id[1][3]);
                    }
                    else{
                        int c=1;
                        while(c==lu || c==lv)c++;
                        qwq.flip(id[c][lu]);
                        qwq.flip(id[c][lv]);
                        qwq.flip(id[lu][lv]);
                    }
                }
            }
        }
        // for(int i=1;i<=cnt;i++)cout<<(int)qwq[i];
        // cout<<endl;
        // report(qwq.count());
        for(int i=0;i<m;i++)qwq.flip(id[U[i]][V[i]]);
        check(qwq);
    }
}
void starmap(int n,int m,int k,int p,vector<int>U,vector<int>V){
    memset(vis,0,sizeof(vis));
    memset(deg,0,sizeof(deg));
    for(int i=0;i<m;i++)vis[U[i]][V[i]]=vis[V[i]][U[i]]=1;
    for(int i=0;i<m;i++)deg[U[i]]++,deg[V[i]]++;
    if(k==3){
        k3::solve(n,m,k,p,U,V);
        return;
    }
    int sum=0;
    for(int i=1;i<=n;i++)if(k%2==1 && deg[i]%2!=(n-1)%2)sum++;
    int ans=n*(n-1)/2-sum/2;
    if(ans%2!=m%2 && (k*(k-1)/2)%2==0)ans--;
    int all0=1;
    for(int i=1;i<=n;i++)if(deg[i]%2!=(n-1)%2)all0=0;
    if(k%4==1 && m%2!=(n*(n-1)/2)%2 && all0)ans=min(ans,n*(n-1)/2-3);
    report(ans);
    if(n<=18){
        n18::solve(n,m,k,p,U,V);
        return;
    }
}