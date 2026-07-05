#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define ls k<<1
#define rs k<<1|1
using namespace std;
const int N=2e3+10;//
int n,k,t,c,p[N],Flag;
string s;
bool cmp(int l,int r)
{
	int m=r-l+1;
	int lzt=min(m,n);
	for(int i=l;i<=l+lzt-1;i++)
	{
		if(p[i]<s[i-l]-'0') return 1;
		else if(p[i]>s[i-l]-'0') return 0;
	}
	if(m<n) return 1;
	else return 0;
}
void dfs(int len,int step)
{
	if(Flag) return;
	if(step==len+1)
	{
		bool flag;
		for(int l=1;l+n-1<=len;l++)
		{
			flag=1;
			for(int i=0;i<n;i++)
			{
				if(p[l+i]!=s[i]-'0')
				{
					flag=0;
					break;
				}
			}
			if(flag) break;
		}
		if(!flag) return;
		int ans=0;
		for(int l=1;l<=len;l++)
		{
			for(int r=l;r<=len;r++)
			{
				ans+=cmp(l,r);
				if(ans>k) return;
			}
		}
		if(ans==k) Flag=1;
		return;
	}
	if(Flag) return;
	p[step]=0;
	dfs(len,step+1); 
	if(Flag) return;
	p[step]=1;
	dfs(len,step+1);
}
signed main()
{
	freopen("string.in","r",stdin);//
	freopen("string.out","w",stdout);//
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c<=3)
		{
			for(int len=n;len<=15;len++)
			{
				Flag=0;
				dfs(len,1);
				if(Flag==1) 
				{
					for(int i=1;i<=len;i++) cout<<p[i];
					cout<<'\n';
					break;
				}
			}
			if(!Flag) cout<<"Impossible"<<'\n';
		}
		else if(c>=4&&c<=6)
		{
			if(k<n*(n+1)/2-1) cout<<"Impossible"<<'\n';
			else 
			{
				int len=n-1;
				n=1e6;
				while(k<len*(len+1)/2+n*len&&n>=0) n--;
				int m=0;
				while(k-(len*(len+1)/2+n*len)+m*len<len*(len+1)/2) m++;
				m--;
				m=max(m,0ll);
				for(int i=1;i<=n+len-m;i++) cout<<0;
				k-=len*(len+1)/2+(n-m)*len;
				while(k) 
				{
					while(k<len*(len+1)/2) len--;
					cout<<1;
					for(int i=1;i<=len;i++) cout<<0;
					k-=len*(len+1)/2;
				}
				cout<<'\n';
			}
		}
	}
	return 0;
}
