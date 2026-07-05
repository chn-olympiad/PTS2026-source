#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
void init(int c,int t){
    return ;
}
const int maxn = 514;
int mp[maxn][maxn];
mt19937 rd(114514);
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    pair<int,vector<vector<int> > > Ans={m,{}};
    vector<vector<int>> opt;
    for(int S=0;S<(1<<n);S++){
        int cnt=0;
        for(int i=0;i<n;i++){
            if((1<<i)&S) cnt++;
        }
        if(cnt==k){
            vector<int> vec;
            for(int i=0;i<n;i++){
                if((1<<i)&S) vec.push_back(i+1);
            }
            opt.push_back(vec);
        }
    }
    p=min(p,n*(n-1)/2);
    for(int i=1;i<=100;i++){
        shuffle(opt.begin(),opt.end(),rd);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++) mp[i][j]=0;
        }
        for(int i=0;i<m;i++){   
            mp[u[i]][v[i]]=1;
        }        
        vector<vector<int>> Opt;
        int lst=m;
        for(vector<int> S:opt){
            if(Opt.size()==p) break;
            for(int t=0;t<S.size();t++){
                for(int w=t+1;w<S.size();w++){
                    mp[min(S[t],S[w])][max(S[t],S[w])]^=1;
                }
            }
            int res=0;
            for(int t=1;t<=n;t++){
                for(int w=t+1;w<=n;w++) res+=mp[t][w];
            }
            if(res>lst){
                Opt.push_back(S);
                Ans=max(Ans,{res,Opt});
                lst=res;
            }else{
                //撤销
                for(int t=0;t<S.size();t++){
                    for(int w=t+1;w<S.size();w++){
                        mp[min(S[t],S[w])][max(S[t],S[w])]^=1;
                    }
                }
            }
        }
    }
    report(Ans.first);
    for(vector<int> now:Ans.second) invert(now);
}