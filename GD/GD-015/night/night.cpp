#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define eb emplace_back
#define pb push_back
#define fi first
#define se second
using namespace std;
const int N=255;
int tid,n,m,a[N],b[N],c[N];
map<vector<int>,int> mp;
vector<int> ans,tp,go;
bool f[N][N];
bool dfs(vector<int> x) {
	if(mp.count(x)) return 0;
	if(x==go) return 1;
	if(x.size()==go.size()) return 0;
	mp[x]=1;
	vector<int> y=x;
	y.push_back(y[0]^y[1]);
	y.erase(y.begin(),y.begin()+2);
	if(dfs(y)) return ans.eb(1),1;
	y=x;
	y.insert(y.begin(),y.back()^y[y.size()-2]);
	y.pop_back();
	y.pop_back();
	if(dfs(y)) return ans.eb(2),1;
	return 0;
}
void output() {
	cout<<"Yes\n";
	fu(i,0,ans.size()) cout<<ans[i]<<" \n"[i+1==ans.size()];
	if(ans.empty()) cout<<'\n';
}
void dfs(int u,int v) {
	if(u==n&&v==m) return ;
	for(int i=4; u+i<=n; i+=3)
		if(f[u+i][v+1]) {
			int x=i/3;
			tp.eb(i);
			dfs(u+i,v+1);
			return ;
		}
}
void dfs2(int u) {
	if(u==tp.size()) return ;
	int x=tp[u]/3;
	fu(i,1,x) ans.eb(2),ans.eb(2),ans.eb(1);
	ans.eb(2),ans.eb(2);
	dfs2(u+1);
	ans.eb(1);
}
bool check(int x,int y) {
	y+=x/2,x&=1;
	if(x&&y<2) return 0;
	return (y-x)%3==1;
}
void work(int x,int y) {
	while(x>1) ans.eb(1),x-=2,++y;
	if(x) ans.eb(2),ans.eb(1),--y;
	while(y>1) ans.eb(2),ans.eb(2),ans.eb(1),y-=3;
}
void solve() {
	cin>>n>>m;
	fo(i,1,n) cin>>a[i];
	fo(i,1,m) cin>>b[i];
	int s=0;
	fo(i,1,n) s^=a[i];
	fo(i,1,m) s^=b[i];
	c[0]=0;
	fo(i,1,n) c[i]=c[i-1]^a[i];
	if(s) return cout<<"No\n",void();
	if(1<=tid&&tid<=2) {
		go=vector<int>(b+1,b+m+1);
		bool ok=dfs(vector<int>(a+1,a+n+1));
		if(!ok) return cout<<"No\n",void();
		reverse(ans.begin(),ans.end());
		output();
		return ;
	}
	if(7<=tid&&tid<=11) {
		if((n-m)%3) return cout<<"No\n",void();
		memset(f,0,sizeof(f));
		f[n][m]=1;
		fd(i,n,1) fd(j,m,1) if(f[i][j]) {
			for(int k=i-4; k>=0; k-=3) if((c[k]^c[i])==b[j]) f[k][j-1]=1;
		}
		fd(i,n,1) fd(j,m,1) if(f[i][j]&&a[i]==b[j]) f[i-1][j-1]=1;
		if(!f[0][0]) return cout<<"No\n",void();
		int u=1,v=1;
		while(f[u+1][v+1]) ++u,++v;
		tp.clear();
		dfs(u,v);
		reverse(tp.begin(),tp.end());
		dfs2(0);
		output();
		return ;
	}
	if(m==1) {
		fo(i,1,n-m) ans.eb(1);
		output();
		return ;
	}
	if(m==2) {
		fo(l,1,n) fo(r,l,n) {
			if((r-l+1)%3!=1) continue;
			if((c[r]^c[l-1])==b[1]&&check(l-1,n-r)) {
				work(l-1,n-r);
				int k=ans.size();
				work(0,r-l+1);
				fu(j,k,ans.size()) ans[j]^=3;
				output();
				return ;
			}
			if((c[r]^c[l-1])==b[2]&&check(n-r,l-1)) {
				work(n-r,l-1);
				for(auto &i : ans) i^=3;
				work(0,r-l+1);
				output();
				return ;
			}
		}
	}
	// if(12<=tid&&tid<=16) {
	// 	int x=-1,y=-1;
	// 	fo(i,2,n-1) if(a[i]&a[i-1]&a[i+1]&1) x=i;
	// 	fo(i,2,m-1) if(b[i]&b[i-1]&b[i+1]&1) y=i;
	// 	return ;
	// }
	cout<<"No\n";
}
void clear() {
	if(tid<=2) mp.clear();
	ans.clear();
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int Ts;
	cin>>tid>>Ts;
	while(Ts--) solve(),clear();
	return 0;
}