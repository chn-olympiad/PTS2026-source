#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N=205;

int n,k,cr,s[N];
string ss;
string st[1000005];
unordered_map<string,int>f;

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout); 
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	if(1<=c&&c<=3)
	{
		for(int n=1;n<=15;n++) for(int S=0;S<(1<<n);S++) {cr++;for(int i=1;i<=n;i++) st[cr]+=(((S>>(i-1))&1)+'0');}
		sort(st+1,st+cr+1);
		for(int i=1;i<=cr;i++) f[st[i]]=i;
	}
	while(t--)
	{
		cin>>n>>k>>ss; 
		for(int i=0;i<ss.size();i++) s[i+1]=ss[i]-'0';
		if(1<=c&&c<=3)
		{
			int dd=f[ss],lm=16;
			string ans;
			for(int i=1;i<=cr;i++)
			{
				bool flg=0;
				for(int j=0;j+n-1<st[i].size();j++) if(st[i].substr(j,n)==ss) flg=1;
				if(!flg) continue;
				int o=0;
				for(int p=1;p<=st[i].size();p++) for(int q=0;q+p-1<st[i].size();q++) if(f[st[i].substr(q,p)]<dd) o++;
				if(o==k)
				{
					if(lm>st[i].size())
					{
						lm=st[i].size();
						ans=st[i];
					}
				}
			}
			cout<<(lm==16?"Impossible":ans)<<endl;
		}
		else
		{
			for(int i=1;i<=n;i++) for(int j=0;j+i-1<n;j++) if(ss.substr(j,i)<ss) k--;
			cout<<k<<endl;
			if(k<0||n==1) cout<<"Impossible"<<endl;
			else
			{
				int lm=1e9;
				string ans="Impossible";
				for(;k>=0;k-=(n-1))
				{
					string sst=ss;
					int t=k;
					while(t>0)
					{
						sst+='1';
						int l=1,r=n-1;
						while(l<=r)
						{
							int mid=(l+r)>>1;
							if(mid*(mid+1)/2<=t) l=mid+1;
							else r=mid-1;
						}
						t-=((r+1)*r/2);
						while(r--) sst+='0';
					}
					if(!t&&lm>sst.size())
					{
						lm=sst.size();
						ans=sst;
					}
					ss+='0';
				}
				cout<<ans<<endl;
			}
		}
	}
	return 0;
}

