#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,k,a[20];
string s;
bool b;
bool check(int m)
{
	int bz=0,ans=0;
	for(int i=1;i<=m;i++)
	{
		for(int j=i;j<=m;j++,ans++)
		{
			if(a[j]+'0'<s[j-i]) ans+=m-j+1;
			if(a[j]+'0'!=s[j-i]) break;
			if(j-i+1==n){ bz=1;break;}
		}
	}
	return (bz&&ans==k);
}
void dfs(int x,int m)
{
	if(x>m){ b=(check(m) ? 1 : b);return ;}
	a[x]=0,dfs(x+1,m);
	if(b) return ;
	a[x]=1,dfs(x+1,m);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c>=1&&c<=3)
		{
			int ans=0;
			for(int i=n;i<=15;i++)
			{
				b=0,dfs(1,i),ans=i;
				if(b==1) break;
			}
			if(b==1){ for(int i=1;i<=ans;i++) cout<<a[i];}
			else cout<<"Impossible";
		}
		else if(c>3&&c<7)
		{
			if(k<=n*(n+1)/2-1)
			{
				if(k==n*(n+1)/2-1)
				{ for(int i=0;i<n;i++) cout<<s[i];}
				else cout<<"Impossible";
				cout<<"\n";continue ;
			}
			int ans=(k-n*(n+1)/2+1)/(n-1),g=0,m;
			int y=(k-n*(n+1)/2+1)%(n-1),x,l,res;
			x=y,m=ans;
			while(x>0)
			{
				ans++,l=1;
				while(l<=x) x-=l,ans++,l+=(l<(n-1));
			}
			for(int i=1;i<=m;i++)
			{
				res=m-i,x=y+i*(n-1);
				while(x>0)
				{
					res++,l=1;
					while(l<=x) x-=l,res++,l+=(l<(n-1));
				}
				if(res<ans) ans=res,g=i;
			}
			for(int i=1;i<=n+m-g;i++) cout<<"0";
			x=y+g*(n-1);
			while(x>0)
			{
				cout<<"1";l=1;
				while(l<=x){ x-=l,l+=(l<n-1);cout<<"0";}
			}
		}
		else
		{
			cout<<s;
			for(int j=n;j<n+126;j++) cout<<j%2;
		}
		cout<<"\n";
	}
	return 0;
}
