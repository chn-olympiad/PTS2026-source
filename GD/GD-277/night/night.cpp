#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
ll t,n,m,a[505],b[505],c[505],s[505],z[505],ans,x,y,i,j,l,r;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin>>t>>t;
	z[0]=1;
	for(i=2;i<=10;i++)
	{
		if(i&1)
		{
			if(z[i-1]==1) z[i]=-1;
			else z[i]=z[i-1]+1;
		}
		else
		{
			if(z[i>>1]!=-1) z[i]=z[i>>1]^1;
			else z[i]=-1;
		}
	}
	while(t--)
	{
		cin>>n>>m;
		x=y=0;
		for(i=1;i<=n;i++)
		{
			cin>>a[i];
			x^=a[i];
		}
		for(i=1;i<=m;i++)
		{
			cin>>b[i];
			y^=b[i];
		}
		if(x!=y)
		{
			cout<<"No\n";
			continue;
		}
		if(n==m)
		{
			for(i=1;i<=n;i++) if(a[i]!=b[i]) break;
			if(i<=n) cout<<"No\n";
			else cout<<"Yes\n\n";
			continue;
		}
		if(m==1)
		{
			cout<<"Yes\n";
			for(i=1;i<n;i++) cout<<"1 ";
			cout<<"\n";
			continue;
		}
		if(m==2)
		{
			for(i=1;i<=n;i++) s[i]=s[i-1]^a[i];
			for(i=0;i<n;i++) for(j=i+1;j<=n;j++)
			{
				if(z[i+(n-j>>1)+(n-j)%2*2]!=-1&&z[j-i]!=-1&&(s[i]^s[j])==b[2-(z[i+(n-j>>1)+(n-j)%2*2]^z[j-i])]&&(i!=0||j!=n))
				{
					cout<<"Yes\n";
					x=i; y=n-j;
					while(x>=2||y>=2)
					{
						while(x>=2)
						{
							cout<<"1 ";
							y++;
							x-=2;
						}
						while(y>=2)
						{
							cout<<"2 ";
							x++;
							y-=2;
						}
					}
					if(x)
					{
						y=j-i;
						x=0;
					}
					else
					{
						x=j-i;
						y=0;
					}
					while(x>=2||y>=2)
					{
						while(x>=2)
						{
							cout<<"1 ";
							y++;
							x-=2;
						}
						while(y>=2)
						{
							cout<<"2 ";
							x++;
							y-=2;
						}
					}
					cout<<"\n";
					i=n+1;
					break;
				}
			}
			if(i==n) cout<<"No\n";
			continue;
		}
		if(n-m<=16)
		{
			for(i=0;i<(1<<n-m);i++)
			{
				l=n+1; r=n+n;
				for(j=1;j<=n;j++) c[n+j]=a[j];
				for(j=0;j<n-m;j++)
				{
					if(i&(1<<j))
					{
						c[l-1]=c[r]^c[r-1];
						r-=2;
						l--;
					}
					else
					{
						c[r+1]=c[l]^c[l+1];
						l+=2;
						r++;
					}
				}
				for(j=l;j<=r;j++) if(c[j]!=b[j-l+1]) break;
				if(j>r)
				{
					cout<<"Yes\n";
					for(j=1;j<=n-m;j++) cout<<((i&(1<<j))>0)+1<<" ";
					cout<<"\n";
					break;
				}
			}
			if(i==(1<<n-m)) cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(i=1;i<=n-m;i++) cout<<"1 ";
		cout<<"\n";
	}
	return 0;
}
