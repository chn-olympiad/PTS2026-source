#include <bits/stdc++.h>

using namespace std;

const int N=3e5+10;
int c,t,n,k,f[N],g[N],a[N],pre[N];
char s[N];
vector <int > p,rs;

void dfs(int nw)
{
	if(nw>15) return ;
	int cnt=0,flag=0;
	vector <int > kl;
	for(int i=1;i<=nw;i++) 
	{
		kl.push_back(a[i]);
		vector <int > v;
		for(int j=i;j<=nw;j++) 
		{
			v.push_back(a[j]);
			if(v<p) cnt++;
			if((!(v<p))&&(!(v>p))) flag=1;
		}
	}	
	if(flag==1&&cnt==k) 
	{
		if((int)rs.size()==0) rs=kl;
		else if(kl.size()<rs.size()) rs=kl;
	}
	for(int j=0;j<2;j++) 
	{
		a[nw+1]=j;
		dfs(nw+1); 
	}
	return ;
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--) 
	{
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		p.clear();
		for(int i=1;i<=n;i++) p.push_back(s[i]-'0');
		if(c<=3) 
		{
			dfs(0);
			if(rs.size()!=0)
			{
				for(int k:rs) printf("%d",k);
				printf("\n");
			}
			else printf("Impossible\n");
		}
		else if(4<=c&&c<=6)
		{
			memset(f,0x3f,sizeof(f));
			for(int i=1;i<=k+10;i++) 
			{
				for(int j=1;j<n;j++) g[i]+=max(0,i-j+1);
			}
			for(int i=n;i<=k+5;i++) if(g[i]<=k) f[g[i]]=min(f[g[i]],i),pre[g[i]]=i;
			for(int i=1;i<=k;i++) 
			{
				for(int j=1;j<=k+5;j++) if(i+g[j]<=k&&f[i+g[j]]>f[i]+j+1) 
				{
					f[i+g[j]]=f[i]+j+1;
					pre[i+g[j]]=j;
				}
			}
			if(f[k]>1e9) printf("Impossible\n");
			else 
			{
				int nw=k,flag=0;
				while(nw)
				{
					if(flag==1) printf("1");
					for(int i=1;i<=pre[nw];i++) printf("0");
					nw=nw-g[pre[nw]],flag=1;
				}
				printf("\n");	
			}
			for(int i=1;i<=k+10;i++) g[i]=f[i]=pre[i]=0;
		} 
		rs.clear(); 
	}
	return 0;
} 