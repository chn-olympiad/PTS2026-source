#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define rrep(i,r,l) for(int i=r;i>=l;i--)
#define pb push_back
#define stf shrink_to_fit
using namespace std;
typedef long long ll; const ll mod=998244353;
ll qpow(ll a,ll b){
    if(b==0){
        return 1;
    }
    return qpow(a*a%mod,b/2)*(b%2?a:1)%mod;
}
ll inv[5005];
namespace s1{
    int n;
    vector<int>G[5005];
    int siz[5005];
    ll prob[5005][5005]; // prob[u][i]: u wei ding duan de zhong lian chang du wei i de gai lv
    ll L[5005][5005],R[5005][5005],X[5005];
    int sizL[5005],sizR[5005];
    int V11[5005],V21[5005],cnt1,cnt2;
    ll V12[5005],V22[5005];
    ll ans;
    void dfs1(int u){
        siz[u]=1;
        for(int v:G[u]){
            if(siz[v]){
                continue;
            }
            dfs1(v);
            siz[u]+=siz[v];
        }
        //cout<<u<<" "<<siz[u]<<endl;
        if(u!=1){
			ans+=siz[u];
		}
    }
    void dfs2(int u,int fa){
        for(int v:G[u]){
            if(v==fa){
                continue;
            }
            dfs2(v,u);
        }
        rep(i,0,siz[u]){
            L[0][i]=R[G[u].size()][i]=0;
        }
        sizL[0]=1;sizR[G[u].size()]=1;
        rep(i,0,G[u].size()-1){
            int v=G[u][i];
            if(v==fa){
                sizL[i+1]=sizL[i];
                continue;
            }
            sizL[i+1]=sizL[i]+siz[v];
        }
        rrep(i,G[u].size()-1,0){
            int v=G[u][i];
            if(v==fa){
                sizR[i]=sizR[i+1];
                continue;
            }
            sizR[i]=sizR[i+1]+siz[v];
        }
        L[0][0]=1;R[G[u].size()][0]=1;
        rep(i,0,G[u].size()-1){
            int v=G[u][i];
            if(v==fa){
                rep(j,0,sizL[i+1]){
                    L[i+1][j]=L[i][j];
                }
                continue;
            }
            rep(j,0,sizL[i+1]){
                L[i+1][j]=0;
            }
            rep(j,0,sizL[i]){
                rep(k,0,siz[v]){
                    L[i+1][j+k]+=L[i][j]*prob[v][k]%mod;
                }
            }
            rep(j,0,sizL[i+1]){
                L[i+1][j]%=mod;
            }
        }
        rrep(i,G[u].size()-1,0){
            int v=G[u][i];
            if(v==fa){
                rep(j,0,sizR[i]){
                    R[i][j]=R[i+1][j];
                }
                continue;
            }
            rep(j,0,sizR[i]){
                R[i][j]=0;
            }
            rep(j,0,sizR[i+1]){
                rep(k,0,siz[v]){
                    R[i][j+k]+=R[i+1][j]*prob[v][k]%mod;
                }
            }
            rep(j,0,sizR[i]){
                R[i][j]%=mod;
            }
        }
        // if(u==1){
		// 	rep(j,0,G[u].size()){
		// 		rep(k,0,siz[u]){
		// 			cout<<"L["<<j<<"]["<<k<<"]="<<L[j][k]<<endl;
		// 		}
		// 	}
		// 	rep(j,0,G[u].size()){
		// 		rep(k,0,siz[u]){
		// 			cout<<"R["<<j<<"]["<<k<<"]="<<R[j][k]<<endl;
		// 		}
		// 	}
		// }
        rep(i,0,G[u].size()-1){
            int v=G[u][i];
            if(v==fa){
                continue;
            }
            rep(j,0,siz[u]-siz[v]){
                X[j]=0;
            }
            cnt1=cnt2=0;
            rep(j,0,sizL[i]){
                if(L[i][j]){
                    V11[++cnt1]=j;
                    V12[cnt1]=L[i][j];
                    // V1.pb({j,L[i][j]});
                }
            }
            rep(j,0,sizR[i+1]){
                if(R[i+1][j]){
                    V21[++cnt2]=j;
                    V22[cnt2]=R[i+1][j];
                }
            }
            rep(i,1,cnt1){
                rep(j,1,cnt2){
                    X[V11[i]+V21[j]]+=V12[i]*V22[j];
                    X[V11[i]+V21[j]]%=mod;
                }
            }
            // rep(j,0,siz[u]-siz[v]){
			// 	cout<<u<<" "<<i<<" "<<j<<" "<<X[j]<<endl;
			// }
            rep(j,0,siz[u]-siz[v]){
                // chang du wei k de yi v wei ding duan de zhong lian bei xuan zhong
                if(!X[j]){
                    continue;
                }
                rep(k,0,siz[v]){
                    ll tmp = X[j]*prob[v][k]%mod*inv[j+k]%mod*k%mod;
                    prob[u][k+1]+=tmp;
                    ans-=tmp*siz[v];
                }
                ans%=mod;
            }
            rep(k,0,siz[v]){
                prob[u][k+1]%=mod;
            }
        }
        if(siz[u]==1){
			prob[u][1]=1;
		}
        // rep(i,0,siz[u]){
		// 	cout<<"prob["<<u<<"]["<<i<<"]="<<prob[u][i]<<endl;
		// }
    }
    void solve(){
        cin>>n;
        ans=0;
        rep(i,1,n){
            G[i].clear();
            siz[i]=0;
            rep(j,1,n){
                prob[i][j]=0;
            }
        }
        rep(i,2,n){
			int u,v;
			cin>>u>>v;
			G[u].pb(v);
			G[v].pb(u);
		}
        dfs1(1);
        dfs2(1,0);
        cout<<(ans%mod+mod)%mod<<"\n";
    }
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    // ll x=0;
    // rep(i,1,1250){
    //     x+=i*(1250-i);
    // }
    // cout<<x<<endl;
    // cout<<qpow(20,mod-2)*117%mod;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    rep(i,0,5001){
        inv[i]=qpow(i,mod-2);
    }
    // rep(p,0,100){
	// 	rep(q,1,100){
    //         if(__gcd(p,q)>1){
    //             continue;
    //         }
	// 		cout<<p<<"/"<<q<<"="<<p*inv[q]%mod<<endl;
	// 	}
	// }
    int c,t;
    cin>>c>>t;
    while(t--){
        s1::solve();
    }
    return 0;
}
