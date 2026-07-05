#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
typedef long long ll;
const int mod=998244353;

int op=0;
void init(int c, int t){
    op=c;
}
int ed[505][505];
void rev(vector<int>rv){
    sort(rv.begin(),rv.end());
    for(int i=0;i<rv.size();i++){
        // cout<<rv[i]<<" ";
        for(int j=0;j<i;j++){
            ed[rv[j]][rv[i]]^=1;
        }
    }
    // cout<<rv.size()<<endl;
    invert(rv);
}
int K,N;vector<int>vtt;
int vis[1000005];
void dfs(int x,int lst){
    if(x==K){
        int cst=0;
        vector<int>vt=vtt;
        sort(vt.begin(),vt.end());
        for(int i=0;i<vt.size();i++){
            // cout<<vtt[i]<<" ";
            for(int j=0;j<i;j++){
                if(ed[vt[j]][vt[i]])cst--;
                else cst++;
            }
        }
        // cout<<endl;
        if(cst>=0){
            rev(vt);
        }
        return;
    }
    vector<int>ss;
    for(int i=1;i<=N;i++)ss.push_back(i);
    random_shuffle(ss.begin(),ss.end());
    for(auto i:ss){
        if(!vis[i]){
            vis[i]=1;
            vtt[x]=i;
            dfs(x+1,i);
            vis[i]=0;
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    K=k;N=n;
        memset(ed,0,sizeof(ed));
        for(int i=0;i<m;i++){
            if(u[i]>v[i])swap(u[i],v[i]);
            ed[u[i]][v[i]]=1;
        }
    if(k==3){
        for(int I=1;I<=10;I++){
            
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(ed[i][j]==0){
                        for(int k=j+1;k<=n;k++){
                            if(ed[i][j]+ed[i][k]+ed[j][k]==0){
                                vector<int>vt;
                                vt.clear();
                                vt.push_back(i);
                                vt.push_back(j);
                                vt.push_back(k);
                                rev(vt);
                                break;
                            }
                        }  
                    }
                }
            }
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    for(int k=j+1;k<=n;k++){
                        if(ed[i][j]+ed[i][k]+ed[j][k]<=1){
                            vector<int>vt;
                            vt.clear();
                            vt.push_back(i);
                            vt.push_back(j);
                            vt.push_back(k);
                            rev(vt);
                        }  
                    }
                }
            }
        }
        int ans=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                ans+=ed[i][j];
        report(ans);
    }
    else{
        vtt.clear();
        for(int i=1;i<=k;i++){
            vtt.push_back(0);
        }
        for(int I=1;I<=n*n;I++){
            dfs(0,0);
        }
        int ans=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                ans+=ed[i][j];
        report(ans);

    }
}