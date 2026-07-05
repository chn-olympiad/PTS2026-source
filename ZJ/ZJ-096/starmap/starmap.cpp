#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
const int N=505;
int mp[N][N];
int b[N],K,nn,pp;
vector<vector<int>>ans;
void init(int c,int t){   

}
void dfs(int k,int x){
    if(k==0){
        if(ans.size() == pp )return;
        int cnt=0;
        for(int i=1;i<=K;i++){
            for(int j=i+1;j<=K;j++){
                if(mp[b[i]][b[j]])cnt++;
            }
        }  
        if(cnt*2 <= K* (K-1)/2){
            for(int i=1;i<=K;i++){
                for(int j=i+1;j<=K;j++){
                    mp[b[i]][b[j]]^=1;
                }
            }  

        vector<int>vec;
        for(int i=1;i<=K;i++)
            vec.push_back(b[i]);
        ans.push_back(vec);
    
        }
    }
    for(int i=x;i<=nn;i++){
        b[K-k+1] = i;
        dfs(k-1,i+1);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            mp[i][j]=0;
    for(int i=0;i<m;i++){
        mp[u[i]][v[i]] = mp[v[i]][u[i]] = 1;
    }
    K= k;nn=n;pp=p;
    int lac=0,now=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(mp[i][j])lac++;
        }
    }
    while(1){
        dfs(k,1);
        now=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(mp[i][j])now++;
        }
    }
    if(now==lac) break;
    swap(now,lac);
    }int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(mp[i][j])cnt++;
        }
    }
    report(cnt);
    //cout<<ans.size()<<endl;
    for(auto vec:ans){
        //for(int tmp:vec){
        //    cout<<tmp<<" ";
        //}puts("");
        invert(vec);
    }
    return ;
}