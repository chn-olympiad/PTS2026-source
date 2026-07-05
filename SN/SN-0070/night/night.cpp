#include <bits/stdc++.h>
#define maxn 255
using namespace std;
int n,m,a[maxn],b[maxn],s,t;
void mian ()
{
	cin>>n>>m; s=t=0;
	for (int i=1;i<=n;i++) cin>>a[i],s^=a[i];
	for (int i=1;i<=m;i++) cin>>b[i],t^=b[i];
	if (s==t)
	{
		cout<<"Yes"<<'\n';
		for (int i=1;i<=n-m;i++) cout<<1<<' '; cout<<'\n';
	}
	else cout<<"No"<<'\n';
}
int main ()
{ freopen ("night.in","r",stdin),freopen("night.out","w",stdout); int T; cin>>T>>T; while (T--) mian(); return 0; }
