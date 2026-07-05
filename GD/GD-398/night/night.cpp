#include<bits/stdc++.h>
#define LL long long
#define rint register int
#define P(i,s,t) for(register int i=s;i<=t;++i)
#define S(i,t,s) for(register int i=t;i>=s;--i)
using namespace std;
const int N=255;
bool T=0;
int n,m;
int a[N*3],b[N];
short c[N];
void dfs(int l,int r,int x){
	if(x>n-m){
		T=1;
		P(i,1,m) if(a[l+i-1]!=b[i]){
			T=0;
			break;
		}
		return ;
	}
	
	
	int aa=a[r],aaa=a[r-1];
	a[l-1]=aa^aaa;
	c[x]=2;
	dfs(l-1,r-2,x+1);
	a[r]=aa,a[r-1]=aaa;
	if(T) return;
	aa=a[l],aaa=a[l+1];
	a[r+1]=aa^aaa;
	c[x]=1;
	dfs(l+2,r+1,x+1);
	a[l]=aa,a[l+1]=aaa;
}
void solve(){
	cin>>n>>m,T=0;
	P(i,1,n) cin>>a[i];
	P(i,1,m) cin>>b[i];
	if(m==1){
		S(i,n,2) a[i-1]^=a[i];
		if(a[1]!=b[1]) cout<<"No\n";
		else{
			cout<<"Yes\n";
			P(i,1,n-1) cout<<"1 ";
			cout<<'\n';
		}
		return ;
	}
	P(i,1,n) a[i+n]=a[i];
	dfs(1,n,1);
	if(T){
		cout<<"Yes\n";
		P(i,1,n-m) cout<<c[i]<<' ';
		cout<<'\n';
	}else cout<<"No\n";
	
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--) solve();
	return 0;
}/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
