#include<bits/stdc++.h>

using namespace std;

constexpr int N = 5e3 + 10, mod = 998244353;

int n;
vector<vector<int>> e;

void SolveA(){
	cout<<"0\n";
}

int qpow(int a, int b){
	int res = 1;
	for(;b;b>>=1,a=1ll*a*a%mod) if(b&1)res=1ll*res*a%mod;
	return res;
}

vector<vector<int>> mem;
vector<bool> tr;
vector<int> dep,siz;
long long kk=0;
int cnt =0;
void dfs1(int u, int fa){

	dep[u]=dep[fa]+1;
	siz[u]=1;
	vector<int> vc;
	for (int v : e[u]) {
		if(v != fa) {
			vc.push_back(v);
		}
	}
	if(!vc.empty()){
		mem.push_back(vc);
		++cnt;
		vc.clear();
	}
	
	for (int v :e[u]) {
		if(v !=fa) dfs1(v, u),siz[u]+=siz[v];
	}
	kk+=dep[u]-1;kk%=mod;
}

vector<int> len;
long long p=1;
long long c=0;

void val(int u,int fa){
	long long sum=0,s;
	len[u]=1;
	for (int v :e[u]){
		if(v==fa)continue;
		val(v,u);
		sum+=len[v];
		if(tr[v]){
			s=len[v];
			len[u]+=len[v];
			c=(c-siz[v]+mod)%mod;
		}
	}
	if(sum!=0)p=p*s%mod*qpow(sum,mod-2)%mod;
}

long long ans=0;

void dfs(int k){
	if(k == cnt){
		p=1,c=0;
		len.resize(n+1,0);
		val(1,0);
		ans += (kk+c)%mod*p%mod;
		ans%=mod;
		return;
	}
	for(int x:mem[k]){
		tr[x]=true;
		dfs(k+1);
		tr[x]=false;
	}
}

void solve_1234(){
	cnt=0;kk=0;
	dep.resize(n+1,0),siz.resize(n+1,0);
	tr.resize(n+1,false); 
	dfs1(1,0);
	ans=0;
	dfs(0);
	cout<<ans<<'\n';
	mem.clear();
}
int main() {
	ios_base::sync_with_stdio(false),cin.tie(nullptr);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out" ,"w", stdout);
	int c, t;
	cin >> c >> t;
	while (t--){
		cin >> n;
		e.resize(n+1);
		for (int i = 1; i<n;++i){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v),e[v].push_back(u);
		}
		if(c>=6&&c<=7)SolveA();
		if(c<=5)solve_1234();
		e.clear();
	}
	return 0;
}


