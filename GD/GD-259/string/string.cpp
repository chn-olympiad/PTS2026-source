#include<bits/stdc++.h>
using namespace std;
const int M=205,N=3010,INF=0x3f3f3f3f;
int c,t,n,k,f,m,g[N],p[N];string x;
bool pd(int l)
{
	m=(1<<l)-1;
	for(int i=0;i<=m;++i)
	{
		int pd=0;
		for(int j=n-1;j<l;++j)
		{
			pd=1;
			for(int p=0;p<n;++p)if((x[p]-'0')!=((i>>(j-n+p+1))&1)){pd=0;break;}
			if(pd)break;
		}
		if(!pd)continue;
		int s=0;
		for(int j=0;j<l;++j)
		{
			if(s>k)break;
			for(int p=j,now=0;p<l;++p,++now)
			{
				if((now<n)&&((x[now]-'0')>((i>>p)&1)))
				{
					s+=l-p;
					break;
				}
				else if((now<n)&&((x[now]-'0')==((i>>p)&1)))
				{
					if(now<n-1)++s;
				}
				else break;
			}
		}
		if(s==k)
		{
			for(int j=0;j<l;++j)cout<<((i>>j)&1);
			return 1;
		}
	}
	return 0;
}
int ck(int i)
{
	int t=min(i,n-1);
	return t*(i+1)-t*(t+1)/2;
} 
void dfs(int t)
{
	if(g[t]!=INF)return;
	else if(!t){g[t]=0,p[t]=0;return;}
	g[t]=INF+1;
	for(int i=1;ck(i)<=t;++i)
	{
		if(ck(i)==t)
		{
			g[t]=i+1,p[t]=i;
			return;
		}
		dfs(t-ck(i));
		if(g[t-ck(i)]+i+1<g[t])g[t]=g[t-ck(i)]+i+1,p[t]=i;
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	std::ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>x;
		if(n<=15&&c>=1&&c<=3)
		{
			f=0;
			for(int i=n;i<=15;++i)
			{
				if(pd(i))
				{
					f=1;
					break;
				}
			}
			if(!f)cout<<"Impossible";
			cout<<'\n';
			continue;
		}
		else if(c>=4&&c<=6)
		{
			if(k<ck(n))
			{
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<N;++i)g[i]=INF;
			f=0;
			for(int i=n;ck(i)<=k;++i)
			{
				if(k==ck(i))
				{
					for(int j=0;j<i;++j)cout<<'0';
					f=1;
					break;
				}
				dfs(k-ck(i));
				if(g[k-ck(i)]+i+1<g[k])
				{
					g[k]=g[k-ck(i)]+i+1,p[k]=i;
				}
			}
//			for(int i=0;i<=k;++i)
//				if(g[i]<INF)cout<<i<<':'<<g[i]<<' ';cout<<'\n';
			if(f);
			else if(g[k]<INF)
			{
				for(int i=0;i<p[k];++i)cout<<'0';
//				k=g[k-ck(p[k])];
				k-=ck(p[k]);
				while(k>0)
				{
					cout<<'1';
					for(int i=0;i<p[k];++i)cout<<'0';
					k-=ck(p[k]);
				}
			}
			else cout<<"Impossible";
			cout<<'\n';
			continue;
		}
		else
		{
			cout<<"Impossible\n";
			continue;
		}
	}
	return 0;
}
