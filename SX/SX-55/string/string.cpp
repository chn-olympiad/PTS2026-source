#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll c,t,n,k;
bool flag=0;
string s;
char adds[30],ns[30];
void dfs(ll step,ll b)
{
//	cout<<step<<" "<<b<<" ";
//	for(ll i=0;i<step;i++) cout<<adds[i];
//	cout<<" this is adds"<<endl;
	if(step==b)
	{
		for(ll i=0;i<=step;i++)
		{
			ll cnt=0;
			char ls[30],rs[30];
			for(ll j=0;j<i;j++) ls[j]=adds[j];
			for(ll j=i;j<step;j++) rs[j-i]=adds[j];

			for(ll j=0;j<i;j++) ns[j]=ls[j];
			for(ll j=0;j<n;j++) ns[j+i]=s[j];
			for(ll j=0;j<step-i;j++) ns[j+i+n]=rs[j];
			//for(ll j=0;j<step+n;j++) cout<<ns[j];
			//cout<<" this is ns"<<endl;
			for(ll l=0;l<step+n;l++)
			{
				string nows;
				for(ll r=l;r<step+n;r++)
				{
					nows=nows+ns[r];
					if(nows<s) cnt++;
				}
			}
			if(cnt==k)
			{
				flag=1;
				return ;
			}
		}
		//cout<<endl;
		return ;
	}
	adds[step]='0';
	dfs(step+1,b);
	if(flag) return ;
	adds[step]='1';
	dfs(step+1,b);
	if(flag) return ;
	adds[step]=' ';
}
void solve()
{
	flag=0;
	for(ll i=0;i<=15-n;i++)
	{
		dfs(0,i);
		if(flag)
		{
			//cout<<i<<" "<<n<<endl;
			for(ll j=0;j<i+n;j++) cout<<ns[j];
			cout<<endl;
			break;
		}
	}
	if(!flag) cout<<"Impossible"<<endl;
}
void solve2()
{
	if(n*(n+1)/2-1>k)
	{
		cout<<"Impossible"<<endl;
		return ;
	}
	if(n*(n+1)/2-1==k)
	{
		cout<<s<<endl;
		return ;
	}
	ll nown=n*(n+1)/2-1,lnown=0,step=n;
	while(k!=0)
	{
		//cout<<nown<<" "<<step<<" "<<k<<endl;
		while(k-nown>=0)
		{
			//cout<<nown<<" "<<step<<" "<<k<<" "<<n<<endl;
			step++;
			if(step>n) step=n;
			lnown=nown;
			nown+=step;
			if(step==n) nown--;
			if(k-nown>=0) s=s+'0';
		}
		k-=lnown;
		step=0;
		nown=0;
		lnown=0;
		if(k==0) break;
		s=s+'1';
	}
	cout<<s<<endl;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		if(s=="0")
		{
			cout<<"Impossible"<<endl;
			continue;
		}
		if(c>=1&&c<=3) solve();
		else if(c>=4&&c<=6) solve2();
	}
/*
1 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
}
