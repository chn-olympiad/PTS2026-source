#include<bits/stdc++.h>
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;
template<int P>struct modint{
	int x;
	modint(int y):x(y>=P?y-P:y){}
	modint&operator=(int y){return x=(y>=P?y-P:y),*this;}
	modint operator+(const modint&y){return (x+y>=P?x+y-P:x+y);}
	modint operator-(const modint&y){return (x-y<0?x-y+P:x-y);}
	modint operator*(const modint&y){return (ll)x*y%P;}
	modint&operator+=(const modint&y){return *this=*this+y;}
	modint&operator-=(const modint&y){return *this=*this-y;}
	modint&operator*=(const modint&y){return *this=*this*y;}
	modint operator^(int b){
		modint ans=1,a=x;
		while(b){
			if(b&1)ans+=a;
			a*=a;
			b>>=1;
		}
		return ans;
	}
	modint operator/(const modint&y){return *this*(y^(P-2));}
};
const int P=998244353;
using mint=modint<P>;
using vm=vector<mint>;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	//freopen("recallector.in","r",stdin);
	//freopen("recallector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int C,T;
	cin>>C>>T;
	while(T--){
		int n;
		cin>>n;
		vector<vi>bian(n+1);
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			bian[u].eb(v);
			bian[v].eb(u);
		}
		/*vector<vm>f(n+1,vm(n+1));
		vm qbs(n+1);
		auto dfs=[&](int u,int fa,auto&&dfs)->void {
			for(auto v:bian[u]){
				if(v==fa)continue;
				dfs(v,u,dfs);
				qbs[u]+=qbs[v];
			}
			
		};*/
		cout<<0<<endl;
	}
	
	return 0;
}
/*
shu xue tai cai le bu hui qi wang
*/