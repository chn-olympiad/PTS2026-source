#include <bits/stdc++.h>
using namespace std;
#define int long long
namespace qwq{
	const int N=5e3+14,mod=998244353;
	int n;
	vector<int> G[N];
	int ans[N],sz[N];
	vector<int> f[N];
	int inv[N];
	int len[N],so[N];
	int g[N],l,r,tmp[N];
	int qpow(int x,int y){
        int ans=1;
        while(y){
            if(y&1) ans=ans*x%mod;
            x=x*x%mod;
            y>>=1;
        }
        return ans;
	}
	void add(int g[],int u){
	    int l2=0;
	    while(f[u][l2]==0) ++l2;
	    int r2=len[u];
        for(int i=l+l2;i<=r+r2;++i) tmp[i]=0;
        for(int i=l;i<=r;++i){
            for(int j=l2;j<=r2;++j){
                tmp[i+j]=(tmp[i+j]+g[i]*f[u][j])%mod;
            }
        }
        for(int i=l+l2;i<=r+r2;++i) g[i]=tmp[i];
        l+=l2;
        r+=r2;
	}
	void era(int g[],int u){
//        cout << "era " << u << endl;
	    int l2=0;
	    while(f[u][l2]==0) ++l2;
	    int r2=len[u];
//        cout << "era " << u << endl;
        for(int i=r-r2;i>=l-l2;--i){
            tmp[i]=g[i+r2]*qpow(f[u][r2],mod-2)%mod;
            for(int j=l2;j<=r2;++j){
                g[i+j]=(g[i+j]-tmp[i]*f[u][j])%mod;
            }
        }
//        cout << "era " << u << endl;
        for(int i=r-r2;i>=l-l2;--i) g[i]=tmp[i];
        l-=l2;
        r-=r2;
//        cout << "era " << u << endl;
	}
	void dfs(int u,int fa){
        sz[u]=1;
//        cout << "awa " << u << endl;
        len[u]=0;
        so[u]=0;
        for(int v:G[u]){
            if(v!=fa){
                dfs(v,u);
                if(len[v]>len[u]){
                    so[u]=v;
                    len[u]=len[v];
                }
                sz[u]+=sz[v];
            }
        }
//        cout << "awa " << u << endl;
        ++len[u];
        f[u]=vector<int>(len[u]+1,0);
        if(!so[u]){
            f[u][1]=1;
            return;
        }
//        cout << "awa " << u << endl;
        memset(g,0,sizeof(g));
        g[0]=1;
        l=r=0;
        for(int v:G[u]){
            if(v!=fa){
                add(g,v);
            }
        }
//        cout << "awa " << u << endl;
        for(int v:G[u]){
            if(v!=fa){
//                cout << "qwq " << u << " " << v << endl;
                era(g,v);
//                cout << "qwq " << u << " " << v << endl;
                int l2=0;
                while(f[v][l2]==0) ++l2;
                int r2=len[v];
//                cout << "qwq " << u << " " << v << endl;
                for(int i=l2;i<=r2;++i){
                    for(int j=l;j<=r;++j){
                        int o=f[v][i]*g[j]%mod*inv[i+j]%mod;
                        f[u][i+1]=(f[u][i+1]+o*i)%mod;
                        ans[v]=(ans[v]+o*j)%mod;
                    }
                }
//                cout << "qwq " << u << " " << v << endl;
                add(g,v);
//                cout << "qwq " << u << " " << v << endl;
            }
        }
//        cout << "dfs: " << u << " ";
//        for(int i=1;i<=len[u];++i) cout << f[u][i] << ' ';
//        cout << endl;
	}
	signed main(){
	    inv[1]=1;
	    for(int i=2;i<N;++i) inv[i]=inv[mod%i]*(mod-mod/i)%mod;
		int cid,t;
		cin >> cid >> t;
		while(t--){
			cin >> n;
            for(int i=1;i<=n;++i){
                G[i].clear();
                ans[i]=0;
            }
			for(int i=1;i<n;++i){
				int u,v;
				cin >> u >> v;
				G[u].push_back(v);
				G[v].push_back(u);
			}
			dfs(1,0);
            int Ans=0;
//            for(int i=1;i<=n;++i) cout << ans[i] << ' ';
//            cout << endl;
            for(int i=1;i<=n;++i) Ans=(Ans+ans[i]*sz[i])%mod;
            Ans=(Ans+mod)%mod;
            cout << Ans << endl;
		}
		return 0;
	}
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    std::ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    return qwq::main();

    return 0;
}
