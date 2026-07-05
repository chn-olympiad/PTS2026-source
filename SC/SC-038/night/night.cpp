#include <bits/stdc++.h>
using namespace std;
int c,T,n,m,a[255],b[255],fl,x;
int ans[255];
void solve(int l,int r,int t)
{
	int type;
	if((((n-r)-(l-1))%3+3)%3==1)
	{
		if(n-r>l-1) type=0;
		else type=1;
	}
	else
	{
		if(n-r>l-1) type=1;
		else type=0;
	}
	int p,f,st;
	if(type==0) p=t-1,f=-1,st=r;
	else p=t+1,f=1,st=l;
	for(int i=st;;p+=f)
	{
		if(p>m) p=1;
		if(p<1) p=m;
		if(p==t)
		{
			x=0;int cnt=0;
			for(int j=i;l<=j && j<=r;j+=f) x^=a[j],cnt++;
			if(cnt%3==0 && x==0) fl=1;
			return;
		}
		if(p<t)
		{
			if(!(l<=i) || !(i<=r)) return;
			x=a[i];i+=f;
			while(l<=i && i<=r && x!=b[p])
			{
				for(int j=1;j<=3;i+=f,j++)
				{
					x^=a[i];
				}
			}
		}
		else
		{
			if(!(l<=i) || !(i<=r)) return;
			x=a[i]^a[i+f];i+=2*f;
			while(l<=i && i<=r && x!=b[p])
			{
				for(int j=1;j<=3;i+=f,j++)
				{
					x^=a[i++];
				}
			}
		}
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>m;x=0;
		for(int i=1;i<=n;i++) cin>>a[i],x^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],x^=b[i];
		if(x)
		{
			puts("NO");
			continue;
		}
		fl=0;
		for(int l=0;l<=n;l++)
		{
			for(int r=l+1;r<=n+1;r++)
			{
				if(l%3==(n-r+1)%3) continue;
				x=0;
				for(int i=1;i<=l;i++) x^=a[i];
				for(int i=r;i<=n;i++) x^=a[i];
				int p=x;
				for(int i=1;i<=m;i++) if(b[i]==p)
				{
					solve(l+1,r-1,i);
					if(fl) break;
				}
				if(fl) break;
			}
			if(fl) break;
		}
		if(!fl && n==m)
		{
			fl=1;
			for(int i=1;i<=n;i++) fl&=a[i]==b[i];
		}
		if(!fl) puts("NO");
		else
		{
			puts("YES");
			for(int i=1;i<=n-m;i++)
			{
				cout<<"1 ";
			}
			cout<<endl;
		}
	}
}