#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(auto i=(a);i<=(b);i++)
#define REP(i,a,b) for(auto i=(a);i>=(b);i--)
#define FORK(i,a,b,k) for(auto i=(a);i<=(b);i+=(k))
#define REPK(i,a,b,k) for(auto i=(a);i>=(b);i-=(k))
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
#define fi first
#define se second
#define mkpr make_pair
#define mktp make_tuple
#define eb emplace_back
#define pb push_back
template<class T>
void ckmx(T& a,T b){
	a=max(a,b);
}
template<class T>
void ckmn(T& a,T b){
	a=min(a,b);
}
template<class T>
T gcd(T a,T b){
	return !b?a:gcd(b,a%b);
}
template<class T>
T lcm(T a,T b){
	return a/gcd(a,b)*b;
}
void io(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
}
typedef vector<int> vi;
const int maxn=1e5+5;
int n;
vi g[maxn];
int du[maxn];
int rt;
vi get(int x,int y){
	if(y==rt){
		swap(x,y);
	}
	vi res;
	if(x==rt){
		res.eb(x);
		res.eb(y);
	}else{
		res.eb(x);
		res.eb(rt);
		res.eb(y);
	}
	sort(res.begin(),res.end());
	res.erase(unique(res.begin(),res.end()),res.end());
	return res;
}
void solve(int testid){
	scanf("%d",&n);
	FOR(i,1,n-1){
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].eb(v);
		g[v].eb(u);
		du[u]++,du[v]++;
	}
	
	FOR(i,1,n){
		if(du[i]==n-1)rt=i;
	}
	int m;
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		vi partx;
		if(ox==0)partx.eb(s);
		else{
			partx=get(s,t);
		}
		vi party;
		if(oy==0)party.eb(t);
		else{
			party=get(s,t);
		}
		int ans=0;
		for(auto x:partx){
			for(auto y:party){
				int rk_y;
				if(x==rt){
					if(y==rt)rk_y=1;
					else rk_y=2;
				}else{
					if(y==x)rk_y=1;
					else if(y==rt)rk_y=2;
					else rk_y=3;
				}
				ans+=(rk_y<=r);
			}
		}
		printf("%d\n",ans);
	}
}
int main(){
	io();
	int c=-1,T=1;
	scanf("%d",&c);
	FOR(_,1,T){
		solve(c);
	}
	return 0;
}

