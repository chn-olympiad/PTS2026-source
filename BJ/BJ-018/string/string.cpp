#include<bits/stdc++.h>
using namespace std;

const int N=3000;

int tid,t;
int n,m;
char ch;
int s[N+5];

namespace tt1{
	const int lim=15;
	
	int a[lim+5];
	
	int ck(int ln,int st,int ct){
		int dt=ln-n;
		int cr=0;
		for(int i=0;i<ct;++i){
			++cr;
			a[cr]=((st&(1<<i))!=0);
		}
		for(int i=1;i<=n;++i){
			++cr;
			a[cr]=s[i];
		}
		for(int i=ct;i<dt;++i){
			++cr;
			a[cr]=((st&(1<<i))!=0);
		}
		int cnt=0;
		for(int i=1;i<=ln;++i){
			int df=0;
			while(df+i<=ln && df+1<=n && a[df+i]==s[df+1]){
				++df;
				cnt+=(df!=n);
			}
			if(df+1<=n && df+i<=ln && a[df+i]<s[df+1]){
				cnt+=ln-(df+i)+1;
			}
		}
		return (cnt==m);
	}
	
	void solve(){
		for(int i=n;i<=lim;++i){
			for(int j=0;j<(1<<(i-n));++j){
				for(int k=0;k<=(i-n);++k){
					if(ck(i,j,k)==1){
						for(int p=1;p<=i;++p){
							cout<<a[p];
						}
						cout<<'\n';
						return;
					}
				}
			}
		}
		cout<<"Impossible\n";
		return;
	}
}

namespace tt2{
	const int MAX=2000,inf=1e6;
	
	int dp[MAX+5];
	int fm[MAX+5];
	
	int val(int x){
		if(x<n){
			return x*(x+1)/2;
		}
		return n*(n-1)/2+(x-n+1)*(n-1);
	}
	
	void solve(){
		if(n==1){
			if(m==0){
				cout<<"0\n";
			}
			else{
				cout<<"Impossible\n";
			}
			return;
		}
		if(m<val(n)){
			cout<<"Impossible\n";
			return;
		}
		for(int i=0;i<=m;++i){
			dp[i]=inf;
			fm[i]=-1;
		}
		for(int i=n;i<=MAX;++i){
			if(val(i)>m){
				break;
			}
			dp[val(i)]=i;
		}
		for(int i=0;i<=m;++i){
			for(int j=1;j<=MAX;++j){
				if(i-val(j)<0){
					break;
				}
				if(dp[i-val(j)]+(j+1)<dp[i]){
					dp[i]=dp[i-val(j)]+(j+1);
					fm[i]=j;
				}
			}
		}
		int px=m;
		while(px!=-1){
			for(int i=1;i<=fm[px];++i){
				cout<<'0';
			}
			if(fm[px]!=-1){
				cout<<'1';
				px-=val(fm[px]);
			}
			else{
				for(int i=1;i<=px;++i){
					cout<<'0';
				}
				break;
			}
		}
		cout<<'\n';
		return;
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>tid>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>ch;
			s[i]=ch-'0';
		}
		if(1<=tid && tid<=3){
			tt1::solve();
		}
		else if(4<=tid && tid<=6){
			tt2::solve();
		}
		else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}//answer 30pts
