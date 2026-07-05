#include"starmap.h"
#include<iostream>
#include<cstdio>
#include<vector>
using namespace std;
void init(int c,int t){
    return ;
}
int n1,vis[6000],x[6000],lx,lst[6000],s;
bool b[600][600];
vector<pair<int,pair<int,int> > >ans;
vector<int>e[6000],ans1;
bool dfs1(int u,int fa,int rt){
    //cout<<"dfs:"<<u<<' '<<fa<<' '<<rt<<' '<<lx<<endl;
    //if(n1==7)cout<<"?";
    x[++lx]=u;
    if(lx>1&&u==rt)return 1;
    if(vis[u]){
        lx--;
        return 0;
    }
    vis[u]=1;
    for(int v=1;v<=n1;v++){
        if(v==u||b[u][v]||v==fa)continue;
        if(dfs1(v,u,rt))return 1;
    }
    lx--;
    return 0;
}
void dfs2(int u,int fa){
    //cout<<u<<' '<<b[u][1]<<' '<<b[1][u]<<endl;
    vis[u]=1;
    lst[u]=0;
    e[u].clear();
    for(int v=1;v<=n1;v++){
        if(v==u||b[u][v]||v==fa)continue;
        dfs2(v,u);
        if(lst[v]){
            ans.push_back(make_pair(u,make_pair(v,lst[v])));
            e[u].push_back(lst[v]);
        }
        else e[u].push_back(v);
    }
    for(int i=0,j=1;j<e[u].size();i+=2,j+=2){
        ans.push_back(make_pair(u,make_pair(e[u][i],e[u][j])));
        //cout<<'+'<<u<<' '<<e[u][i]<<' '<<e[u][j]<<endl;
        s++;
    }
    if(e[u].size()&1)lst[u]=e[u][e[u].size()-1];
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    s=0;
    n1=n;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)b[i][j]=0;
    }
    for(int i=0;i<m;i++)b[u[i]][v[i]]=b[v[i]][u[i]]=1;
    ans.clear();
    //cout<<"OK"<<endl;
    for(int j=1;j<=n;j++)vis[j]=0;
    lx=0;
    for(int i=1;i<=n;i++){
        while(1){
            for(int j=1;j<=n;j++)vis[j]=0;
            lx=0;
            if(!dfs1(i,0,i)){
                //if(n1==7)cout<<"?"<<endl;
                break;
            }
            /*cout<<lx<<':'<<' ';
            for(int j=1;j<lx;j++)cout<<x[j]<<' ';
            cout<<endl;*/
            for(int j=2;j<lx-1;j++){
                ans.push_back(make_pair(i,make_pair(x[j],x[j+1])));
                b[i][x[j]]^=1,b[x[j]][x[j+1]]^=1,b[x[j+1]][i]^=1;
                b[x[j]][i]^=1,b[x[j+1]][x[j]]^=1,b[i][x[j+1]]^=1;
            }
            /*for(int j1=1;j1<=n;j1++){
                for(int j2=1;j2<=n;j2++){
                    cout<<b[j1][j2]<<' ';
                }
                cout<<endl;
            }*/
        }
        //return ;
    }
    //cout<<"OK"<<endl;
    /*for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)cout<<b[i][j]<<' ';
        cout<<endl;
    }*/
    for(int i=1;i<=n;i++)vis[i]=0;
    for(int i=1;i<=n;i++){
        if(!vis[i]){
            //cout<<"DFS"<<i<<endl;
            dfs2(i,0);
            if(lst[i])s++;
        }
    }
    //cout<<"OK"<<endl;
    /*for(int i=1;i<=n;i++){
        cout<<i<<':'<<lst[i]<<',';
        for(int j:e[i])cout<<j<<' ';
        cout<<endl;
    }*/
    ans1.clear();
    for(int i=0;i<3;i++)ans1.push_back(0);
    //cout<<s<<endl;
    report(n*(n-1)/2-s);
    for(int i=0;i<ans.size();i++){
        ans1[0]=ans[i].first;
        ans1[1]=ans[i].second.first;
        ans1[2]=ans[i].second.second;
        //cout<<ans1[0]<<' '<<ans1[1]<<' '<<ans1[2]<<endl;
        invert(ans1);
    }
}
/*
cd /home/noilinux/FJ-SX0034/starmap
g++ grader.cpp starmap.cpp -o starmap.o -std=gnu++14 -O2 -static
./starmap.o

0 1
6 1 3 20
1 2

0 1
3 0 3 20
*/