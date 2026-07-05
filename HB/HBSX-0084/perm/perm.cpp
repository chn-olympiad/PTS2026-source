#include <bits/stdc++.h>
#include "perm.h"
#define N 30005
using namespace std;
void init(int c,int t){
    return;
}
vector<int> perm(int n){
    int sl[N],sr[N];
    int flag[N];
    int ans[N];
    int l,r;
    memset(ans,-1,sizeof ans);
    memset(flag,0,sizeof flag);
    for(int i=0;i<n;i++){
        if(query(0,i)!=0){
            //cout<<i<<"\n";
            flag[0]=1;
            ans[i]=0;
            l=i;r=i;
            break;
        }
    }
    for(int i=1;i<n;i++){ 
        if(query(l,r)>i){
            flag[i]=2;
            sl[i]=l;
            sr[i]=r;
            continue;
        }
        for(int j=l-1;j>=0;j--){
            if(query(j,r)>i){
                flag[i]=1;
                l=j;
                ans[j]=i;
                break;
            }    
        }
        if(flag[i]) continue;
        for(int j=r+1;j<n;j++){
            if(query(l,j)>i){
                flag[i]=1;
                ans[j]=i;
                r=j;
                break;
            }
        }
    }
    vector<int> q;
    for(int i=0;i<n;i++){
        if(flag[i]==2){
            for(int j=sl[i];j<=sr[i];j++){
                if(ans[j]==-1) {
                    ans[j]=i;
                    break;
                }
            }
        }

    }
    for(int i=0;i<n;i++){
        q.push_back(ans[i]);
        //cout<<ans[i]<<" ";
    }
   // cout<<"\n";
    return q;
}