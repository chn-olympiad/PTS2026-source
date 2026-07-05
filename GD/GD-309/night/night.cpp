#include <bits/stdc++.h>
#define ll long long
#define pb push_back
using namespace std;
const int N=255;
const ll MOD=998244353;
int n,m;
int a[N],b[N],s[N];
void work1()
{
	for(int i=0;i<(1<<(n-m));i++){
		
	}
}
void work2()
{
	if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++) sum=sum^a[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<1<<" ";cout<<'\n';
		}
		else cout<<"No\n";
		return ;
	}
	for(int i=1;i<=n;i++) s[i]=s[i-1]^a[i];
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			int x=s[j]^s[i-1],y=s[i-1]^s[n]^s[j];
			if(x==b[1]&&y==b[2]){
				
			}
		}
	}
	cout<<"No\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr);
	ios::sync_with_stdio(false);
	
	int c,T;cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c<=6) work2();
	}
}
