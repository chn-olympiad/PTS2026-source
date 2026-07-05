#include<bits/stdc++.h>
using namespace std;
int n,m,a[1005],b[1005];
namespace A {
int c[1005];
void solve() {
	if(m==1) {
		int x=0;
		for(int i=1;i<=n;++i) x^=a[i];
		if(x==b[1]) {
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i) cout<<"1"<<" \n"[i==n-m];
		} else cout<<"No\n";
		return ;
	}
	for(int s=0;s<(1<<(n-m));++s) {
		for(int i=1;i<=n;++i) c[i+n]=a[i];
		int l=1+n,r=n+n;
		for(int i=0;i<n-m;++i) {
			if(s>>i&1) c[--l]=c[r]^c[r-1],r-=2;
			else c[++r]=c[l]^c[l+1],l+=2;
		}
		for(int j=1;j<=m;++j) if(c[l-1+j]!=b[j]) goto fl;
		cout<<"Yes\n";
		for(int i=0;i<n-m;++i) cout<<(s>>i&1)+1<<" \n"[i==n-m-1];
		return ;
		fl:;
	}
	cout<<"No\n";
}
}
namespace B {
int sa[255];
bool f[255][255];
void solve() {
	memset(f,0,sizeof(f));
	for(int i=1;i<=n;++i) sa[i]=sa[i-1]^a[i];
	f[n][m]=1;
	for(int i=n;i>=3;--i) for(int j=m;j>=4;--j) if(f[i][j]) {
		for(int k=4;i-k>=3;k+=3) if((sa[i]^sa[i-k])==b[j]) f[i-k][j-1]=1;
	}
	int e=3;
	for(;!f[e][e];++e) if(e==m||a[e+1]!=b[e+1]) return cout<<"No\n",void();
	cout<<"Yes\n";
	vector <int> w,ans;
	for(int j=e+1,i=e;j<=m;++j) {
		for(int k=4;i+k<=n;k+=3) if((sa[i+k]^sa[i])==b[j]&&f[i+k][j]) {
			w.push_back(k),i+=k; break;
		}
	}
	for(int i=(int)w.size()-1;~i;--i) {
		for(int t=4;t<w[i];t+=3) ans.push_back(2),ans.push_back(2),ans.push_back(1);
		ans.push_back(2),ans.push_back(2);
	}
	for(int i=0;i<(int)w.size();++i) ans.push_back(1);
	for(int i=0;i<n-m;++i) cout<<ans[i]<<" \n"[i==n-m-1];
}
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int ty,_; cin>>ty>>_;
	while(_--) {
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		if(ty<=3) A::solve();
		else if(7<=ty&&ty<=11) B::solve();
	}
	return 0;
}
