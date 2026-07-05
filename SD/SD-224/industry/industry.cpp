#include<bits/stdc++.h>
using namespace std;
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const int N=5e5+5;
int C,n,dep[N],d[N],st[N][40],dis[N],h[N],cnt,vis[N],mxx[N],sz[N];
struct edge
{
	int nxt,to;
}e[N];
void add(int x,int y)
{
	e[++cnt].nxt=h[x];
	e[cnt].to=y;
	h[x]=cnt;
}
void dfs(int x,int fa)
{
	sz[x]=0;mxx[x]=0;
	for(int i=h[x];i;i=e[i].nxt)
	{
		int y=e[i].to;
		if(y==fa)continue;
		st[y][0]=x;
		dep[y]=dep[x]+1;
		dfs(y,x);
		mxx[x]=max(mxx[x],mxx[y]);
		sz[x]+=sz[y];
	}
	mxx[x]=max(mxx[x],dep[x]);
	sz[x]++;
}
int lca(int x,int y)
{
	if(dep[x]<dep[y])swap(x,y);
	for(int i=25;i>=0;i--)if(dep[st[x][i]]>=dep[y])x=st[x][i];
	if(x==y)return x;
	for(int i=25;i>=0;i--)if(st[x][i]!=st[y][i])x=st[x][i],y=st[y][i];
	return st[x][0];
}
void upd(int x)
{
	vis[x]=1;
	if(x!=1)upd(st[x][0]);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	C=read();n=read();
	if(C==1)
	{
		for(int i=1;i<n;i++)
		{
			int a=read(),b=read();
			d[a]++;
			d[b]++;
		}
		int rt=0;
		for(int i=1;i<=n;i++)if(d[i]!=1)rt=i;
		int q=read();
		for(int i=1;i<=q;i++)
		{
			int s=read(),t=read(),o1=read(),o2=read(),R=read();
			if(s==t)
			{
				cout<<1<<'\n';
				continue;
			}
			if(o1==1&&o2==1)
			{
				if(s==rt||t==rt)
				{
					if(s==t)cout<<1<<'\n';
					else
					{
						if(R==1)cout<<2<<'\n';
						else cout<<4<<'\n';
					}
				}
				else
				{
					if(R==1)cout<<3<<'\n';
					if(R==2)cout<<7<<'\n';
					if(R>=3)cout<<9<<'\n';
				}
			}
			if(o1==0&&o2==0)
			{
				if(s==rt)
				{
					if(R==1)
					{
						if(t==rt)cout<<1<<'\n';
						else cout<<0<<'\n';
					}
					else cout<<1<<'\n';
				}
				else
				{
					if(t==rt)
					{
						if(R>=2)cout<<1<<'\n';
						else cout<<0<<'\n';
					}
					else
					{
						if(R>=3)cout<<1<<'\n';
						else
						{
							if(s==t)cout<<1<<'\n';
							else cout<<0<<'\n';
						}
					}
				}
			}
			if(o1==1&&o2==0)
			{
				if(s==rt)
				{
					if(R==1||s==t)cout<<1<<'\n';
					else cout<<2<<'\n';
				}
				else
				{
					if(t==rt)
					{
						if(R==1)cout<<1<<'\n';
						else cout<<2<<'\n';
					}
					else cout<<min(R,3)<<'\n';
				}
			}
			if(o1==0&&o2==1)
			{
				if(s==rt)cout<<min(R,2)<<'\n';
				else
				{
					if(t==rt)cout<<min(R,2)<<'\n';
					else cout<<min(R,3)<<'\n';
				}
			}
		 } 
		return 0;
	}//chaojidafentao,buyao98,buyao998,zhiyao1998,4fendaihuijia(haibuyidingbiruwangjiafropen)
	for(int i=1;i<n;i++)
	{
		int a=read(),b=read();
		add(a,b);
		add(b,a);
	}
	int q=read();
	dep[1]=1;
	dfs(1,0);
	if(C==2)
	{
		for(int i=1;i<=23;i++)for(int j=1;j<=n;j++)st[j][i]=st[st[j][i-1]][i-1];
		for(int i=1;i<=q;i++)
		{
			int s=read(),t=read(),o1=read(),o2=read(),R=read();
			if(s==t)
			{
				cout<<1<<'\n';
				continue;
			}
			if(o1*o2==1)
			{
				int lc=lca(s,t);
				cout<<dep[s]+dep[t]-dep[lc]*2+1<<'\n';
			}
			else
			{
				if(o1==0&&o2==0&&s!=t)cout<<0<<'\n';
				else cout<<1<<'\n';
			}
		}
		return 0;
	}
	if(C==3||C==4)
	{
		int mx=0,opk=1,cmx;
		for(int i=1;i<=n;i++)
		{
			if(dep[i]>mx)
			{
				mx=dep[i];
				opk=i;
			}
			else cmx=max(cmx,dep[i]);
		}
		upd(opk);
		for(int i=1;i<=q;i++)
		{
			int s=read(),t=read(),o1=read(),o2=read(),R=read();
			if(s==t)
			{
				cout<<1<<'\n';
				continue;
			}
//			if(st[t][0]!=s)
//			{
//				cout<<0<<'\n';
//				continue;
//			}
			bool flag=0;
			for(int i=h[s];i;i=e[i].nxt)
			{
				int y=e[i].to;
				if(y==t)continue;
				if(dep[s]>dep[y])
				{
					if(vis[s]){if(dep[y]+cmx>mxx[t]-dep[t]||dep[y]+cmx==mxx[s]-dep[t]&&sz[1]-sz[s]>sz[t])flag=1;}
					else if(dep[y]+mx>mxx[t]-dep[t]||dep[y]+mx==mxx[s]-dep[t]&&sz[1]-sz[s]>sz[t])flag=1;
				}
				else if(mxx[y]-dep[y]>mxx[t]-dep[t]||mxx[y]-dep[y]==mxx[t]-dep[t]&&sz[y]>sz[t])flag=1;
			}
			if(flag)cout<<0<<'\n';
			else cout<<1<<'\n';
		}
		return 0;
	}
	while(q--)
	{
		int s=read(),t=read(),o1=read(),o2=read(),r=read();
		dep[s]=1;
		dfs(s,0);
		int sum=0;
//		for(int i=1;i<=n;i++)cout<<i<<" "<<mxx[i]<<" "<<dep[i]<<'\n';
//		bool flag=0;
		for(int i=1;i<=n;i++)
		{
//			if(i==s||i==t)continue;
			if(mxx[i]-dep[i]>mxx[t]-dep[t]||mxx[i]-dep[i]==mxx[t]-dep[t]&&sz[i]>sz[t])sum++;
		}
//		cout<<sum<<'\n';
		if(sum>=r)cout<<0<<'\n';
		else cout<<1<<'\n';
	}
	return 0;
}//yexushigaozhongzuihouyipiandaimale,xiegejiangjin5KBqingzhuyixia
//bachuantongtifangzuihouyidao,nimeishiba,suanle,fanzhengyemeiyiyi,woshizhongduoshiyiOIerzhongyiyuan,gaibianbuliaoshenme,jinnianCSPhuoxuhuizaijian
