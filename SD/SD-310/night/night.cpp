#include<bits/stdc++.h>
using namespace std;
long long cc,t,n,m;
long long aa[1005],a[1005],b[1005],c[1005],d[1005];
int e[1005],he=1;
bool ok=0;
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	if(cc<=2)
	{
		while(t--)
		{
			cin>>n>>m;
			ok=1;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			for(int i=0;i<=pow(2,n-m);i++)
			{
				ok=1;
				for(int j=1;j<=n;j++)aa[n+j]=a[j];
				int l=i,ll=n+1,rr=n+n;
				for(int j=1;j<=n-m;j++)
				{
					if(l&1)
					{
						ll--;
						aa[ll]=aa[rr]^aa[rr-1];
						rr-=2;
					}
					else 
					{
						rr++;
						aa[rr]=aa[ll]^aa[ll+1];
						ll+=2;
					}
					l/=2;
				}
				for(int j=ll;j<=rr;j++)
				{
					if(aa[j]!=b[j-ll+1])ok=0;
				}
				if(ok)
				{
					cout<<"Yes"<<endl;
					l=i;
					for(int j=1;j<=n-m;j++)
					{
						if(l&1)cout<<2<<" ";
						else cout<<1<<" ";
						l/=2;
					}
					cout<<endl;
					break;
				}
			}
			if(!ok)cout<<"No"<<endl;
		}
		return 0;
	}
	if(cc==3)
	{
		while(t--)
		{
			cin>>n>>m;
			ok=1;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			int aaa=0;
			for(int i=1;i<=n;i++)aaa^=a[i];
			if(aaa=b[1])
			{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<1<<" ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		return 0;
	}
	return 0;
}

