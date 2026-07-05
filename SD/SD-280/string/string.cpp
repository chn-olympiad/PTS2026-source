#include<bits/stdc++.h>
#define int long long 
using namespace std;
int c,t;
int n,k;
string s;
map<string,int>mp;
int s1[205],s2[205];
bool b[205][205];
string ans;
bool flag=0;
void dfs2(int x,int len,int len1)
{
	if(x>len)
	{
		string p="";
		for(int i=0;i<len1;i++)
			p+=(char(s1[i]+'0'));
		p+=s;
		for(int i=0;i<len;i++)
			p+=(char(s2[i]+'0'));
//		cout<<"p="<<p<<"\n"; 
		int l=p.size();
		int sum=0;
		for(int i=0;i<l;i++)
		{
			string q="";
			for(int j=i;j<l;j++)
			{
				q+=p[j];
				sum+=(q<s);
			}
		} 
		if(sum==k)
		{
			ans=p;
			flag=1;
		}
		return ;
	}
	dfs2(x+1,len,len1);
	if(flag)
		return ;
	s2[x-1]=1;
	dfs2(x+1,len,len1);
	if(flag)
		return ;
}
void dfs1(int x ,int len1,int len2)
{
	if(flag)
		return ;
	if(x>len1)
	{
		dfs2(1,len2,len1);
		return;
	}
	dfs1(x+1,len1,len2);
	
	s1[x-1]=1;
	dfs1(x+1,len1,len2);
}
signed main()
{
	//I am furry
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	string oo="";
	for(int i=1;i<=200;i++)
	{
		oo+='0';
		mp[oo]=1; 
	}
	while(t--)
	{
		flag=0;
		ans="";
		scanf("%lld%lld",&n,&k);
		for(int i=1;i<=20;i++)
			for(int j=1;j<=20;j++)
				b[i][j]=0;
		cin>>s;
		int tem=15-n;
		for(int g=0;g<=tem;g++)
		{
			for(int i=0;i<=g;i++)
			{
				int j=g-i;
//						cout<<"i="<<i<<" j="<<j<<"\n";
				b[i][j]=1;
				for(int d=0;d<=15;d++)
					s1[d]=s2[d]=0;
				dfs1(1,i,j);
				if(flag)
					break;
				if(flag)
					break;
			}
			if(flag)
				break;
		}
		
		if(flag)
			cout<<ans<<"\n";
		else
			cout<<"Impossible\n";
	}//ÀÏÌì±£ÓÓ 
	return 0;
}
