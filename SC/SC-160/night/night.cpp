#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,m,ch1,ch2,a[252],b[252],qsum[252];
int getsum(int l,int r)
{
	if(l>r) return ch1^qsum[l-1]^qsum[r];
	else return qsum[r]^qsum[l-1];
}
bool check(int l,int r)
{
	int qwq=r+1,lst=r+1,cnt=2;
	while(qwq!=l&&cnt<=m+1)
	{
		if(getsum(lst,qwq)==b[cnt])
		{
			cnt++;
			lst=qwq+1;
			if(lst==n+1) lst=1;
		}
		qwq++;
		if(qwq==n+1) qwq=1;
	}
	if(getsum(lst,qwq)==b[cnt])
		{
			cnt++;
			lst=qwq+1;
		}
	return (cnt==m+1&&qwq==lst-1);
}
void solve()
{
	ch1=ch2=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		ch1^=a[i];
		qsum[i]=ch1;
	}
	for(int i=1;i<=m;i++)
	{
		cin>>b[i];
		ch2^=b[i];
	}
	if(ch1!=ch2)
	{
		cout<<"No\n";
		return;
	}
	if(m==1)
	{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<"\n";
	}
	else
	{
		for(int i=1;i<=n;i++)
		{
			int r=i,q=0;
			while(1)
			{
				if(r==i)
				{
					if(q==0) q=1;
					else break;
				}
				if(getsum(i,r)==b[1])
				{
					if(check(i,r))
					{
						cout<<"Yes\n";
						for(int i=1;i<=n-m;i++) cout<<"1 ";
						cout<<"\n";
						return;
					}
				}
				r++;
				if(r==n+1) r=1;
			}
		}
		cout<<"No\n";
		return;
	}
}
signed main()
{
//	ios::sync_with_stdio(0);
//	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}