#include<bits/stdc++.h>
#define ll long long
#define ull unsigned ll
#define ld long double
#define pii pair<int,int>
#define ve vector<int>
#define fi first
#define se second
#define pb push_back
#define mid ((l+r)>>1)
#define lx (x<<1)
#define rx (x<<1|1)
#define pcnt __builtin_popcount
using namespace std;
const int N=2026;
int T,n,m,a[N],b[N],c[N];
void slv(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	for(int s=0;s<(1<<(n-m));s++){
		int p=80,nn=n;
		for(int i=1;i<=n;i++)c[p+i]=a[i];
		for(int i=0;i<n-m;i++){
			if(s>>i&1)c[p+nn+1]=c[p+1]^c[p+2],p+=2,nn--;
			else c[p]=c[p+nn]^c[p+nn-1],p--,nn--;
		}
		int ff=1;
		for(int i=1;i<=m;i++)
			if(c[p+i]!=b[i])ff=0;
		if(ff){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++)
				cout<<(s>>i&1?1:2)<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T,cin>>T;
	while(T--)slv();
	return 0;
}