#include<bits/stdc++.h>
using namespace std;
#define int long long
const int p=998244353;
const int N=3e3+5;
int c,T,n,k,sum;
string s,ans;
int dp[N],v[N],from[N];
bool spB()
{
	for(int i=0;i<n;i++)
		if(s[i]!='0')return 0;
	return 1;
}
bool spC()
{
	for(int i=0;i<n;i++)
		if(s[i]!='1')return 0;
	return 1;
}
int f(int m)
{return m>=n?(2*m-n+2)*(n-1)/2:m*(m-1)/2;}
int invf(int m)
{return m>n*(n-1)/2?(m*2/(n-1)-2+n)/2:((int)sqrt(1+8*m)-1)/2;}
void dfs(string x,int k)
{
	if(x.size()>15)
		return ;
	string nx,tp="";
	int r=0;
	nx=x+'0';
	for(int i=nx.size()-1;i>=0;i--)
	{
		tp=nx[i]+tp;
		if(tp<s)r++;
	}
	if(r&&r<k)
		dfs(nx,k-r);
	else if(r==k)
	{
		if(nx.size()<sum)
			sum=nx.size(),ans=nx;
		return ;
	}
	nx=x+'1';tp="";r=0;
	for(int i=nx.size()-1;i>=0;i--)
	{
		tp=nx[i]+tp;
		if(tp<s)r++;
	}
	if(r&&r<k)
		dfs(nx,k-r);
	else if(r==k)
	{
		if(nx.size()<sum)
			sum=nx.size(),ans=nx;
		return ;
	}
	nx='0'+x;tp="";r=0;
	for(int i=0;i<nx.size();i++)
	{
		tp=tp+nx[i];
		if(tp<s)r++;
	}
	if(r&&r<k)
		dfs(nx,k-r);
	else if(r==k)
	{
		if(nx.size()<sum)
			sum=nx.size(),ans=nx;
		return ;
	}
	nx='1'+x;tp="";r=0;
	for(int i=0;i<nx.size();i++)
	{
		tp=tp+nx[i];
		if(tp<s)r++;
	}
	if(r&&r<k)
		dfs(nx,k-r);
	else if(r==k)
	{
		if(nx.size()<sum)
			sum=nx.size(),ans=nx;
		return ;
	}
	return ;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        if((4<=c&&c<=6)||spB())
        {
        	if(s.size()==1||f(n)>k)
        	{
				cout<<"Impossible\n";
        		continue;
			}
			if(f(n)==k)
			{
				cout<<s<<'\n';
				continue;
			}
			for(int i=1;i<=3000;i++)
				v[i]=f(i);
			for(int i=1;i<=k;i++)
			{
				dp[i]=0x3f3f3f3f;
				for(int j=1;v[j]<=i;j++)
					if(dp[i-v[j]]+1<=dp[i])
						dp[i]=dp[i-v[j]]+1,
						from[i]=i-v[j];
			}
			for(;from[k];k=from[k])
			{
				for(int i=1;i<=invf(k-from[k]);i++)
					cout<<'0';
				cout<<'1';
			}
			for(int i=1;i<=invf(k);i++)
				cout<<'0';
			cout<<'\n';
			continue;
		}
        if((1<=c&&c<=3)||n<=15)
        {
        	for(int i=0;i<n;i++)
        	{
        		string tp="";
        		for(int j=i;j<n;j++)
        		{
        			tp=tp+s[j];
        			if(tp<s)k--;
				}
			}
			sum=0x3f3f3f3f;
			ans="";
			dfs(s,k);
			cout<<ans<<'\n';
			continue;
		}
		if((7<=c&&c<=9)||spC())
		{
			if(f(n)>k)
        	{
				cout<<"Impossible\n";
        		continue;
			}
			if(f(n)==k)
			{
				cout<<s<<'\n';
				continue;
			}
			cout<<"?\n";
			continue;
		}
    }
    return 0;
}
