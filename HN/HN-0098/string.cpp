#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k,f[2005][2005],dis[2005][2005];
bool cmp(string s1,string s2)
{
	for(int i=0;i<min(s1.size(),s2.size());i++)
	{
		if(s1[i]<s2[i]) return 1;
		if(s1[i]>s2[i]) return 0;
	}
	if(s1.size()<s2.size()) return 1;
	return 0;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		string s;
		cin>>s;
		if(c<=3&&c>=1)
		{
			bool fl=0;
			for(int i=n;i<=15;i++)
			{
				for(int j=0;j<(1<<i);j++)
				{
					string y="";
					for(int k=1;k<=i;k++)
					{
						if(j&(1<<(k-1)))
						{
							y+="1";
						}
						else y+="0";
					}
					if(y.find(s)==string::npos) continue;
					int tot=0;
					for(int k=1;k<=i;k++)
					{
						string yy="";
						for(int p=k;p<=i;p++)
						{
							yy+=y[p-1];
							if(cmp(yy,s)) tot++;
						}
					}
					if(tot==k)
					{
						cout<<y<<'\n';
						fl=1;
						break;
					}
				}
				if(fl) break;
			}
			if(!fl) cout<<"Impossible\n";
			continue;
		}
		if(c>=4&&c<=6)
		{
			if(n*(n+1)/2-1>k)
			{
				cout<<"Impossible\n";
				continue;
			}
			if(k==0)
			{
				cout<<s<<'\n';
				continue;
			}
			if(n==1)
			{
				cout<<"Impossible\n";
				continue;
			}
			memset(f,0x3f,sizeof(f));
			f[0][0]=0;
			for(int i=1;i<=k;i++)
			{
				for(int j=1;j<=k;j++)
				{
					for(int s=1;s<n&&s*(s+1)/2<=j;s++)
					{
						if(f[i][j]>f[i-1][j-s*(s+1)/2]+s+1)
						{
							f[i][j]=f[i-1][j-s*(s+1)/2]+s+1;
							dis[i][j]=s;
						}
					}
				}
			}
			for(int i=0;i<=k;i++)
			{
				f[i][k]=0x3f3f3f3f3f3f3f3f;
				for(int j=0;j<k-n*(n-1)/2;j++)
				{
					int p=j+n*(n-1)/2;
					if((k-p)%(n-1)==0)
					{
						int pp=(k-p)/(n-1)+n;
						if(f[i][k]>f[i][j]+pp)
						{
							f[i][k]=f[i][j]+pp;
							dis[i][k]=-((k-p)/(n-1));
						}
					}
				}
			}
			int w=-1;
			for(int i=0;i<=k;i++)
			{
				if(f[i][k]<=1e9)
				{
					if(w==-1||f[w][k]>f[i][k]) w=i;
				}
			}
			if(w==-1)
			{
				cout<<"Impossible\n";
				continue;
			}
			int ww=k;
			string ans="";
			while(w||ww)
			{
				if(dis[w][ww]<0)
				{
					for(int i=dis[w][ww];i<0;i++) ans+="0";
					for(int i=1;i<n;i++) ans+="0";
					ans+="1";
					ww=ww-n*(n-1)/2+dis[w][ww]*(n-1);
				}
				else
				{
					for(int i=1;i<=dis[w][ww];i++) ans+="0";
					ans+="1";
					ww=ww-dis[w][ww]*(dis[w][ww]+1)/2;
					w--;
				}
			}
			reverse(ans.begin(),ans.end());
			for(int i=1;i<ans.size();i++) cout<<ans[i];
			cout<<'\n';
			continue;
		}
	}
	return 0;
}
