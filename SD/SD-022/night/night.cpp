#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	int a[1005],b[1005];
	int d[1005],l;
	int n,m;
	int ans[1005];
	int dfs(int c){
		if(c==n-m){
			for(int i=1;i<=m;i++)if(d[i+l]!=b[i])return 0;
			return 1;
		}
		int x=d[l+1],y=d[l+2];
		d[l+(n-c)+1]=x^y;
		l+=2;
		if(dfs(c+1)){
			ans[c+1]=1;
			return 1;
		}
		l-=2;
		d[l+1]=x,d[l+2]=y;
		x=d[l+(n-c)],y=d[l+(n-c)-1];
		d[l]=x^y;
		l--;
		if(dfs(c+1)){
			ans[c+1]=2;
			return 1;
		}
		l++;
		d[l+(n-c)]=x,d[l+(n-c)-1]=y; 
		return 0;
	}
	void solve(int tc){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n<=16){
			l=500;
			for(int i=1;i<=n;i++)d[i+l]=a[i];
			if(dfs(0)){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<ans[i]<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else if(m==1){
			int x=0;
			for(int i=1;i<=n;i++)x^=a[i];
			if(x==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
	}
	void main(){
		freopen("night.in","r",stdin);
		freopen("night.out","w",stdout);
		ios::sync_with_stdio(0);cin.tie(0);
		int tc,T;
		cin>>tc>>T;
		while(T--)solve(tc);
	}
}
int main(){
	Elaina::main();
}

