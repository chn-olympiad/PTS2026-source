#include<bits/stdc++.h>
#include"starmap.h"
#define mp std::make_pair
#define pb push_back
void init(int c, int t){
    return;
}
int link[505][505];
std::vector<std::pair<int,std::pair<int,int> > >step;
void starmap(int n,int m,int kkk,int p,std::vector<int>u,std::vector<int>v){
    if(kkk==3){
        //std::cerr<<"CERR";
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                link[i][j]=0;
        for(int i=0;i<m;i++)
            link[u[i]][v[i]]=link[v[i]][u[i]]=1;
        step.clear();
        int ans=m;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                for(int k=j+1;k<=n;k++){
                    if(link[i][j]==0&&link[j][k]==0&&link[i][k]==0){
                        step.pb(mp(i,mp(j,k)));
                        ans+=3;
                        link[i][j]=1;link[j][i]=1;
                        link[j][k]=1;link[k][j]=1;
                        link[i][k]=1;link[k][i]=1;
                    }
                }
        int flg=1;
        while(flg){
            flg=0;
            for(int i=1;i<=n;i++)
                for(int j=1;j<=n;j++)
                    for(int k=1;k<=n;k++){
                            if(i==j||j==k||i==k)continue;
                            if(link[i][j]==1&&link[j][k]==0&&link[i][k]==0){
                                link[i][j]=0;link[j][i]=1;
                                link[j][k]=1;link[k][j]=1;
                                link[i][k]=1;link[k][i]=1;
                                flg=1;
                                step.pb(mp(i,mp(j,k)));
                                ans+=1;
                            }
                        }  
            for(int i=1;i<=n;i++)
                for(int j=i+1;j<=n;j++)
                    for(int k=j+1;k<=n;k++){
                        if(link[i][j]==0&&link[j][k]==0&&link[i][k]==0){
                            step.pb(mp(i,mp(j,k)));
                            ans+=3;
                            link[i][j]=1;link[j][i]=1;
                            link[j][k]=1;link[k][j]=1;
                            link[i][k]=1;link[k][i]=1;
                        }
                    }          
        }
        //std::cerr<<ans;
        report(ans);
        for(int i=0;i<step.size();i++)
            invert(std::vector<int>{step[i].first,step[i].second.first,step[i].second.second});
        return;
    }
}
