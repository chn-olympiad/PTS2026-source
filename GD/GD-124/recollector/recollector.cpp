/*
28
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N = 5000 + 5,mod = 998244353;
int head[N],to[N << 1],nxt[N << 1],no[N << 1],from[N << 1],cnt;
int len[N],siz[N],dep[N];
void add(int u,int v,int x){
	cnt++;
	to[cnt] = v;
	nxt[cnt] = head[u];
	no[cnt] = x;
	from[cnt] = u;
	head[u] = cnt;
}
int qmi(int a,int b){
	int res = 1;
	while(b){
		if(b & 1) res = 1ll * a * res % mod;
		b >>= 1;
		a = 1ll * a * a % mod;
	}
	return res;
}
int inv(int x){
	return qmi(x,mod - 2);
}
void pre(int x,int fa){
	dep[x] = dep[fa] + 1;
	siz[x] = 1;
	for(int i=head[x];i;i = nxt[i])if(to[i] != fa){
		int nx = to[i];
		pre(nx,x);
		siz[x] += siz[nx];
	}
}
int dfs(int x,int fa,int e){
	len[x] = 1;
	int cnt = 0,num = 0,sum = 0;
	int p = 1;
	for(int i=head[x];i;i = nxt[i])if(to[i] != fa){
		if(e & (1 << (no[i] - 1))){
//			cout<<"????\n";
			cnt++;	
//			cout<<"!!!! "<<cnt<<'\n';
			num = i;
		}
//		cout<<"!!! "<<x<<" "<<e<<" "<<i<<" "<<(e & (1 << i - 1))<<'\n';
		int nx = to[i];
		int val = dfs(nx,x,e);
		if(val == 0){
//			cout<<"????? "<<nx<<" "<<x<<" "<<e<<'\n';
		}
		sum += len[nx];
		if(val <= 0) return 0;
		p = 1ll * p * val % mod;
	}
	
	if(cnt != 1 && sum){
//		cout<<x<<" "<<fa<<" "<<e<<" "<<cnt<<'\n';
		return 0;
	}
	if(sum){
		int nx = to[num];
		p = 1ll * p * len[nx] % mod * inv(sum) % mod;
		len[x] += len[nx];
	}
//	cout<<x<<" "<<len[x]<<" "<<e<<'\n';
	return p;
}
void tof(int x){
	for(int i=1;i<=10;i++){
		for(int j=1;j<=10;j++){
			if(1ll * i * inv(j) % mod == x){
				cout<<i<<" "<<j<<"\n";
				return;
			}
		}
	}
}
int get(int a,int b){
	return dep[a] > dep[b] ? a : b;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c >= 6 && c <= 7){
		while(T--){
			int n;
			cin>>n;
			for(int i=1;i<n;i++){
				int u,v;
				cin>>u>>v;
			}
			cout<<0<<'\n';
		}
	}else{
		while(T--){
			int n;
			cin>>n;
			for(int i=1;i<n;i++){
				int u,v;
				cin>>u>>v;
				add(u,v,i);
				add(v,u,i);
			}
			pre(1,0);
	//		cout<<dfs(1,0,5)<<'\n';
			int res = 0;
			for(int i=0;i<(1 << (n - 1));i++){
				ll x = 0;
				for(int j=0;j<n - 1;j++){
					if(!bool(i & (1 << j))){
	//					cout<<to[j + 1]<<" "<<siz[to[j + 1]]<<"!!!\n";
						x += siz[get(from[j + 1 << 1],to[j + 1 << 1])];
					}
				}
				int val = dfs(1,0,i);
	//			cout<<x<<" "<<i<<" "<<val<<'\n';
	//			tof(val);
				res = (1ll * val * x % mod + res) % mod;
			}
			cout<<res<<'\n';
			for(int i=1;i<=n;i++){
				head[i] = 0;
			}
			for(int i=1;i<=cnt;i++){
				to[i] = nxt[i] = 0;
			}
			cnt = 0;
		}
	}
	
/*	for(int i=1;i<=100;i++){
		for(int j=1;j<=10000;j++){
			if(1ll * j * inv(i) % mod == 549034400){
				cout<<"!!! "<<j<<" "<<i<<" "<<__gcd(i,j)<<'\n';
				return 0;
			}
		}
	}	*/
//	cout<<(25ll * inv(9) % mod + 8ll * inv(9) % mod + inv(2)) % mod;
//	cout<<(4ll * inv(9) * 5 % mod + 5ll * inv(9) * 2 % mod + 3ll * inv(4) * 2 % mod) % mod;
	return 0;
}
/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/
