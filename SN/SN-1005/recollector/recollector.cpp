#include <bits/stdc++.h>
#define maxn 510
#define mod 998244353
#define int long long

using namespace std;
int n;
int e[maxn];
vector <int> v[maxn],num[maxn];
int dep[maxn];
vector <int> g;
int len[maxn],sum[maxn];
int base = 1;
int slen = 0;
int aqx = 0;
int ans[maxn];
bool b = false;
//废了，dp不会转移，1 / (sigma sum)到底咋求 
int qpow(int a,int b){
	int res = 1;
	while(b){
		if(b & 1){
			res *= a;
			res %= mod;
		}
		a *= a;
		a %= mod;
		b >>= 1;
	}
	return res;
}
int now = 0;
bool check(int x,int fa){
	if(v[x].size() == 1 && v[x][0] == fa){
		return 0;
	}
	int cnt = 0;
//	cout << x <<endl;
	for(int i = 0;i < v[x].size();i++){
		if(v[x][i] == fa){
			continue;
		}
		if(e[num[x][i]] == 1){
			cnt++;
		}
	}
//	cout << x <<" " << cnt << endl;
    if(cnt != 1){
    	return 1;
	}
	for(auto y : v[x]){
		if(y == fa){
			continue;
		}
		if(check(y,x)){
			return 1;
		}
	}
	return 0;
}
void init(int x,int fa){
	if(v[x].size() == 1 && v[x][0] == fa){
		len[x] = 1;
		return ;
	}
    for(int i = 0;i < v[x].size();i++){
    	int y = v[x][i],w = num[x][i];
    	if(y == fa){
    		continue;
		}
		if(e[w] == 1){
    		sum[y] = sum[x]; 
		}else{
			sum[y] = sum[x] + 1;
		}
	}
	int cnt = 0;
	for(int i = 0;i < v[x].size();i++){
		int  y = v[x][i],w = num[x][i];
		if(y == fa){
			continue;
		}
		init(y,x);
		if(e[w] == 1){
			len[x] = len[y] + 1;
		}
		cnt += len[y];  
	}
	base = ((base % mod) * ((len[x] - 1) % mod)) % mod;
	base = ((base % mod) * (qpow(cnt,mod - 2) % mod)) % mod;
}
void work(int x){
	if(x == n - 1){
		base = 1;
		for(int i = 0;i <= n;i++){
			len[i] = sum[i] = 0;
		}
		for(int i = 1;i < n;i++){
			e[i] = g[i];
		}
		if(check(1,0)){
			return ;
		}
		init(1,0);
//		cout << "qwq" << endl;
//		for(int i = 1;i < n;i++){
//			cout << e[i] << " ";
//		}
//		cout <<endl;
		for(int i = 1;i <= n;i++){
			ans[i] = ((sum[i] * (base % mod)) % mod + (ans[i] % mod)) % mod;
//			cout << len[i] <<" ";
		}
//		system("pause");
//		cout <<endl;
		return ;
	}
	g.push_back(0);
	work(x + 1);
	g.pop_back();
	g.push_back(1);
	work(x + 1);
	g.pop_back();
}
int T = 1;
void solve(){
	cin >> n;
	bool now = 0; 
	for(int i = 0;i <= n;i++){
		num[i].clear();
		v[i].clear();
		e[i] = 0;
		ans[i] = sum[i] = len[i] = 0;
	}
	g.clear();
	base = 1;
	for(int i = 1,x,y;i < n;i++){
		cin >> x >> y;
		if(!now && x == i && y == i + 1){
			
		}else{
			now = 1;
		}
		v[x].push_back(y);
		num[x].push_back(i);
		v[y].push_back(x);
		num[y].push_back(i);
		e[i] = 0;
	}
	if(now == 0){
		cout << 0 << endl;
		return ;
	}
	g.push_back(0);
	work(0);
	int ret = 0;
	for(int i = 1;i <= n;i++){
		ret = ((ret % mod) + (ans[i] % mod)) %mod;
//		cout <<ans[i] << endl; 
		ret %= mod;
	}
	cout << ret << endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> aqx >> T;
	while(T--){
		solve();
	}
	return 0;
}
