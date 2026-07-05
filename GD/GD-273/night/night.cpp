#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
int n,m;
int a[N],b[N];
int st[N],top;
int anslen,ansopt[N];
bool ok=0;
inline void dfs(int x,int len)
{

	if(ok)return;
	if(!x)
	{
		for(int i=1;i<=m;i++)
			if(b[i]!=a[i])
				return;
		anslen=top;ok=1;
		for(int i=1;i<=top;i++)
			ansopt[i]=st[i];
		return;
	}
	st[++top]=2;
	vector<int>lst;
	for(int i=1;i<=len;i++)
		lst.push_back(a[i]);
	int xx=(a[len]^a[len-1]);
	for(int i=len-2;i;i--)a[i+1]=a[i];
	a[len]=0,a[1]=xx;
	dfs(x-1,len-1);
	st[top]=1;
	int tot=0;
	for(int d:lst)a[++tot]=d;
	xx=(a[1]^a[2]);
	for(int i=3;i<=len;i++)a[i-2]=a[i];
	a[len]=0,a[len-1]=xx;
	dfs(x-1,len-1);
	top--;
}
inline bool check1(int l,int r)
{
	anslen=0;
	int sl=l-1;
	int sr=n-r;
	while(1)
	{
		if(sl>=2)
		{
			sr+=sl/2;
			for(int i=1;i<=sl/2;i++)
				ansopt[++anslen]=1;
			sl%=2;
		}
		else if(sr>=2)
		{
			sl+=sr/2;
			for(int i=1;i<=sr/2;i++)
				ansopt[++anslen]=2;
			sr%=2;
		}
		else break;
	}
	if(sl&&sr)return 0;
	if(!sl&&!sr)return 0;
	if(sl)sl=0,sr=r-l+1;
	else sr=0,sl=r-l+1;
	while(1)
	{
		if(sl>=2)
		{
			sr+=sl/2;
			for(int i=1;i<=sl/2;i++)
				ansopt[++anslen]=1;
			sl%=2;
		}
		else if(sr>=2)
		{
			sl+=sr/2;
			for(int i=1;i<=sr/2;i++)
				ansopt[++anslen]=2;
			sr%=2;
		}
		else break;
	}
	if(sl&&sr)return 0;
	if(sl)return 1;
	return 0;
}
inline bool check2(int l,int r)
{
	anslen=0;
	int sl=l-1;
	int sr=n-r;
	while(1)
	{
		if(sr>=2)
		{
			sl+=sr/2;
			for(int i=1;i<=sr/2;i++)
				ansopt[++anslen]=2;
			sr%=2;
		}
		else if(sl>=2)
		{
			sr+=sl/2;
			for(int i=1;i<=sl/2;i++)
				ansopt[++anslen]=1;
			sl%=2;
		}
		else break;
	}
	if(sl&&sr)return 0;
	if(!sl&&!sr)return 0;
	if(sl)sl=0,sr=r-l+1;
	else sr=0,sl=r-l+1;
	while(1)
	{
		if(sl>=2)
		{
			sr+=sl/2;
			for(int i=1;i<=sl/2;i++)
				ansopt[++anslen]=1;
			sl%=2;
		}
		else if(sr>=2)
		{
			sl+=sr/2;
			for(int i=1;i<=sr/2;i++)
				ansopt[++anslen]=2;
			sr%=2;
		}
		else break;
	}
	if(sl&&sr)return 0;
	if(sl)return 1;
	return 0;
}
inline bool ck(int ar)
{
	int al=0;
	while(1)
	{
		if(al==2&&ar==0)return 1;
		if(ar>1)
		{
			al+=ar/2;
			ar%=2;
		}
		else if(al>1)
		{
			ar+=al/2;
			al%=2;
		}
		else break;
	}
	return 0;
}
int alls[N],tp;
inline void solve(int Tid)
{
	ok=top=anslen=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1)
	{
		int k=0;
		for(int i=1;i<=n;i++)k^=a[i];
		if(k!=b[1]) cout<<"No\n";
		else
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<'\n';
		}
		return;
	}
	else if(m==2)
	{
		int Z=0;
		for(int i=1;i<=n;i++)Z^=a[i];
		for(int i=1;i<=m;i++)Z^=b[i];
		if(Z)
		{
			cout<<"No\n";
			return;
		}
		for(int l=1;l<=n;l++)
		{
			int u=0;
			for(int r=l;r<=n;r++)
			{
				u^=a[r];
				if(u==b[1])
				{
					if(check1(l,r))
					{
						cout<<"Yes\n";
						for(int i=1;i<=anslen;i++)
						{
							cout<<ansopt[i]<<' ';
						}
						cout<<'\n';
						return;
					}
					if(check2(l,r))
					{
						cout<<"Yes\n";
						for(int i=1;i<=anslen;i++)
						{
							cout<<ansopt[i]<<' ';
						}
						cout<<'\n';
						return;
					}
				}
			}
		}
		cout<<"No\n";
	}
	else if(n-m<=16)
	{
		dfs(n-m,n);
		if(!ok)
		{
			cout<<"No\n";
			return;
		}
		cout<<"Yes\n";
		for(int i=1;i<=anslen;i++)
			cout<<ansopt[i]<<' ';
		cout<<'\n';
	}
	else if(Tid>=7&&Tid<=11)
	{
		tp=0;
		int Z=0;
		for(int i=1;i<=n;i++)Z^=a[i];
		for(int i=1;i<=m;i++)Z^=b[i];
		if(Z)cout<<"No\n";
		int u=0;
		int tot=0;
		int pos=4;
		for(int i=4;i<=n;i++)
		{
			u^=a[i];
			tot++;
			if(u==b[pos]&&ck(tot))
			{
				alls[++tp]=tot;
				u=0;
				tot=0;
				pos++;
			}
			if(pos==m+1&&i!=n)
			{
				cout<<"No\n";
				return;
			}
		}
		if(pos!=m+1)
		{
			cout<<"No\n";
		}
		else
		{
			anslen=0;
			while(1)
			{
				int ar=alls[tp];
				int al=0;
				while(1)
				{
					if(al==2&&ar==0)break;
					if(al>=2)
					{
						ar+=al/2;
						for(int i=1;i<=al/2;i++)
							ansopt[++anslen]=1;
						al%=2;
					}
					else if(ar>=2)
					{
						al+=ar/2;
						for(int i=1;i<=ar/2;i++)
							ansopt[++anslen]=2;
						ar%=2;
					}
				}
				tp--;
				if(!tp)break;
			}
			while(1)
			{
				if(anslen==n-m)break;
				ansopt[++anslen]=1;
			}
			cout<<"Yes\n";
			for(int i=1;i<=anslen;i++)
				cout<<ansopt[i]<<' ';
			cout<<'\n';
		}
		return;
	}
	else
	{
		int x=0;
		for(int i=1;i<=n;i++)x^=a[i];
		for(int i=1;i<=m;i++)x^=b[i];
		if(x)
		{
			cout<<"No\n";
		}
		else
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)
				cout<<"1 ";
			cout<<'\n';
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int Tid,T;cin>>Tid>>T;
	while(T--)solve(Tid);
}
