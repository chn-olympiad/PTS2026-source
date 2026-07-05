#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;

#define max(a,b) (a<b?b:a)

int C,T;
int N,M,K,P;
bool e[510][510];

struct Pack{
    vector<int>s;
    int query(){
        if(s.size()==0){
            return 1e9;
        }
        int ret=0;
        for(int i=0;i<s.size();++i){
            for(int j=i+1;j<s.size();++j){
                ret+=e[s[i]][s[j]];
            }
        }
        return ret;
    }
    bool operator <(Pack&rhs){
        return query()>rhs.query();
    }
};
vector<Pack>r;

vector<int>stk;
void pkdfs(int stp,int lst){
    if(stp==K){
        r.push_back({stk});
        return ;
    }
    for(int i=lst+1;i<=N-K+stp+1;++i){
        stk.push_back(i);
        pkdfs(stp+1,i);
        stk.pop_back();
    }
}
void getpack(){
    pkdfs(0,0);
}

void clear(){
    memset(e,0,sizeof(e));
    r.clear();
}

void init(int c,int t){
    C=c,T=t;
}

void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    clear();
    vector<vector<int>>ans;
    N=n,M=m,K=k,P=p;
    for(int i=0;i<m;++i){
        e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    }
    if(C<=2){
        getpack();
        while(P--){
            Pack t;
            for(int i=0;i<r.size();++i){
                t=max(t,r[i]);
            }
            if(t.query()>=(K)*(K-1)/2){
                break;
            }
            ans.push_back(t.s);
            for(int i=0;i<t.s.size();++i){
                for(int j=i+1;j<t.s.size();++j){
                    e[t.s[i]][t.s[j]]=!e[t.s[i]][t.s[j]];
                }
            }
        }
        int rans=0;
        for(int i=1;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                rans+=e[i][j];
            }
        }
        report(rans);
        for(auto&i:ans){
            invert(i);
        }
        return ;
    }
    if(C<=4){
        
    }
}