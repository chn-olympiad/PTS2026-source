#include <bits/stdc++.h>
using ll=long long;
using namespace std;
const int N=205,M=2005;

namespace Sub1 
{
	const int N=15;
	
	int n,k;
	string s,t;
	
	void solve()
	{
		cin>>n>>k>>s;
		t.resize(15);
		for(int i=1;i<=15;i++)
		{
			for(int msk=0;msk<(1<<i);msk++)
			{
				for(int p=0;p<i;p++) t[p]=(msk>>p&1)+'0';
				int res=0;
				bool flag=0;
				for(int l=0;l<i;l++)
				{
					int now=0;
					for(int r=l;r<i;r++)
					{
						if(now==0)
						{
							if(r-l+1>n) ;
							else if(s[r-l]>t[r]) now=1,res++;
							else if(s[r-l]<t[r]) now=-1; 
							else if(n>r-l+1) res++;
							else flag=1;
						}
						else if(now==1) res++;
					}
				}
				if(res==k&&flag)
				{
					for(int p=0;p<i;p++) cout<<t[p];
					cout<<'\n';
					return ;
				}
			}
		}
		cout<<"Impossible\n";
	}
};

namespace Sub2 
{
	const int N=2005,M=2005;
	
	int n,k;
	string s,t;
	int val[N];
	int dp[M][2];
	pair<pair<int,int>,int> pre[M][2];
	
	void solve()
	{
		cin>>n>>k>>s;
		int now=0,len=0,mxl=0;
		while(now<k)
		{
			len++;
//			cout<<len<<" "<<now<<'\n';
			if(now+min(len,n-1)>k) break;
			else now+=min(len,n-1);
			mxl=len;
			val[len]=now;
		}
		memset(dp,0x3f,sizeof dp);
		dp[0][0]=0;
		for(int i=1;i<=mxl;i++)
			for(int j=0;val[i]+j<=k;j++)
			{
				bool flag=i>=n;
				if(dp[j+val[i]][flag]>dp[j][0]+1+i)
					dp[j+val[i]][flag]=dp[j][0]+1+i,pre[j+val[i]][flag]={{j,i},0};
				if(dp[j+val[i]][1]>dp[j][1]+1+i)
					dp[j+val[i]][1]=dp[j][1]+1+i,pre[j+val[i]][1]={{j,i},1};
			}
//		return ;
		if(dp[k][1]>=1e9) cout<<"Impossible\n";
		else 
		{
			string res;
			int nowx=k,nowy=1;
			while(1)
			{
				int nx=pre[nowx][nowy].first.first,len=pre[nowx][nowy].first.second,ny=pre[nowx][nowy].second;
//				cout<<nx<<" "<<ny<<'\n';
				for(int i=1;i<=len;i++) res+='0';
				nowx=nx,nowy=ny;
				if(!nowx) break;
				res+='1';
			}
			cout<<res<<'\n';
		}
	}
};

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,_;cin>>c>>_;
	while(_--) 
	{
		if(c<=3) Sub1::solve();
		else if(c<=6) Sub2::solve();
	}
	return 0;
}
