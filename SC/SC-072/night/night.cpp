#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
int Time=clock();
bool mst;
const int N=255;
int c,T,n,m,A[N],B[N];
namespace sub1_2{
	int way[65],d[65];
	bool flag=0;
	void check(){
		int l=20,r=20+n-1;
		for(int i=1;i<=n;i++)
			d[i+l-1]=A[i];
		for(int i=1;i<=n-m;i++){
			if(way[i]==1)  d[++r]=(d[l]^d[l+1]),l+=2;
			else  d[--l]=(d[r]^d[r-1]),r-=2;
		}
		bool t=1;
		for(int i=1;i<=m;i++)
			if(B[i]!=d[i+l-1]){ 
				t=0;
				break;
			}
		if(t){
			flag=1;
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<way[i]<<' ';
			cout<<'\n';
		}
	}
	void dfs(int a){
		if(flag)  return ;
		if(a==n-m+1){
			check();
			return ;
		}
		way[a]=1;
		dfs(a+1);
		way[a]=2;
		dfs(a+1);
	}
	void solve(){
		flag=0;
		dfs(1);
		if(!flag)  cout<<"No\n";
	}
}
namespace sub3{
	void solve(){
		int ans=0;
		for(int i=1;i<=n;i++)
			ans^=A[i];
		if(ans==B[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<'\n';
		}
		else  cout<<"No\n";
	}
}
bool med;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>A[i];
		for(int i=1;i<=m;i++)
			cin>>B[i];
		if(n<=16&&m<=16)  sub1_2::solve();
		else if(m==1)  sub3::solve();
		else  cout<<"No\n";
	}
	// cerr<<"Time:"<<fixed<<setprecision(5)<<1.0*(clock()-Time)/CLOCKS_PER_SEC<<"s\n";
	// cerr<<"Memory:"<<fixed<<setprecision(5)<<1.0*(&med-&mst)/1024.0/1024.0<<"MB\n";
	return 0;
}