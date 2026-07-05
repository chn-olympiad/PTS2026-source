#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5;
struct edg
{
	int nxt,t,w;
}e[maxn+5<<1];
int d[maxn+10],fst[maxn+10],dep[maxn+10],sz[maxn+10],sn[maxn+10];
int dfn[maxn+10],fth[maxn+10],tp[maxn+10];
int cnt,c,m,n,u,v,s,t,ox,oy,r,rt,tot;
bool bz[maxn+10];
long long rd()
{
	bool bz=false;
	char ch=getchar();
	long long ans=0;
	while(!isdigit(ch))
	{
		if(ch=='-')
			bz=true;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		ans=(ans<<3)+(ans<<1)+ch-'0';
		ch=getchar();
	}
	if(bz)
		return -ans;
	return ans;
}
void wrt(long long x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x<=9)
		putchar(x+'0');
	else
	{
		wrt(x/10);
		putchar(x%10+'0');
	}
	return;
}
void ad(int x,int y)
{
	e[cnt].t=y;
	e[cnt].nxt=fst[x];
	fst[x]=cnt++;
	return;
}
void dfsa(int x)
{
	int i,y;
	bz[x]=false;
	sz[x]=1;
	for(i=fst[x];~i;i=e[i].nxt)
	{
		if(bz[y=e[i].t])
		{
			fth[y]=x;
			dep[y]=dep[x]+1;
			dfsa(y);
			sz[x]+=sz[y];
			if(!sn[x]||sz[y]>sz[sn[x]])
				sn[x]=y;
		}
	}
	return;
}
void dfsb(int x)
{
	int i,y;
	bz[x]=false;
	dfn[x]=++tot;
	if(sn[x])
	{
		tp[sn[x]]=tp[x];
		dfsb(sn[x]);
	}
	for(i=fst[x];~i;i=e[i].nxt)
	{
		if(bz[y=e[i].t])
		{
			tp[y]=y;
			dfsb(y);
		}
	}
	return;
}
int lca(int x,int y)
{
	int p=x,q=y;
	while(tp[p]!=tp[q])
	{
		if(dep[tp[p]]>dep[tp[q]])
			p=fth[tp[p]];
		else q=fth[tp[q]];
	}
	if(dep[p]<dep[q])
		return p;
	else return q;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int i;
	c=rd();
	n=rd();
	memset(fst,-1,sizeof(fst));
	for(i=1;i<=n-1;++i)
	{
		u=rd();
		v=rd();
		ad(u,v);
		ad(v,u);
		++d[u];
		++d[v];
	}
	m=rd();
	if(c==1)
	{
		for(i=1;i<=n;++i)
		{
			if(d[i]>=2)
			{
				rt=i;
				break;
			}
		}
		if(n==2)
			rt=1;
	}
	dep[1]=1;
	memset(bz,true,sizeof(bz));
	dfsa(1);
	tp[1]=1;
	memset(bz,true,sizeof(bz));
	dfsb(1);
	while(m--)
	{
		s=rd();
		t=rd();
		ox=rd();
		oy=rd();
		r=rd();
		if(c==1)
		{
			if(!ox&&!oy)
			{
				if(r==1)
				{
					if(s==t)
						putchar('1');
					else putchar('0');
				}
				else if(r==2)
				{
					if(s==t||s==rt||t==rt)
						putchar('1');
					else putchar('0');
				}
				else putchar('1');
			}
			else if(ox^oy)
			{
				if(r==1)
					putchar('1');
				else if(r==2)
				{
					if(s==t)
						putchar('1');
					else putchar('2');
				}
				else
				{
					if(s==t)
						putchar('1');
					else if(s==rt||t==rt)
						putchar('2');
					else putchar('3');
				}
			}
			else
			{
				if(r==1)
				{
					if(s==t)
						putchar('1');
					else if(s==rt||t==rt)
						putchar('2');
					else putchar('3');
				}
				else if(r==2)
				{
					if(s==t)
						putchar('1');
					else if(s==rt||t==rt)
						putchar('4');
					else putchar('7');
				}
				else
				{
					if(s==t)
						putchar('1');
					else if(s==rt||t==rt)
						putchar('4');
					else putchar('9');
				}
			}
			putchar('\n');
			continue;
		}
		if(r==1)
		{
			if(!ox&&!oy)
			{
				if(s==t)
					putchar('1');
				else putchar('0');
			}
			else if(ox^oy)
				putchar('1');
			else wrt(dep[s]+dep[t]-(dep[lca(s,t)]<<1)+1);
			putchar('\n');
			continue;
		}
		if(s==t)
		{
			putchar('1');
			putchar('\n');
			continue;
		}
		if(r==n)
		{
			u=dep[s]+dep[t]-(dep[lca(s,t)]<<1)+1;
			if(!ox&&!oy)
				putchar('1');
			else if(ox^oy)
				wrt(u);
			else wrt(1ll*u*u);
			putchar('\n');
			continue;
		}
		if(r==2)
		{
			if(!ox&&!oy)
			{
				if(s==t||fth[s]==t||fth[t]==s)
					putchar('1');
				else putchar('0');
			}
			else if(ox^oy)
			{
				if(s==t)
					putchar('1');
				else putchar('2');
			}
			else wrt(3*(dep[s]+dep[t]-(dep[lca(s,t)]<<1)+1)-2);
			putchar('\n');
			continue;
		}
		putchar('0');
		putchar('\n');
	}
	return 0;
}
