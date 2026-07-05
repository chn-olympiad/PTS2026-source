#include<bits/stdc++.h>
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
int c,t,n,m,a[260],b[260];
namespace Subtask1{
	int op[260],fla;
	void dfs(int x,vector<int> &c){
		if(fla) return ;
		if(x==n-m+1){
			for(int i=1;i<=m;++i)
				if(c[i]^b[i]) return ;
			fla=1,cout<<"Yes\n";
			for(int i=1;i<=n-m;++i) cout<<op[i]<<" ";
			cout<<"\n";
			return ;
		}
		vector<int> d;
		d.resize((int)c.size()-1);
		for(int i=3;i<(int)c.size();++i) d[i-2]=c[i];
		d[(int)d.size()-1]=(c[1]^c[2]),op[x]=1,dfs(x+1,d);
		d[1]=(c[(int)c.size()-2]^c[(int)c.size()-1]);
		for(int i=1;i<(int)c.size()-2;++i) d[i+1]=c[i];
		op[x]=2,dfs(x+1,d),d.clear();
		return ;
	}
	void solve(){
		fla=0;
		vector<int> c;
		c.resize(n+1);
		for(int i=1;i<=n;++i) c[i]=a[i];
		dfs(1,c);
		if(fla) return ;
		cout<<"No\n";
		return ;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		if(n<=16 && m<=16) {Subtask1::solve();continue;}
	}
	return 0;
}
