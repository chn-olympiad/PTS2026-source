#include "starmap.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;
}
int G[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    std::random_device rd;
    std::mt19937 rnd(rd());
    std::uniform_int_distribution<int>dis(0,505);
    int st=clock();
    if(k==3){
        int cnt_e=m;
        memset(G,0,sizeof(G));
        for(int i=0;i<m;i++)G[u[i]][v[i]]=G[v[i]][u[i]]=1;
        std::vector<std::vector<int> >vct;
        for(int i=2;i<=n;i++)for(int j=i+1;j<=n;j++)if(G[i][j]==0){
            G[i][j]=1;G[1][i]=1-G[1][i];G[1][j]=1-G[1][j];
            std::vector<int>nw;
            nw.push_back(1);nw.push_back(i);nw.push_back(j);
            vct.push_back(nw);
            cnt_e++;
            if(G[1][i]==0)cnt_e--;
            else cnt_e++;
            if(G[1][j]==0)cnt_e--;
            else cnt_e++;
        }
        std::vector<int>pt0;
        for(int i=2;i<=n;i++)if(G[1][i]==0)pt0.push_back(i);
        for(int i=0;i+1<pt0.size();i+=2){
            cnt_e++;
            int x=pt0[i],y=pt0[i+1];
            // std::cout<<G[1][x]<<' '<<G[1][y]<<' '<<G[x][y]<<'\n';
            G[1][x]=1;G[1][y]=1;G[x][y]=0;
            std::vector<int>nw;
            nw.push_back(1);
            nw.push_back(x);
            nw.push_back(y);
            vct.push_back(nw);
        }
        report(cnt_e);
        for(int i=0;i<vct.size();i++)invert(vct[i]);
    }else if(n<=18){
        std::vector<std::vector<int> >vct;
        std::vector<std::vector<int> >ans;
        for(int i=0;i<m;i++)G[u[i]][v[i]]=1;
        for(int i=0;i<(1<<n);i++){
            if(__builtin_popcount(i)==k){
                std::vector<int>nw;
                for(int j=0;j<n;j++)if((i>>j)&1)nw.push_back(j+1);
                vct.push_back(nw);
            }
        }
        for(int i=0;i<p;i++){
            int mnind=-1,mn=1000000;
            for(int j=0;j<vct.size();j++){
                int nw_cnt=0;
                for(int x=0;x<k;x++)for(int y=x+1;y<k;y++)nw_cnt+=G[vct[j][x]][vct[j][y]];
                if(nw_cnt<mn){
                    mn=nw_cnt;
                    mnind=j;
                }
            }
            if(mn>k*(k-1)/2-mn)break;
            m-=mn;m+=k*(k-1)/2-mn;
            for(int x=0;x<k;x++)for(int y=x+1;y<k;y++){
                int a=vct[mnind][x],b=vct[mnind][y];
                G[a][b]=1-G[a][b];
            }
            ans.push_back(vct[mnind]);
        }
        report(m);
        for(int i=0;i<ans.size();i++)invert(ans[i]);
    }
}
