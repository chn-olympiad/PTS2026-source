# include <cstdio>
# include <vector>
# include <algorithm>
using namespace std;
int Tid,n,Q,ls[200007],nx[400007],e[400007];
int em,du[200007],fu[200007],bz[2007][2007];
int sx1[72],sy1[72],ff1,ff2,fa[200007][22],bh[200007];
int dep[200007],dp[200007],S,T,f[200007][27];
vector <int> lc[2007];
int min(int x,int y){return x<y?x:y;}
int max(int x,int y){return x>y?x:y;}
void input(int x,int y)
{
	em++;
	e[em]=y;
	nx[em]=ls[x];
	ls[x]=em;
}
void dg1(int x,int y)
{
	for(int i=1;i<=20;i++) fa[x][i]=fa[fa[x][i-1]][i-1];
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		fa[e[i]][0]=x;
		dep[e[i]]=dep[x]+1;
		dg1(e[i],x);
	}
}
void dg2(int x,int y)
{
	dp[x]=1;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		fu[e[i]]=x;
		dg2(e[i],x);
		dp[x]=max(dp[x],dp[e[i]]+1);
	}
}
int dg3(int x,int y)
{
	if(dp[x]>dp[y]) return 1;
	if(dp[x]<dp[y]) return -1;
	if(x==y) return 0;
	vector <int> ss,tt;
	int ss1=0,tt1=0;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==fu[x]) continue;
		ss.push_back(e[i]);
		ss1++;
	}
	for(int i=ls[y];i;i=nx[i])
	{
		if(e[i]==fu[y]) continue;
		tt.push_back(e[i]);
		tt1++;
	}
	if(ss1==0&&tt1==0) return 0;
	if(ss1==0) return -1;
	if(tt1==0) return 1;
	for(int i=1;i<ss1;i++)
	for(int j=0;j<ss1-i;j++)
	{
		if(dg3(ss[j],ss[j+1])==-1) swap(ss[j],ss[j+1]);
	}
	for(int i=1;i<tt1;i++)
	for(int j=0;j<tt1-i;j++)
	{
		if(dg3(tt[j],tt[j+1])==-1) swap(tt[j],tt[j+1]);
	}
	for(int i=0;i<min(ss1,tt1);i++)
	{
		int p=dg3(ss[i],tt[i]);
		if(p!=0) return p;
	}
	if(ss1>tt1) return 1;
	else if(ss1==tt1) return 0;
	else return -1;
}
void dg4(int x,int y)
{
	int gs=0;
	dp[x]=1;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		dg4(e[i],x);
		fu[e[i]]=x;
		dp[x]=max(dp[x],dp[e[i]]+1);
		bh[e[i]]=++gs;
	}
}
void dg5(int x,int y,int ans)
{
	int max1=0,max2=0;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		if(dp[e[i]]>max1) max2=max1,max1=dp[e[i]];
		else max2=max(max2,dp[e[i]]);
	}
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		int p=max1;
		if(dp[e[i]]==max1) p=max2;
		f[x][bh[e[i]]]=max(p+1,ans);
	}
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		dg5(e[i],x,f[x][bh[e[i]]]+1);
	}
}
int dg6(int x,int y,int z1,int z2)
{
	int ans1=0,ans2=0;
	if(z1==fu[x]) ans1=dp[x];
	else ans1=f[x][bh[z1]];
	if(z2==fu[y]) ans2=dp[y];
	else ans2=f[y][bh[z2]];
	if(ans1>ans2) return 1;
	if(ans1<ans2) return -1;
	if(x==y) return 0;
	vector <int> ss,tt;
	int ss1=0,tt1=0;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==z1) continue;
		ss.push_back(e[i]);
		ss1++;
	}
	for(int i=ls[y];i;i=nx[i])
	{
		if(e[i]==z2) continue;
		tt.push_back(e[i]);
		tt1++;
	}
	if(ss1==0&&tt1==0) return 0;
	if(ss1==0) return -1;
	if(tt1==0) return 1;
	for(int i=1;i<ss1;i++)
	for(int j=0;j<ss1-i;j++)
	{
		if(dg6(ss[j],ss[j+1],x,x)==-1) swap(ss[j],ss[j+1]);
	}
	for(int i=1;i<tt1;i++)
	for(int j=0;j<tt1-i;j++)
	{
		if(dg6(tt[j],tt[j+1],y,y)==-1) swap(tt[j],tt[j+1]);
	}
	for(int i=0;i<min(ss1,tt1);i++)
	{
		int p=dg6(ss[i],tt[i],x,y);
		if(p!=0) return p;
	}
	if(ss1>tt1) return 1;
	else if(ss1==tt1) return 0;
	else return -1;
}
int lca(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--)
	{
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--)
	{
		if(fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
	}
	return fa[x][0];
}
int dis(int x,int y)
{
	int p=lca(x,y);
	return dep[x]+dep[y]-2*dep[p];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&Tid);
	if(Tid==1)
	{
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			du[x]++,du[y]++;
		}
		int rt=0;
		for(int i=1;i<=n;i++)
		{
			if(du[i]==n-1) rt=i;
		}
		scanf("%d",&Q);
		for(int happy=1;happy<=Q;happy++)
		{
			int x,y,ox,oy,z;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&z);
			ff1=ff2=0;
			if(ox==0) sx1[++ff1]=x;
			else
			{
				if(x==y) sx1[++ff1]=x;
				else if(x==rt||y==rt) sx1[++ff1]=x,sx1[++ff1]=y;
				else sx1[++ff1]=x,sx1[++ff1]=y,sx1[++ff1]=rt;
			}
			if(oy==0) sy1[++ff2]=y;
			else
			{
				if(x==y) sy1[++ff2]=y;
				else if(x==rt||y==rt) sy1[++ff2]=x,sy1[++ff2]=y;
				else sy1[++ff2]=x,sy1[++ff2]=y,sy1[++ff2]=rt;
			}
			int ans=0;
			for(int i=1;i<=ff1;i++)
			for(int j=1;j<=ff2;j++)
			{
				int p=0;
				if(sx1[i]==sy1[j]) p=1;
				else if(sy1[j]==rt||sx1[i]==rt) p=2;
				else p=3;
				if(p<=z) ans++;
			}
			printf("%d\n",ans);
		}
		return 0;
	}
	if(Tid==2)
	{
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			input(x,y),input(y,x);
		}
		dep[1]=1;
		dg1(1,0);
		scanf("%d",&Q);
		for(int happy=1;happy<=Q;happy++)
		{
			int x,y,ox,oy,z;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&z);
			if(ox==0&&oy==0)
			{
				if(x==y) printf("1\n");
				else printf("0\n");
			}
			else if(ox==0||oy==0) printf("1\n");
			else printf("%d\n",dis(x,y)+1);
		}
		return 0;
	}
	if(Tid==3||Tid==4)
	{
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			input(x,y),input(y,x);
			du[x]++,du[y]++;
		}
		dg4(1,0);
		dg5(1,0,0);
		scanf("%d",&Q);
		for(int happy=1;happy<=Q;happy++)
		{
			int x,y,ox,oy,z;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&z);
			int ans=1;
			int pan=0;
			for(int i=ls[x];i;i=nx[i])
			{
				if(e[i]==y) pan=1;
			}
			if(pan==0) ans=2;
			for(int i=ls[x];i;i=nx[i])
			{
				if(ans==2) break;
				if(e[i]==y) continue;
				if(dg6(e[i],y,x,x)==1)
				{
					ans++;
					break;
				}
			}
			if(ans<z) printf("1\n");
			else printf("0\n");
		}
		return 0;
	}
	if(Tid==5||Tid==6||Tid==7||Tid==8)
	{
		scanf("%d",&n);
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%d%d",&x,&y);
			input(x,y),input(y,x);
		}
		scanf("%d",&Q);
		for(int happy=1;happy<=Q;happy++)
		{
			int x,y,ox,oy,z;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&z);
			dg2(x,0);
			int ans=0;
			for(int i=1;i<=n;i++)
			{
				if(ans==z) break;
				if(dg3(i,y)==1) ans++;
			}
			if(ans<z) printf("1\n");
			else printf("0\n");
		}
		return 0;
	}
}
