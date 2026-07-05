#include<stdio.h>
int n,m,op,a,b,fir[100005],num,x,y,r;
struct ss{int ed,nxt;}bia[200005];
namespace op2
{
	int fa[100005][20],dep[100005];
	void dfs(int wh,int fas)
	{
		fa[wh][0]=fas;dep[wh]=dep[fas]+1;
		for(int i=1;i<=17;i++)
		fa[wh][i]=fa[fa[wh][i-1]][i-1];
		for(int i=fir[wh];i;i=bia[i].nxt)
		if(bia[i].ed!=fas) dfs(bia[i].ed,wh);
	}
	int dis(int x,int y)
	{
		int as=x,at=y;
		if(dep[x]<dep[y]) x^=y^=x^=y;
		for(int i=17;i>=0;i--)
		if(dep[fa[x][i]]>=dep[y])
		x=fa[x][i];if(x==y)
		return dep[as]+dep[at]-2*dep[x];
		for(int i=17;i>=0;i--)
		if(fa[x][i]!=fa[y][i])
		x=fa[x][i],y=fa[y][i];
		return dep[as]+dep[at]-2*dep[fa[x][0]];
	}
	void solve()
	{
		dfs(1,0);scanf("%d",&m);while(m--)
		{
			scanf("%d%d%d%d%d",&x,&y,&a,&b,&r);
			if((!a)&&(!b)) printf("%d\n",(x==y));
			else if(a&&b) printf("%d\n",dis(x,y)+1);
			else printf("1\n");
		}
	}
}
void op1()
{
	int rot;if(bia[1].ed==bia[3].ed||bia[1].ed==bia[4].ed)
	rot=bia[1].ed;else rot=bia[2].ed;
	scanf("%d",&m);while(m--)
	{
		scanf("%d%d%d%d%d",&x,&y,&a,&b,&r);
		if(x==y) printf("1\n");
		else if((!a)&&(!b))
		{
			if(x==rot) printf("%d\n",(y==rot?1:2)<=r);
			else printf("%d\n",(y==x?1:(y==rot?2:3))<=r);
		}
		else if(a&&b)
		{
			if(x==rot||y==rot) 
			{
				if(r==1) printf("2\n");
				else printf("4\n");
			}
			else
			{
				if(r==1) printf("3\n");
				else if(r==2) printf("7\n");
				else printf("9\n");
			}
		}
		else
		{
			if(x==rot||y==rot)
			{
				if(r==1) printf("1\n");
				else printf("2\n");
			}
			else 
			{
				if(r==1) printf("1\n");
				else if(r==2) printf("2\n");
				else printf("3\n");
			}
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&op,&n);
	for(int i=1;i<n;i++) scanf("%d%d",&a,&b),
	bia[++num].ed=b,bia[num].nxt=fir[a],fir[a]=num,
	bia[++num].ed=a,bia[num].nxt=fir[b],fir[b]=num;
	if(op==2) return op2::solve(),0;
	if(op==1) return op1(),0;
}
