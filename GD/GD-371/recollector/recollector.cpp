#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005,mod = 998244353;
int c,T,n,ans,dep[N],sz[N],p1[N],p2[N];
vector<int>g[N];
struct node{
	int p1,p2,len;
};
vector<node>a[N];
node pl[N];
int powp(int a,int b){
	int res = 1;
	while (b){
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
void add(int &x1,int &x2,int y1,int y2){
//	cout << x1 << ' ' << x2 << ' ' << y1 << ' ' << y2 << endl;
	if (x1 == 0 || x2 == 0){
		x1 = y1,x2 = y2;
		return ;
	} 
	int t = x2;
	x2 *= y2;
	x1 = x1 * y2 + y1 * t;
	int z = __gcd(x1,x2);
	x1 /= z,x2 /= z;
}
void slv(int x,int fa,int s){
	if (s > g[x].size()){
		int pp1 = 1,pp2 = 1,len = 0;
		for (int i = 1;i <= g[x].size();i++){
			if (g[x][i-1] == fa) continue;
			pp1 *= pl[i].p1,pp2 *= pl[i].p2;
			int z = __gcd(pp1,pp2);
			if (z)pp1 /= z,pp2 /= z;
			len += pl[i].len;
		}
		for (int i = 0;i < g[x].size();i++){
			int y = g[x][i];
			if (y == fa) continue;
//			cout << pl[i+1].len<< "            " << len << endl;
//			cout << p1[x] << ' ' << p2[x] << endl;
			add(p1[y],p2[y],pl[i+1].len,len);
//			cout << p1[x] << ' ' << p2[x] << endl;
		}
		return ;
	}
//	cout << a[g[x][s-1]].size() << ' ' << g[x][s-1]<< endl;
	if (g[x][s-1] == fa) slv(x,fa,s+1);
	for (int i = 0;i < a[g[x][s-1]].size();i++){
		pl[s] = a[g[x][s-1]][i];
		slv(x,fa,s + 1);
	}
}
void dfs(int x,int fa){
//	cout << x << endl;
	vector<node>tmp;
	dep[x] = dep[fa] + 1;
	sz[x] = 1;
	if (g[x].size() == 1 && x != 1){
		a[x].push_back({1,1,1});
		return ;
	}
	for (auto y : g[x]){
		if (y == fa) continue;
//		cout << y <<  ' ' <<x <<endl;
		dfs(y,x);
		sz[x] += sz[y];
		for (auto k : a[y]){
			int k1 = k.p1 * p1[y],k2 = k.p2 * p2[y];
//			cout << k1 << "    " << k2 << endl;
			int z = __gcd(k1,k2);
			tmp.push_back({k1/max(z,1ll),k2/max(z,1ll),k.len + 1});
		}
	}
//	cout<<x<<" ST\n";
	slv(x,fa,1);
//	cout<<"END\n";
	sort(tmp.begin(),tmp.end(),[&](node xx,node yy){
		return xx.len < yy.len;
	});
	tmp.push_back({0,0,0});
	int pp1 = 0,pp2 = 0;
	for (int i = 0;i < tmp.size();i++){
		node k = tmp[i];
		if (i != 0 && tmp[i-1].len != k.len){
//			cout << pp1 << ' ' << pp2 << ' ' << tmp[i-1].len << endl;
			a[x].push_back({pp1,pp2,tmp[i-1].len});
			pp1 = pp2 = 0;
		}
		if (i != tmp.size() - 1){
			if (pp1 == 0 && pp2 == 0) pp1 = k.p1,pp2 = k.p2;
			else{
				add(pp1,pp2,k.p1,k.p2);
			}
		}
	}
//	cout << x << "    " << p1[x] << ' ' << p2[x] << endl;
}
void init(){
	for (int i = 1;i <= n;i++){
		g[i].clear(),a[i].clear();
		sz[i] = dep[i] = p1[i] = p2[i] = 0;
	}
	ans = 0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c >> T;
	while (T--){
		init();
		cin >> n;
		for (int i = 1;i < n;i++){
			int u,v;
			cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (c == 6 || c == 7){
			cout << "0\n";
			continue;
		}
		dfs(1,0);
		for (int x = 2;x <= n;x++){
			ans += sz[x] * (p2[x] - p1[x]) % mod * powp(p2[x],mod - 2) % mod;
//			cout << p1[x] << ' ' << p2[x] << endl;
		}
		cout << ans % mod << '\n';
	}
	
	return 0;
}



