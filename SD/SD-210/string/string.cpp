#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define fi first
#define se second
using namespace std;
const int N=200+10;
const int K=3000+10;
const int inf=0x3f3f3f3f3f3f3f3f;
int n,k;
int c,T;
string s;
void solve1()
{
	for(int len=n;len<=15;len++)
	{
		for(int i=0;i<(1<<len);i++)
		{
			string t;
			for(int j=1;j<=len;j++) t+=(char)('0'+((i>>(j-1))&1));
			bool ck=0;
			for(int j=0;j+n-1<len;j++)
			{
				bool is=1;
				for(int l=1;l<=n;l++) if(t[j+l-1]!=s[l-1]) is=0;
				if(is)
				{
					ck=1;
					break;
				}
			}
			if(!ck) continue;
			int num=0;
			for(int j=0;j<len;j++)
			{
				bool fl=0;
				for(int l=0;j+l<len;l++)
				{
					if(fl)
					{
						num++;
						continue;
					}
					if(l==n) break;
					if(s[l]<t[j+l]) break;
					if(l<n-1) num++;
					if(s[l]>t[j+l]) fl=1;
				}
			}
			if(num==k)
			{
				cout<<t<<endl;
				return ;
			}
		}
	}
	cout<<"Impossible"<<endl;
}
int f[K],fr[K],tot[N];
void solve2()
{
	if(n*(n-1)/2>k)
	{
		cout<<"Impossible"<<endl;
		return ; 
	}
	cout<<s;
	k-=n*(n-1)/2;
	f[0]=0;
	memset(tot,0,sizeof(tot));
	memset(f,0x3f,sizeof(f));
	memset(fr,0x3f,sizeof(fr));
	f[0]=0;
	for(int i=0;i+n-1<=k;i++)
	{
		if(f[i]==inf) continue;
		if(f[i+n-1]>f[i]+1) f[i+n-1]=f[i]+1,fr[i+n-1]=i;
	}
	for(int i=1;i<n;i++)
	{
		int num=i*(i+1)/2;
		for(int j=0;j+num<=k;j++)
		{
			if(f[j]==inf) continue;
			if(f[j+num]>f[j]+i+1) f[j+num]=f[j]+i+1,fr[j+num]=j;
		}
	}
	int x=k;
	while(k)
	{
		tot[f[k]-f[fr[k]]]++;
		k=fr[k];
	}
	for(int i=1;i<=n;i++)
	{
		int num=tot[i];
		while(num--)
		{
			if(i!=1) cout<<"1";
			for(int j=1;j<=max(1ll,i-1);j++) cout<<'0';
		}
	}
	cout<<endl;
}
void solve()
{
	cin>>n>>k;
	cin>>s;
	if(c<=3)
	{
		solve1();
		return ; 
	}
	if(c<=6)
	{
		solve2();
		return ;
	}
	cout<<"Impossible"<<endl;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
