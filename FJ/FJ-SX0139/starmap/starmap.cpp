#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
const int N=505;
int cc;
vector<int> G[N];
int vis[N][N];
vector<vector<int> > vec;
void piece(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++) G[i].clear();
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) vis[i][j]=1;
    for(int i=0;i<m;i++){
        vis[u[i]][v[i]]=vis[v[i]][u[i]]=0;
    }
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++){
        if(vis[i][j]) /*cout<<i<<" to "<<j<<endl,*/G[i].push_back(j);
    }
    vec.clear();
    while(p--){
        //cout<<"p : "<<p<<endl;
        for(int i=1;i<=n;i++){
            //cout<<"i : "<<i<<endl;
            int x=-1,y=-1;
            while(!G[i].empty()&&x==-1){
                int o=G[i].back();G[i].pop_back();
                if(!vis[i][o]) continue;
                x=o;
            }
            while(!G[i].empty()&&y==-1){
                int o=G[i].back();G[i].pop_back();
                if(!vis[i][o]||x==o) continue;
                y=o;
            }
            if(~x) G[i].push_back(x);
            if(~y) G[i].push_back(y);
            if(x==-1||y==-1) continue;
            //cout<<i<<" and "<<x<<" and "<<y<<endl;
            vis[i][x]=vis[x][i]=0;
            vis[i][y]=vis[y][i]=0;
            vis[x][y]^=1,vis[y][x]^=1;
            if(vis[x][y]){
                G[x].push_back(y);
                G[y].push_back(x);
            }
            vector<int> v;v.clear();
            v.push_back(i),v.push_back(x),v.push_back(y);
            vec.push_back(v);
            break;
        }
    }
    int res=0;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) res+=vis[i][j];
    report(n*(n-1)/2-res/2);
    for(vector<int> v:vec) invert(v);
}
int popcount(int x){
    int res=0;
    while(x){
        res++;
        x&=(x-1);
    }
    return res;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    if(cc>=5&&cc<=7){piece(n,m,k,p,u,v);return;}
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vis[i][j]=0;
    for(int i=0;i<m;i++){
        vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
    }
    while(p--){
        for(int i=0;i<(1<<n);i++){
            if(popcount(i)!=k) continue;
            int res=0;
            for(int j=1;j<=n;j++) for(int k=j+1;k<=n;k++){
                if(((i>>j-1)&1)&&((i>>k-1)&1)){
                    if(vis[j][k]) res--;
                    else res++;
                }
            }
            //cout<<i<<" and "<<res<<endl;
            if(res>0){
                vector<int> v;v.clear();
                for(int j=1;j<=n;j++) if((i>>j-1)&1) v.push_back(j);
                //cout<<"v : ";for(int x:v) cout<<x<<" ";cout<<endl;
                vec.push_back(v);
                for(int j=1;j<=n;j++) for(int k=j+1;k<=n;k++){
                    if(((i>>j-1)&1)&&((i>>k-1)&1)) vis[j][k]^=1,vis[k][j]^=1;
                }
                break;
            }
        }
    }
    //for(int i=1;i<=n;i++,cout<<endl) for(int j=1;j<=n;j++) cout<<vis[i][j]<<" ";
    int res=0;
    for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) res+=vis[i][j];
    report(res);
    for(vector<int> v:vec) invert(v);
}
void init(int c,int t){
    cc=c;
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static