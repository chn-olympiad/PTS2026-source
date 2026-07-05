#include<bits/stdc++.h>
using namespace std;

const int N=250;

int tid,t;
int n,m;
int a[N+5],b[N+5];

namespace tt1{
	const int MAX=45,B=15;
	
	int l,r;
	int c[N+5];
	
	void wk1(){
		int x=0;
		x^=c[l];
		++l;
		x^=c[l];
		++l;
		++r;
		c[r]=x;
		return;
	}
	
	void wk2(){
		int x=0;
		x^=c[r];
		--r;
		x^=c[r];
		--r;
		--l;
		c[l]=x;
		return;
	}
	
	void output(int st){
		for(int i=0;i<n-m;++i){
			int x=((st&(1<<i))!=0);
			cout<<x+1<<' ';
		}
		cout<<'\n';
		return;
	}
	
	int ck(int st){
		l=B+1;
		r=B+n;
		for(int i=1;i<=n;++i){
			c[B+i]=a[i];
		}
		for(int i=0;i<n-m;++i){
			int x=((st&(1<<i))!=0);
			if(x==0){
				wk1();
			}
			else{
				wk2();
			}
		}
		for(int i=1;i<=m;++i){
			if(b[i]!=c[l+i-1]){
				return 0;
			}
		}
		return 1;
	}
	
	void solve(){
		for(int i=0;i<(1<<(n-m));++i){
			if(ck(i)==1){
				cout<<"Yes\n";
				output(i);
				return;
			}
		}
		cout<<"No\n";
		return;
	}
}

namespace tt2{
	void solve(){
		int xr=0;
		for(int i=1;i<=n;++i){
			xr^=a[i];
		}
		if(xr!=b[1]){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i){
				cout<<"1 ";
			}
			cout<<"\n";
		}
		return;
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>tid>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
		}
		for(int i=1;i<=m;++i){
			cin>>b[i];
		}
		if(1<=tid && tid<=2){
			tt1::solve();
		}
		else if(tid==3){
			tt2::solve();
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}//answer 12pts
