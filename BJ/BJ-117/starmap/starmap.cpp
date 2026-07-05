#include "starmap.h"
#include<iostream>
#include<algorithm>
#include<cstring>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
const int MAXN=505;
void init(int c, int t) {
    return;
}
vector<vector<int>>cz;
vector<int>xl;
bool f[MAXN][MAXN];
int N,M,K,P;
void dfs(int u){
    if(xl.size()==K){
        cz.push_back(xl);
        return;
    }
    if(u==N+1){
        return;
    }
    xl.push_back(u);
    dfs(u+1);
    xl.pop_back();
    dfs(u+1);
}
int ia(vector<int>&c){
    int ans=0;
    for(auto x:c){
        for(auto y:c){
            if(x<y){
                ans+=(f[x][y]?-1:1);
            }
        }
    }
    return ans;
}
void modify(vector<int>&c){
    for(auto x:c){
        for(auto y:c){
            if(x<y){
                f[x][y]^=1;
            }
        }
    }
}
int nf[MAXN][MAXN];
namespace K3{
    vector<int>tn(int i,int j,int k){
        vector<int>val;
        val.push_back(i);val.push_back(j);
        val.push_back(k);
        return val;
    }
    void Do(){
        vector<vector<int>>ans;
        int ans1=M;
        rep(tt,1,10){
            if(ans.size()==P){
                break;
            }
            rep(i,1,N){
                rep(j,i+1,N){
                    rep(k,j+1,N){
                        if(!f[i][j]&&!f[i][k]&&!f[j][k]){
                            if(ans.size()<P){
                                ans.push_back(tn(i,j,k));
                                ans1+=3;
                                f[i][j]=f[i][k]=f[j][k]=true;
                            }
                        }
                    }
                }
            }
            rep(i,1,N){
                rep(j,i+1,N){
                    rep(k,j+1,N){
                        if(f[i][j]&&!f[i][k]&&!f[j][k]){
                            if(ans.size()<P){
                                ans.push_back(tn(i,j,k));
                                ans1++;
                                f[i][j]=false;
                                f[i][k]=f[j][k]=true;
                            }
                        }
                        if(!f[i][j]&&f[i][k]&&!f[j][k]){
                            if(ans.size()<P){
                                ans.push_back(tn(i,j,k));
                                ans1++;
                                f[i][k]=false;
                                f[i][j]=f[j][k]=true;
                            }
                        }
                        if(!f[i][j]&&!f[i][k]&&f[j][k]){
                            if(ans.size()<P){
                                ans.push_back(tn(i,j,k));
                                ans1++;
                                f[j][k]=false;
                                f[i][j]=f[i][k]=true;
                            }
                        }
                    }
                }
            }
        }
        report(ans1);
        for(auto c:ans){
            invert(c);
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> _u,
    std::vector<int> _v) {
    N=n,M=m,K=k,P=p;
    memset(f,0,sizeof f);
    cz.clear();
    xl.clear();
    dfs(1);
    rep(i,0,m-1){
        if(_u[i]>_v[i]){
            swap(_u[i],_v[i]);
        }
        f[_u[i]][_v[i]]=true;
    }
    if(K==3){
        K3::Do();
        return;
    }
    int ans0=m;
    vector<vector<int>>ans;
    while(true){
        if(cz.empty()){
            break;
        }
        vector<pair<int,int>>nm(cz.size());
        rep(i,0,int(cz.size())-1){
            nm[i]={ia(cz[i]),i};
        }
        sort(nm.begin(),nm.end());
        if(nm.back().first<0){
            break;
        }
        ans0+=nm.back().first;
        ans.push_back(cz[nm.back().second]);
        if(ans.size()==p){
            break;
        }
        modify(cz[nm.back().second]);
        vector<vector<int>>ncz;
        rep(i,0,int(cz.size())-1){
            if(i==nm.back().second){
                continue;
            }
            ncz.push_back(cz[i]);
        }
        cz=ncz;
    }
    report(ans0);
    for(auto c:ans){
        invert(c);
    }
}
