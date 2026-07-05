#include<bits/stdc++.h>
#include "starmap.h"
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define pq priority_queue
using namespace std;
typedef long long ll;
void init(int c, int t) {
    return;
}
vector<int>V;
int cnt;
map<pair<int,int>,int>M1;
map<int,pair<int,int>>M2;
bitset<160>ans;
bitset<160>A[160];
bitset<160>X[160],Y;
bool G[505][505];
void dfs(int n,int k){
    if(V.size()==k){
        bitset<160> B;
        rep(i,0,k-1){
            rep(j,i+1,k-1){
                B[M1[{V[i],V[j]}]]=1;
            }
        }
        vector<int>V1;
        rrep(i,159,0){
            if(B[i]){
                if(A[i].count()){
                    B^=A[i];
                    V1.pb(i);
                }else{
                    A[i]=B;
                    X[i][i]=1;
                    for(int x:V1){
                        X[i]^=X[x];
                    }
                    // cout<<i<<" "<<X[i]<<endl;
                    break;
                }
            }
        }
        return;
    }
    int x=1;
    if(!V.empty()){
        x=V[V.size()-1]+1;
    }
    for(;x<=n;x++){
        V.pb(x);
        dfs(n,k);
        V.pop_back();
    }
}
void dfs2(int n,int k){
    if(V.size()==k){
        bitset<160> B;
        rep(i,0,k-1){
            rep(j,i+1,k-1){
                B[M1[{V[i],V[j]}]]=1;
            }
        }
        rrep(i,159,0){
            if(B[i]){
                if(A[i].count()){
                    B^=A[i];
                }else{
                    A[i]=B;
                    if(Y[i]){
                        invert(V);
                        bitset<160> B;
                        rep(i,0,k-1){
                            rep(j,i+1,k-1){
                                B[M1[{V[i],V[j]}]]=1;
                            }
                        }
                        ans^=B;
                    }
                    break;
                }
            }
        }
        return;
    }
    int x=1;
    if(!V.empty()){
        x=V[V.size()-1]+1;
    }
    for(;x<=n;x++){
        V.pb(x);
        dfs2(n,k);
        V.pop_back();
    }
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
    cnt=0;
    M1.clear();
    M2.clear();
    rep(i,1,n){
        rep(j,i+1,n){
            M1[{i,j}]=++cnt;
            M2[cnt]={i,j};
        }
    }
    p=500;
    if(n<=18&&p==500){
        rrep(i,159,0){
            A[i].reset();
            X[i].reset();
        }
        ans.reset();
        rep(i,0,m-1){
            ans[M1[{u[i],v[i]}]]=1;
        }
        Y.reset();
        V.clear();
        dfs(n,k);
        rrep(i,159,0){
            rrep(j,i-1,0){
                if(A[i][j]){
                    A[i]^=A[j];
                    X[i]^=X[j];
                }
            }
            // cout<<A[i]<<endl;
            if(!ans[i]){
                ans^=A[i];
                Y^=X[i];
            }
            // if((ans^A[i]).count()>ans.count()){
                // ans^=A[i];
            // }
            // bitset<160>tmp=ans^A[i];
            // rrep(i,159,0){
            //     if(tmp[i]>ans[i]){
            //         ans^=A[i];
            //         break;
            //     }else if(tmp[i]<ans[i]){
            //         break;
            //     }
            // }
            // cout<<ans<<endl;
        }
        rep(i,0,159){
            rep(j,0,159){
                if((ans^A[i]^A[j]).count()>ans.count()){
                    ans^=A[i]^A[j];
                    Y^=X[i];
                    Y^=X[j];
                }
            }
            // cout<<ans<<endl;
        }
        rep(i,0,159){
            rep(j,0,159){
                rep(k,0,159){
                    if((ans^A[i]^A[j]^A[k]).count()>ans.count()){
                        ans^=A[i]^A[j]^A[k];
                        Y^=X[i];
                        Y^=X[j];
                        Y^=X[k];
                    }
                }
            }
            // cout<<ans<<endl;
        }
        rrep(i,159,0){
            A[i].reset();
        }
        report(ans.count());
        ans.reset();
        rep(i,0,m-1){
            ans[M1[{u[i],v[i]}]]=1;
        }
        V.clear();
        dfs2(n,k);
        // cout<<Y<<endl;
        // cout<<ans<<endl;
        // cout<<ans.count()<<endl;
    }else if(k==3){
        rep(i,1,n){
            rep(j,i+1,n){
                G[i][j]=false;
            }
        }
        rep(i,0,m-1){
            G[u[i]][v[i]]=true;
        }
        vector<pair<int,pair<int,int>>>Ans;
        int T[505]={0};
        int cnt=-1;
        while(true){
            ++cnt;
            bool f=true;
            rep(i,1,n){
                rep(j,i+1,n){
                    if(T[i]<cnt&&T[j]<cnt){
                        continue;
                    }
                    rep(k,j+1,n){
                        int x=G[i][j]+G[j][k]+G[i][k];
                        if(x<2){
                            G[i][j]=!G[i][j];
                            G[j][k]=!G[j][k];
                            G[i][k]=!G[i][k];
                            Ans.pb({i,{j,k}});
                            T[i]=T[j]=T[k]=cnt+1;
                            f=false;
                        }
                    }
                }
            }
            if(f){
                break;
            }
        }
        int ans=0;
        rep(i,1,n){
            rep(j,i+1,n){
                ans+=G[i][j];
            }
        }
        report(ans);
        for(auto x:Ans){
            vector<int>V;
            V.pb(x.first);
            V.pb(x.second.first);
            V.pb(x.second.second);
            invert(V);
        }
    }
}
