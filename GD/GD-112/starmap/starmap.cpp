#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=1e6+7;
const int M=505;
const int mod=0;
void init(int c,int t){
    return;
}
vector<int>op[N];
int idx;
bool a[M][M];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            a[i][j]=false;
        }
    }
    while((!u.empty())){
        a[u.back()][v.back()]=true;
        a[v.back()][u.back()]=true;
        u.pop_back(),v.pop_back();
    }
    for(int i=1;i<=n-k+1;i++){
        vector<int>d;
        for(int j=i+1;j<=n;j++){
            if(a[i][j]==false) d.push_back(j);
        }
        while(d.size()>=k-1){
            idx++;
            op[idx].push_back(i);
            for(int c=1;c<k;c++){
                op[idx].push_back(d.back());
                d.pop_back();
            }
            for(auto i:op[idx]){
                for(auto j:op[idx]){
                    if(i==j) continue;
                   a[i][j]=(!a[i][j]);
                }
            }
        }
        if(d.size()==0||d.size()==1) continue;
        int cnt=d.size()/2;
        if(k-1+cnt>n-i-(d.size()&1)){
            if(d.size()*2>n-i){
                idx++;
                op[idx].push_back(i);
                while(!d.empty()){
                    op[idx].push_back(d.back());
                    d.pop_back();
                }
                for(int j=i+1;j<=n;j++){
                    if(a[i][j]){
                        op[idx].push_back(j);
                    }
                    if(op[idx].size()==k) break;
                }
                for(auto i:op[idx]){
                    for(auto j:op[idx]){
                        if(i==j) continue;
                        a[i][j]=(!a[i][j]);
                    }
                }
            }
        }else{
            op[idx+1].push_back(i);
            op[idx+2].push_back(i);
            while(d.size()>=2){
                op[idx+1].push_back(d.back());
                d.pop_back();
                
                op[idx+2].push_back(d.back());
                d.pop_back();
            }
            for(int j=i+1;j<=n;j++){
                if(a[i][j]){
                    op[idx+1].push_back(j);
                    op[idx+2].push_back(j);
                }
                if(op[idx+1].size()==k) break;
            }
            idx++;
            for(auto i:op[idx]){
                for(auto j:op[idx]){
                    if(i==j) continue;
                    a[i][j]=(!a[i][j]);
                }
            }
                // if(idx==18) cout<<"QWQ"<<op[idx+1].size()<<"\n";
            idx++;
            for(auto i:op[idx]){
                for(auto j:op[idx]){
                    if(i==j) continue;
                    a[i][j]=(!a[i][j]);
                }
            }
        }
    }
    int res=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            if(a[i][j]) res++;
        }
    }
    report(res);
    for(int i=1;i<=idx;i++){
        // cout<<i<<":"<<op[i].size()<<"\n";
        // for(auto x:op[i]) cout<<x<<" ";
        // cout<<"\n";
        invert(op[i]);
    }
    for(int i=1;i<=idx;i++) op[i].clear();
    idx=0;
    return;
}