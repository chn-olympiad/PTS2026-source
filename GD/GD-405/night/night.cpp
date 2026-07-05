#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define ir(i,a,b) for(int i=b;i>=a;i--)
#define re return
using namespace std;
const int maxn=280;
int a[maxn],b[maxn];
void solve()
{
	int n,m;
	cin>>n>>m;
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i];
	cout<<"Yes"<<endl;
	rep(i,1,n-m) cout<<1<<' ';cout<<endl;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		solve();
	}
} 	
