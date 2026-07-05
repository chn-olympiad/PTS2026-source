#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int C,n,m,to[N<<1],nxt[N<<1],head[N],tot=1;
int sz[N],fa[N],son[N],top[N],dep[N];
int a1[N][2][2],rt1;
void add(int x,int y){to[tot]=y,nxt[tot]=head[x],head[x]=tot++;}
int check(int x,int y)
{
	if(x==rt1)
	{
		if(y==rt1) return 1;
		else return 2;
	}
	else
	{
		if(y==rt1) return 2;
		else if(x==y) return 1;
		else return 3;
	}
}
void dfs1(int x)
{
	sz[x]=1;
	for(int i=head[x];i;i=nxt[i])
	{
		int y=to[i];
		if(y==fa[x]) continue;
		fa[y]=x,dep[y]=dep[x]+1,dfs1(y);
		sz[x]+=sz[y];
		if(sz[y]>sz[son[x]]) son[x]=y;
	}
}
void dfs2(int x,int dq)
{
	top[x]=dq;
	if(!son[x]) return;
	dfs2(son[x],dq);
	for(int i=head[x];i;i=nxt[i])
	{
		int y=to[i];
		if(y!=fa[x]&&y!=son[x]) dfs2(y,y);
	}
}
int lca(int x,int y)
{
	while(top[x]!=top[y])
	{
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	return dep[x]<dep[y]?x:y;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1,lstai=0,lstbi=0,ai,bi;i<n;i++) 
	{
		scanf("%d%d",&ai,&bi),add(ai,bi),add(bi,ai);	
		if(lstai) rt1=(ai==lstai?ai:(bi==lstai?bi:(ai==lstbi?ai:bi)));
		lstai=ai,lstbi=bi;
	}
	dfs1(1),dfs2(1,1);
//	cout<<rt1<<endl;
	scanf("%d",&m);
	int t=1;
	while(m--)
	{
//		cout<<"bh:"<<t++<<endl;
		if(C==1)
		{
			int s,t,ox,oy,r,cnt[2][2]={{0,0},{0,0}};
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			cnt[0][0]=1,a1[1][0][0]=s;
			cnt[0][1]=1,a1[1][0][1]=t;
			if(s==t) cnt[1][0]=cnt[1][1]=1,a1[1][1][0]=a1[1][1][1]=s;
			else if(s==rt1||t==rt1) cnt[1][0]=cnt[1][1]=2,a1[1][1][0]=a1[1][1][1]=s,a1[2][1][0]=a1[2][1][1]=t;
			else cnt[1][0]=cnt[1][1]=3,a1[1][1][0]=a1[1][1][1]=s,a1[2][1][0]=a1[2][1][1]=t,a1[3][1][0]=a1[3][1][1]=rt1;
			int ans=0;
			for(int i=1;i<=cnt[ox][0];i++)
				for(int j=1;j<=cnt[oy][1];j++)
					ans+=check(a1[i][ox][0],a1[j][oy][1])<=r;
			printf("%d\n",ans); 
		}
		if(C==2)
		{
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0)
			{
				if(oy==0) printf("%d\n",s==t);
				else puts("1");
			}
			else 
			{
				if(oy==0) puts("1");
				else printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
			}
		}
	}
	return 0;
}
