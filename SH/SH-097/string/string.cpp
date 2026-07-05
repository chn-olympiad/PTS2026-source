#include<bits/stdc++.h>
using namespace std;
#define N 205
int n,k,dp[30005],val[30005],lst[30005];
queue<int> q;
string s;
void show(int x)
{
	if(x<=0) return;
	show(x-val[lst[x]]);
	for(int i=1;i<=lst[x];++i) cout<<0;
	if(x!=k) cout<<1;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c>=4&&c<=6)
		{
			if(n==1)
			{
				cout<<"Impossible\n";
				continue;
			}
			int mx=n-1;
			for(int i=1;i<=n-1;++i) val[i]=i*(i+1)/2;
			for(int i=0;i<=k;++i) dp[i]=1e9;
			for(int i=n;1;++i)
			{
				val[i]=(i+i-n+2)*(n-1)/2;
				if(val[i]>k) break;
				mx=i;
				dp[val[i]]=i;
				lst[val[i]]=i;
				q.push(val[i]);
			}
			while(!q.empty())
			{
				int x=q.front();
				q.pop();
				for(int i=1;i<=mx;++i) if(val[i]&&x+val[i]<=k&&dp[x+val[i]]>dp[x]+i+1)
				{
					dp[x+val[i]]=dp[x]+i+1;
					lst[x+val[i]]=i;
					q.push(x+val[i]);
				}
			}
			if(dp[k]==1e9) cout<<"Impossible";
			else show(k);
			cout<<'\n';
		}
		else if(c>=1&&c<=3)
		{
			bool ok=0;
			for(int len=n;!ok&&len<=15;++len)
			{
				string t('0',len),fin('1',len);
				while(t!=fin)
				{
					int res=0;
					bool vld=0;
					for(int i=0;i<len;++i)
						for(int j=1;i+j-1<len;++j)
						{
							string tt=t.substr(i,j);
							if(tt<s) ++res;
							else if(tt==s) vld=1;
						}
					if(vld&&res==k)
					{
						ok=1;
						cout<<t;
					}
					t[len-1]++;
					for(int i=len-1;i;--i) if(t[i]=='2')
					{
						t[i]='0';
						t[i-1]++;
					}
				}
			}
			if(!ok) cout<<"Impossible";
			cout<<'\n';
		}
		else cout<<"Impossible\n";
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
