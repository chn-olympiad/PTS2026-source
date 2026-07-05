//邓洛克 SN-1006 西安市铁一中学 
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
int C,T,n,dep[5005],sum[5005],sum2[5005],tp1[5005][5005],tp2[5005][5005],z[5005],inv[5005];
vector<int> vec[5005],son[5005];
vector<pair<int,int>> dp[5005];
void ges(int x){
	for(int i = 0;i <= 5000;i++){
		for(int j = 1;j <= 5000;j++){
			if(i * inv[j] % mod == x){
				cout << i << "/" << j << "   ";
				return;
			}
		}
	}
}
int qp(int a,int b){
	int res = 1;
	while(b){
		if(b & 1){
			res = res * a % mod;
		}
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
void work(int cur,int lst){
	for(int i = 1;i <= n;i++){
		for(int j = 1;j <= dep[cur];j++){
			tp1[i][j] = tp2[i][j] = sum2[i] = 0;
		}
	}
	bool fi = true;
	for(int v : son[cur]){
		if(v == lst) continue;
		if(fi){
			fi = false;
			for(auto i : dp[v]){
				tp1[i.first][i.first] = i.second;
			}
			continue;
		}
		for(int i = 1;i <= n;i++){
			for(int j = 1;j <= dep[cur];j++){
				for(auto k : dp[v]){
					if(!tp1[i][j]) continue;
					int x = k.first,y = k.second;
					tp2[i + x][j] = (tp2[i + x][j] + tp1[i][j] * y % mod * i % mod * inv[i + x] % mod) % mod;
					tp2[i + x][x] = (tp2[i + x][x] + tp1[i][j] * y % mod * x % mod * inv[i + x] % mod) % mod;
				}
			}
		}	
		for(int i = 1;i <= n;i++){
			for(int j = 1;j <= n;j++){
				tp1[i][j] = tp2[i][j];
				tp2[i][j] = 0;
			}
		}
	}
	for(int j = 1;j <= n;j++){
		sum[j] = 0;
		for(int i = 1;i <= n;i++){
			sum2[i] = (sum2[i] + tp1[i][j]) % mod;
			sum[j] = (sum[j] + tp1[i][j]) % mod;
		}
	}
}
void dfs(int cur,int fa){
	if(vec[cur].size() == 1){
		dep[cur] = 1;
		dp[cur].push_back({1,1});
		return;
	}
	for(int v : vec[cur]){
		if(v == fa) continue;
		dfs(v,cur);
		dep[cur] = max(dep[cur],dep[v] + 1);
		son[cur].push_back(v);
	}
	work(cur,-1);
	for(int j = 1;j <= n;j++){
		if(sum[j]) dp[cur].push_back({j + 1,sum[j]});
	}
	for(auto lst : son[cur]){
		work(cur,lst);
		for(int j = 1;j <= n;j++){
			if(!sum2[j]) continue;
			int X = j,Y = sum2[j];
			for(auto i : dp[lst]){
				int x = i.first,y = i.second;
				z[lst] = (z[lst] + y * Y % mod * X % mod * inv[X + x] % mod) % mod;
			}
		}
	}
}
void cal(int cur){
	for(auto v : son[cur]){
		z[v] = (z[v] + z[cur]) % mod;
		cal(v);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i = 1;i <= 5000;i++){
		inv[i] = qp(i,mod - 2);
	}
	cin >> C >> T;
	while(T--){
		cin >> n;
		for(int i = 1;i <= n;i++){
			vec[i].clear();son[i].clear();dp[i].clear();
			dep[i] = z[i] = 0;
		}
		for(int i = 1,x,y;i < n;i++){
			cin >> x >> y;
			vec[x].push_back(y);
			vec[y].push_back(x); 
		}
		dfs(1,0);
		cal(1);
		int ans = 0;
		for(int i = 1;i <= n;i++){
			ans = (ans + z[i]) % mod;
		}
		cout << ans << endl;
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
/*
0 1
7
1 2
1 3
2 4
2 5
5 6
5 7
*/
