#include<bits/stdc++.h>
using namespace std;
int n,B,K,fa[205],d[205],e[205][2],w[205][2];
bitset <3005> f[3415][2][205],tf;
void solve() {
	string s;
	cin>>n>>K>>s,s=" "+s;
	for(int i=2,j=0;i<=n;++i) {
		for(;j&&s[j+1]!=s[i];j=fa[j]);
		fa[i]=j+=(s[j+1]==s[i]);
	}
	for(int i=1;i<=n;++i) d[i]=(i<n)+d[fa[i]];
	for(int i=0;i<=n;++i) for(int c:{0,1}) {
		int j=i;
		for(;j&&(j==n||s[j+1]!=c+'0');j=fa[j]);
		e[i][c]=j+(s[j+1]==c+'0'),w[i][c]=0;
		for(int x=i;;x=fa[x]) {
			w[i][c]+=(x<n&&c+'0'<s[x+1]);
			if(!x) break;
		}
	}
	for(int x=0;x<=n;++x) {
		f[0][0][x].reset(),f[0][1][x].reset();
		f[0][x==n][x][K]=1;
	}
	for(int i=1;i<=K+2*n+5;++i) {
		bool op=0;
		for(int x=0;x<=n;++x) {
			f[i][0][x].reset(),f[i][1][x].reset();
			for(int c:{0,1}) for(int o:{0,1}) {
				int v=w[x][c]*i+d[e[x][c]];
				tf=f[i-1][o][e[x][c]],tf>>=v,f[i][o||x==n][x]|=tf;
			}
			op|=f[i][0][x].any()||f[i][1][x].any();
		}
		if(f[i][1][0][0]) {
			string ans="";
			int o=0,x=0,y=0;
			for(int j=i-1;~j;--j) {
				o|=x==n;
				for(int c:{0,1}) {
					int v=w[x][c]*(j+1)+d[e[x][c]];
					if(y+v>K) continue;
					if(f[j][1][e[x][c]][y+v]||(o&&f[j][0][e[x][c]][y+v])) {
						y+=v,x=e[x][c],ans+=c+'0';
						break;
					}
				}
			}
			return cout<<ans<<"\n",void();
		}
		if(!op) break;
	}
	cout<<"Impossible\n";
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int ty,_; cin>>ty>>_;
	while(_--) solve();
	return 0;
}
