#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,k;
string s;
int f[52][2005][52],opt[52][2005][52]; 
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(c==0||(4<=c&&c<=6))
	{
		for(int i=1;i<=50;i++)
			for(int j=0;j<=2000;j++)
				for(int k=0;k<=50;k++)
					f[i][j][k]=1e9;
		for(int x=0;x<=50;x++)f[1][x][x]=2*x;
		for(int i=2;i<=50;i++)
		{
			for(int j=0;j<=2000;j++)
			{
				for(int k=0;k<=50;k++)
				{
					for(int x=0;x<=k;x++)
					{
						if(j<x*i)continue;
						if(f[i][j][x]>f[i-1][j-x*i][k]+x)f[i][j][x]=f[i-1][j-x*i][k]+x,opt[i][j][x]=k;
					}
				}
			}
		}
	}
	while(T--)
	{
		cin>>n>>k;
		cin>>s;
		if(c<=3)
		{
			string ans;
			int cn=0;
			for(int cnt=1;cnt<=15;cnt++)
			{
				int U=(1<<cnt);
				for(int S=0;S<=U;S++)
				{
					string s2;
					for(int j=0;j<cnt;j++)
					{
						if(S&(1<<j))s2+='1';
						else s2+='0';
					}
					int f=0;
					for(int j=0;j+n-1<cnt;j++)
					{
						int f2=0;
						for(int k=1;k<=n;k++)
						{
							if(s2[j+k-1]!=s[k-1])
							{
								f2=1;
								break;
							}
						}
						if(!f2)
						{
							f=1;
							break;
						}
					}
					if(!f)continue;
					int as=0;
					for(int j=0;j<cnt;j++)
					{
						for(int l=1;l<=n&&j+l-1<cnt;l++)
						{
							if(s2[j+l-1]<s[l-1])
							{
								as+=cnt-(j+l-1);
								break;
							}
							else if(s2[j+l-1]>s[l-1])break;
							if(l<n)as++;
						}
					}
					if(as==k)
					{
						cout<<s2<<'\n';
						cn=1;
						break;
					}
				}
				if(cn)break;
			}
			if(!cn)cout<<"Impossible\n";
			continue;
		}
		else if(c<=6)
		{
			int ans=1e9;
			string ANS;
			for(int i=n;i<=k;i++)
			{
				if(k-(n-1)*(n-2)/2-(i-n+1)*(n-1)<0)break;
			//	cout<<k-(n-1)*(n-2)/2-(i-n+1)*(n-1)<<' '<<f[n][k-(n-1)*(n-2)/2-(i-n+1)*(n-1)][0]<<'\n';
				if(i+f[n][k-(n-1)*(n-2)/2-(i-n+1)*(n-1)][0]<ans)
				{
					ans=i+f[n][k-(n-1)*(n-2)/2-(i-n+1)*(n-1)][0];
					ANS="";
					for(int j=1;j<=i;j++)ANS+='0';
					int now=k-(n-1)*(n-2)/2-(i-n+1)*(n-1),cnt=0;
					for(int j=n-1;j>=1;j--)
					{
						int nw=now-(j+1)*cnt;
						int cnt2=opt[j+1][now][cnt];
						for(int k=1;k<=(cnt2-cnt);k++)
						{
							ANS+='1';
							for(int k2=1;k2<=j;k2++)ANS+='0';
						}
						cnt=cnt2,now=nw;
					}
				}
			}
			if(ans==1e9)cout<<"Impossible\n";
			else cout<<ANS<<'\n';
		//	cout<<ans<<' '<<ANS.size()<<'\n';
			continue;
		}
		else if(c<=9)
		{
			int ans=1e9;
			string ANS;
			for(int i=0;i<=70;i++)
			{
				for(int j=n;j<=2000;j++)
				{
					for(int K=0;K<=70;K++)
					{
						int x=(j+K+1+i+j+K)*i/2+(1+K+n-1)*(K+n-1)/2+(j-(n-1))*(n-1);
						if(x==k)
						{
							if(ans>i+j+K)
							{
								ans=i+j+K;
								ANS="";
								for(int l=1;l<=i;l++)ANS+='0';
								for(int l=1;l<=j;l++)ANS+='1';
								for(int l=1;l<=K;l++)ANS+='0';
							}
						}
					}
				}
			}
			if(ans==1e9)cout<<"Impossible\n";
			else cout<<ANS<<'\n';
		//	cout<<ans<<' '<<ANS.size()<<'\n';
			continue;
		}
	}
	return 0;
}
