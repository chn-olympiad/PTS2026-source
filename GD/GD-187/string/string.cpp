#include<bits/stdc++.h>
using namespace std;
int c,T,n,K;
string a;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d%d",&n,&K);
		cin>>a;
		if(c<=3)
		{
			bool complete=0;
			for(int k=n;k<=15;k++)
			{
				for(int j=0;j<(1<<k);j++)
				{
					string s="";
					for(int l=0;l<k;l++)
					{
						if(j&(1<<l)) s+='1';
						else s+='0';
					}
					int check=0;
					for(int i=0;i<=k-n;i++)
					{
						bool flag=1;
						for(int j=i;j<i+n;j++)
							if(s[j]!=a[j-i])
								{flag=0;break;}
						if(flag) {check=1;break;}
					}
					if(!check) continue;
					int sum=0;
					for(int l=0;l<k;l++)
					{
						string q="";
						for(int r=l;r<k;r++)
						{
							q+=s[r];
							if(q<a) sum++;
							if(sum>K) break;
						}
						if(sum>K) break;
					}
					if(sum==K) 
					{
						cout<<s<<endl;
						complete=1;
						break;
					}
				}
				if(complete) break;
			}
			if(!complete) printf("Impossible\n");
		}
		else if(c>=4&&c<=6)
		{
			if(K<n*(n+1)/2-1||n==1) printf("Impossible\n");
			else 
			{
				K=K-n*(n+1)/2+1;
				int u=K/(n-1);
				K=K%(n-1);
				string chu="";
				for(int i=1;i<=n+u-min(u,n);i++)
					chu+='0';
				string o="",ans="";
				for(int i=1;i<=200;i++) ans+='1';
				for(int i=min(u,n);i>=0;i--)
				{
					string q=o;
					int sum=K+i*(n-1);
					while(sum)
					{
						q+='1';
						int p=1;
						while(sum>=p)
						{
							sum-=p,q+='0';
							if(p<n-1) p++;
						}
					}
					o+='0'; 
					if(q.size()<ans.size()) ans=q;
				}
				cout<<chu+ans<<endl;
			}
		}
		else printf("Impossible\n");
	}
	return 0;
}
