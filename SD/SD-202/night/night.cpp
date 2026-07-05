#include<bits/stdc++.h>
using namespace std;
const int N=260; 
int KSCD_,n,m,a[N],b[N],c[N<<2],lp,rp;
bool chk(int S)
{
	lp=n+1,rp=n*2;
	for(int i=1;i<=n;i++) c[n+i]=a[i];
	for(int i=0;i<n-m;i++)
	{
		if((S>>i)&1) lp--,c[lp]=(c[rp]^c[rp-1]),rp-=2;
		else rp++,c[rp]=(c[lp]^c[lp+1]),lp+=2;
	}
	for(int i=1;i<=m;i++) if(c[lp+i-1]!=b[i]) return false;
	return true;
}
void sol()
{
	cin>>n>>m; int sa=0,sb=0;
	for(int i=1;i<=n;i++) cin>>a[i],sa^=a[i];
	for(int i=1;i<=m;i++) cin>>b[i],sb^=b[i];
	if(sa!=sb) {cout<<"No\n"; return;}
	if(n==m)
	{
		bool tf=true;
		for(int i=1;i<=n;i++) tf&=(a[i]==b[i]);
		if(!tf) cout<<"No\n";
		else cout<<"Yes\n\n";
		return;
	}
	if(m==1)
	{
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<1<<' ';
		cout<<'\n'; return;
	}
	if(n-m<=18) for(int S=0;S<(1<<(n-m));S++) if(chk(S))
	{
		cout<<"Yes\n";
		for(int i=0;i<n-m;i++) cout<<((S>>i)&1)+1<<' ';
		cout<<'\n'; return;
	}
	cout<<"No\n";
}
int main()
{
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	int TT; cin>>KSCD_>>TT;
	while(TT--) sol();
	return 0;
}
