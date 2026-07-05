#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c,int t){
    C=c;
}
int f(int n,int m,int k,int num){
    if((k*(k-1)/2)%2==0){
        if(m%2!=(num)%2){
            num--;
        }
    }
    return num;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int> v){
    vector<int>G(n+1,0);
    if(5<=C&&C<=7){
        vector<int>val(n+1);
        vector<int>pp(n+1);
        vector<vector<bool> > G(n+1,vector<bool>(n+1,0));
        for(int i=0;i<m;i++){
            G[u[i]][v[i]]=1;
            G[v[i]][u[i]]=1;
            val[u[i]]^=1;
            val[v[i]]^=1;
        }
        for(int i=1;i<=n;i++){
            if(n%2==0){
                val[i]^=1;
            }
        }
        int tot=0;
        vector<int>ve;
        for(int i=1;i<=n;i++){
            if(val[i]==1){
                tot++;
                ve.push_back(i);
            }
        }
        for(int i=1;i<ve.size();i+=2){
            G[ve[i]][ve[i-1]]=!G[ve[i-1]][ve[i]];
            G[ve[i-1]][ve[i]]=!G[ve[i-1]][ve[i]];
        }
        report(n*(n-1)/2-tot/2);
        for(int i=1;i<=n;i++){
            vector<int>ve;
            for(int j=i+1;j<=n;j++){
                if(!G[i][j]){
                    ve.push_back(j);
                }
            }
            int P=i;
            if(ve.size()%2==1){
                while(1);
            }
            for(int i=1;i<ve.size();i+=2){
                G[ve[i]][ve[i-1]]=!G[ve[i]][ve[i-1]];
                G[ve[i-1]][ve[i]]=!G[ve[i-1]][ve[i]];
                G[P][ve[i]]=!G[P][ve[i]];
                G[ve[i]][P]=!G[ve[i]][P];
                G[P][ve[i-1]]=!G[P][ve[i-1]];
                G[ve[i-1]][P]=!G[ve[i-1]][P];
                vector<int>op;
                op.push_back(P);
                op.push_back(ve[i]);
                op.push_back(ve[i-1]);
                invert(op);
            }
        }
        return ;
    }
    int T=0;
    vector<int>val(n+1);
    if(k%2==1){
        for(int i=0;i<m;i++){
            val[u[i]]^=1;
            val[v[i]]^=1;
        }
        for(int i=1;i<=n;i++){
            if(n%2==0){
                val[i]^=1;
            }
        }
        int tot=0;
        for(int i=1;i<=n;i++){
            if(val[i]==1){
                tot++;
            }
        }
        // cout<<tot;
        int ans=n*(n-1)/2-tot/2;
        
        if((k*(k-1)/2)%2==0)if(ans%2!=m%2){
            if(tot==0)ans-=3;
            else ans--;
        }
        report(T=ans);
        // report(f(n,m,k,n*(n-1)/2-tot/2));
    }else{
        report(T=f(n,m,k,n*(n-1)/2));
    }
    for(int i=0;i<m;i++){
        if(u[i]<v[i])G[u[i]-1]|=(1<<v[i]-1);
        else G[v[i]-1]|=(1<<u[i]-1);
    }
    if(C<=2){
    vector<int>ve;
    for(int i=1;i<(1<<n);i++){
        if(__builtin_popcount(i)==k){
            ve.push_back(i);
        }
    }
    for(int i=1;i<=n*(n-1)/2;i++){
        bool ok=0;
        for(int a:ve){
            int val=0,cnt=1;
            for(int j=0;j<n;j++){
                if(a&(1<<j)){
                    val+=k-cnt-2*__builtin_popcount(a&G[j]);
                    cnt++;
                }
            }
            if(val>0){
                ok=1;
                vector<int>ve;
                for(int j=0;j<n;j++){
                    if(a&(1<<j)){
                        for(int k=j+1;k<n;k++){
                            if(a&(1<<k)){
                                G[j]^=(1<<k);
                            }
                        }
                        ve.push_back(j+1);
                    }
                }
                invert(ve);
            }
        }
        if(!ok)break;
    }}
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/