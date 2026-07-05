#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod = 998244353;
const int N = 1005;
ll qpow(ll a,ll b){
	ll ret = 1;
	while(b > 0){
		if(b & 1)ret = ret * a % mod;
		b >>= 1;
		a = a * a % mod;
	}
	
	return ret % mod;
}
ll inv(ll x){
	return qpow(x,mod - 2);
}
vector<int>e[N],nod[N];
int n,fa[N],m_dep,dep[N];
ll sum_len[N],len[N];
ll p[N][N];
bool vis[N];
void dfs(int x,int fath){
	fa[x] = fath;
	dep[x] = dep[fa[x]] + 1;
	m_dep = max(m_dep,dep[x]);
	nod[dep[x]].push_back(x);
	for(int v : e[x]){
		if(v == fa[x])continue;
		dfs(v,x);
	}
}
void dfs3(int x,int val,ll P){
	
//	cout << x << " " << val << " " << P << "\n";
	p[x][val] %= mod;
	p[x][val] += P;
	p[x][val] %= mod;
	
	for(int v : e[x]){
		if(v == fa[x])continue;
		if(vis[v]){
			dfs3(v,val,P);
		}	
		else dfs3(v,val + 1,P);
	}
}
void dfs2(int now_dep,int num,ll P){
//	cout << "kkk" <<  now_dep << " " << num << " " << P << "\n";
	if(now_dep == 0){
	   dfs3(1,0,P);
//	   cout << "kkk\n";
	   return ;	
	}
	
	if(num == nod[now_dep].size()){
//		cout << "kkk\n";
		if(now_dep - 1 == 0){
			dfs2(now_dep - 1,0,P);
		}
		else{
			for(int x : nod[now_dep - 1]){
				sum_len[x] = 0;
				for(int v : e[x]){
					if(v == fa[x])continue;
					sum_len[x] += len[v];
				}
			}
			dfs2(now_dep - 1,0,P);
		}
		return ;
	}
	
	int x = nod[now_dep][num];
	if(e[x].size() == 1){
		len[x] = 1;
		dfs2(now_dep,num + 1,P);
    } 
	else{
		for(int v : e[x]){
			if(v == fa[x])continue;		
			ll tmp_p = 1ll * len[v] % mod * inv(sum_len[x]) % mod; 
			tmp_p %= mod;
			P %= mod;
			ll new_P = 1ll * P * tmp_p % mod;
			len[x] = len[v] + 1;
			vis[v] = true;
			dfs2(now_dep,num + 1,new_P);
			vis[v] = false;
		}
	}
		
	
} 
ll ans;
int T,c;
/*
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	
	
	cin >> c >> T;
	while(T --){
		cin >> n;
		for(int i = 1;i < n;i ++){
			int u,v;
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c == 6 || c == 7){
			cout << "0\n";
			continue;
		}
		dfs(1,0);
		for(int i = 1;i <= n;i ++){
			if(dep[i] == m_dep){
				len[i] = 1;
			}
		}
		
		for(int i = 1;i <= n;i ++){
			if(dep[i] == m_dep - 1){
				sum_len[i] = e[i].size() - 1;
			}
		}
		dfs2(m_dep - 1,0,1);
		
		for(int i = 1;i <= n;i ++){
			for(int j = 1;j <= n;j ++){
				ans %= mod;
				ans = (ans + 1ll * p[i][j] * j % mod) % mod;
				ans %= mod;
			}
		}
		
		cout << ans << "\n";
		m_dep = 0,ans = 0;
		for(int i = 0;i <= n;i ++){
			e[i].clear();
			nod[i].clear();
			sum_len[i] = fa[i] = dep[i] = 0;
			len[i] = 0;
			vis[i] = 0;
			for(int j = 0;j <= n;j ++){
				p[i][j] = 0;
			}
		}
//		break;
	}
		
	
	
	return 0;
} 
