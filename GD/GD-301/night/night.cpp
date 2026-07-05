#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255],p[20],d[40],ok,ans[20];
void dg(int x)
{
	if(ok) return;
	if(x==n-m+1)
	{
		int l=21,r=n+20;
		for(int i=1;i<=n;i++){
			d[i+20]=a[i];
		}
		for(int i=1;i<=n-m;i++){
			if(p[i]==1) d[++r]=d[l]^d[l+1],l+=2;
			else d[--l]=d[r]^d[r-1],r-=2;
		}
		for(int i=1;i<=m;i++){
			if(d[l+i-1]!=b[i]) return;
		}
		ok=1;
		for(int i=1;i<=n-m;i++){
			ans[i]=p[i];
		}
		return;
	}
	p[x]=1;dg(x+1);
	p[x]=2;dg(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c<=2)
		{
			ok=0;
			dg(1);
			if(!ok) cout<<"No"<<endl;
			else{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<ans[i]<<" ";
				}
				cout<<endl;
			}
		}
	}
	return 0;
}
