#include<iostream>
#include<cstdio>
#include<cmath>
#include<algorithm>
#include<string>
#include<map>
#include<cstdlib>
#include<ctime>
#include<queue>
#define int long long
const int N=200000;
const int M=200000;
const int mod=998244353;
using namespace std;
int re()
{
  int dfg=0,fgh=1;
  char chh;
  chh=getchar();
  while(chh>'9'||chh<'0')
  {
    if(chh=='-') fgh=-1;
    chh=getchar();
  }
  while(chh>='0'&&chh<='9')
  {
    dfg=(dfg<<1)+(dfg<<3)+chh-'0';
    
  chh=getchar();
  }
  return dfg*fgh;
}

//bool operator<(const ed& a) const{
//return val<a.val;
//}
struct ed
{int to,nxt;}e[M<<1];
int head[N],tot,c,n,m,d[N],x,s,t,ox,oy,r,de[N],fa[N],si[N],so[N],lt[N];
int ra[3000][3000],jz[3000],sd[3000];
struct jd
{
	int xh,s[3000],sm;
}a[3000];
bool gz1(jd xx1,jd xx2){return sd[xx1.xh]<sd[xx2.xh];}
bool gz2(int xx1,int xx2){return jz[xx1]>jz[xx2];}
bool gz3(jd xx1,jd xx2)
{
	int minn=min(xx1.sm,xx2.sm);
	for(int i=1;i<=minn;i++)
	  if(jz[xx1.s[i]]!=jz[xx2.s[i]])
	    return jz[xx1.s[i]]<jz[xx2.s[i]];
	return xx1.sm<xx2.sm;
}
bool dy(jd xx1,jd xx2)
{
	if(xx1.sm!=xx2.sm) return false;
	for(int i=1;i<=xx1.sm;i++)
	  if(jz[xx1.s[i]]!=jz[xx2.s[i]])
	    return false;
	return true;
}
void dfs3(int now,int fath)
{
	sd[now]=1;
	a[now].xh=now;
	for(int i=head[now];i;i=e[i].nxt)
	  if(e[i].to!=fath)
	  {
		  a[now].s[++a[now].sm]=e[i].to;
		  dfs3(e[i].to,now);
		  sd[now]=max(sd[now],sd[e[i].to]+1);
	  }
}
void dfs(int now,int fath,int dee)
{
	fa[now]=fath;
	de[now]=dee;
	si[now]=1;
	for(int i=head[now];i;i=e[i].nxt)
	{
		if(fath!=e[i].to)
		{
			dfs(e[i].to,now,dee+1);
			si[now]+=si[e[i].to];
			if(si[e[i].to]>si[so[now]]) so[now]=e[i].to;
			}
    }
}
void dfs2(int now,int ltt)
{
	lt[now]=ltt;
	if(!so[now]) return;
	dfs2(so[now],ltt);
	for(int i=head[now];i;i=e[i].nxt)
	  if(e[i].to!=fa[now]&&e[i].to!=so[now])
	    dfs2(e[i].to,e[i].to);
}
void add(int u,int v)
{
	e[++tot].nxt=head[u];
	e[tot].to=v;
	head[u]=tot;
	e[++tot].nxt=head[v];
	e[tot].to=u;
	head[v]=tot;
}
int lca(int d1,int d2)
{
	while(lt[d1]!=lt[d2])
	{
		if(de[lt[d1]]<de[lt[d2]]) swap(d1,d2);
		d1=fa[lt[d1]];
		}
	if(de[d1]<de[d2]) swap(d1,d2);
	return d2;
}
using namespace std;
signed main()
{
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);
  c=re();
  n=re();
  if(c==1)
  {
	  for(int i=1;i<n;i++) {d[re()]++;d[re()]++;}
	  for(int i=1;i<=n;i++) if(d[i]>1) x=i;
	  m=re();
	  while(m--)
	  {
		  s=re();
		  t=re();
		  ox=re();
		  oy=re();
		  r=re();
		  if(s==t){printf("1\n"); continue;}
		  if(s==x||t==x)
		  {
			  if(ox&&oy)
			  {
				  if(r==1){printf("2\n"); continue;}
				  else {printf("4\n"); continue;}
			  }
			  else if(ox||oy)
			  {
				  if(r==1){printf("1\n"); continue;}
				  else {printf("2\n"); continue;}
			  }
			  else
			  {
				  if(r==1){printf("0\n"); continue;}
				  else {printf("1\n"); continue;}
			  }
		  }
		  else
		  {
			  if(ox&&oy)
			  {
				  if(r==1){printf("3\n"); continue;}
				  else if(r==2) {printf("7\n"); continue;}
				  else{printf("9\n"); continue;}
			  }
			  else if(ox||oy)
			  {
				  if(r==1){printf("1\n"); continue;}
				  else if(r==2) {printf("2\n"); continue;}
				  else {printf("3\n"); continue;}
			  }
			  else
			  {
				  if(r<=2){printf("0\n"); continue;}
				  else {printf("1\n"); continue;}
			  }
		  }
	  }
	  return 0;
	  }
  if(c==2)
  {
	  x=n-1;
	  while(x--) add(re(),re());
	  dfs(1,0,0);
	  dfs2(1,1);
	  m=re();
	  while(m--)
	  {
		  
		  s=re();
		  t=re();
		  ox=re();
		  oy=re();
		  r=re();
		  if(ox&&oy) printf("%lld\n",de[s]+de[t]-(int)2*de[lca(s,t)]+(int)1);
		  else if(ox||oy||s==t) printf("1\n");
		  else printf("0\n");
	  }
	  return 0;
	  }
  if(c>=5&&c<=6)
  {
	  x=n-1;
	  while(x--) add(re(),re());
	  for(int g=1;g<=n;g++)
     {
		 tot=0;
		 dfs3(g,0);
		 sort(a+1,a+n+1,gz1);
		 for(int i=1,j=1;j<=n;i++)
		 {
			int l=j,r;
		    while(sd[a[j].xh]==i) j++;
		    r=j-1;
		    for(int k=l;k<=r;k++) sort(a[k].s+1,a[k].s+a[k].sm+1,gz2);	 
		    sort(a+l,a+r+1,gz3);
		    jz[a[l].xh]=++tot;
		    for(int k=l+1;k<=r;k++)
		      if(dy(a[k],a[k-1]))
		        jz[a[k].xh]=++tot;
		      else
		        jz[a[k].xh]=tot;
		 }
		 ra[g][a[n].xh]=1;
		 for(int k=n-1;k>0;k--)
		   if(dy(a[k],a[k+1]))
		     ra[g][a[k].xh]=ra[g][a[k+1].xh];
		      else
		        ra[g][a[k].xh]=ra[g][a[k+1].xh]+1;
		 }
	   m=re();
	   while(m--)
	   {
		   
		  
		  s=re();
		  t=re();
		  ox=re();
		  oy=re();
		  r=re();
		  if(ra[s][t]<=r) printf("1\n");
		  else printf("0\n");
		   }
  }
  return 0;
}
