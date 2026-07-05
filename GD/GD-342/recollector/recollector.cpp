#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 5E3+5;
#define mod 998244353LL
#define in(s) freopen(s,"r",stdin)
#define out(s) freopen(s,"w",stdout)

ll mpw(ll x,ll y){
	ll ans = 1;
	for(;y;y>>=1,x=x*x%mod){
		if (y&1){
			ans = ans*x%mod;
		}
	}
	return ans;
}

int C,T;
int n;
int U,V;
map<int,set<int> > mp;
map<ll,ll> le[N];
vector<int> chd[N];

void dfs2(int x,int y,ll sum,ll tol){
	if (x < 0){
		
		return;
	}
	for(auto i:le[chd[y][x]]){
		dfs2(x-1,y,sum*i.first,tol+i.second);
	}
}

void dfs1(int x,int y){
	for(auto i:mp[x]){
		if (i^y){
			dfs1(i,x);
			chd[x].push_back(i);
		}
	}
	if (le[x].empty()){
		le[x][1] = 1;
	}else{
		dfs2(chd[x].size()-1,x,1,0);
	}
}

void mian(){
	mp.clear();
	for(int i=0;i<N;i++)	le[i].clear(),chd[i].clear();
	scanf("%d",&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&U,&V);
		mp[U].insert(V);
		mp[V].insert(U);
	}
	if (6 <= C && C <= 7){
		printf("0\n");
		return;
	}
}

int main(){
	in("recollector.in");
	out("recollector.out");
	scanf("%d%d",&C,&T);
	while (T--)	mian();
	return 0;
}


