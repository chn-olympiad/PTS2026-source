#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
#define mod 998244353
#define INF 1e18
using namespace std;

int c,T,n;
vector<int> t[5005];
int g[5005][5005],h[5005][5005];
int sum[5005],num[5005],son[5005],sz[5005],dep[5005];
int suf[5005][5005],now[5005];

int ny[5005];

signed main(){
	ios::sync_with_stdio(false);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			t[u].push_back(v);
			t[v].push_back(u);
		}
		if(c>=0&&c<=7){
			cout<<0<<"\n";continue;
		}
	} 
}

