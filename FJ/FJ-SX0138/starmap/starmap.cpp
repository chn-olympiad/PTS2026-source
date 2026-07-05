#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return ;
}
int mp[20][20],cn[500010],st[20],K;
bool check(){
    int res=0,rres=0;
    for(int i=1;i<=K;i++){
        for(int j=i+1;j<=K;j++){
            res+=mp[st[i]][st[j]];
            rres+=(mp[st[i]][st[j]]^1);
        }
    }
    return res<rres;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    K=k;
    memset(mp,0,sizeof(mp));
    for(int i=0;i<m;i++)mp[u[i]][v[i]]=1;
    int q=0;
    for(int i=0;i<(1<<n);i++){
        if(__builtin_popcount(i)==K)cn[++q]=i;
    }
    while(p){
        int ok=0;
        for(int i=1;i<=q;i++){
            int tot=0;
            for(int j=0;j<n;j++){
                if((cn[i]>>j)&1)st[++tot]=j+1;
            }
            if(check()){
                p--;
                ok=1;
                vector<int> vec;
                for(int i=1;i<=K;i++)vec.push_back(st[i]);
                invert(vec);
                for(int i=1;i<=K;i++){
                    for(int j=1;j<=K;j++){
                        if(i==j)continue;
                        mp[st[i]][st[j]]^=1;
                    }
                }
            }
        }
        if(!ok)break;
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++)ans+=mp[i][j];
    }
    report(ans);
}