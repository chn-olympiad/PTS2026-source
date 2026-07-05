#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,s,t,o_x,o_y,r;
inline int read()
{
  int ans=0,b=1;
  char c;
  c=getchar();
  while(c>'9'||c<'0')
  {
   if(c=='-')  b=-b;
   c=getchar();  	
  }	
  while(c>='0'&&c<='9')
  {
   ans=ans*10+c-'0';
   c=getchar();	
  }
  return ans*b;
}
struct s
{
  int from,to;	
}a[N*2];
int head[N],tot;
void add(int from,int to)
{
  tot++;
  a[tot].from=head[from];
  a[tot].to=to;
  head[from]=tot;	
} 
int fa[N],dep[N],hei[N],bj[N],son[N];
void as(int x)
{
  int i,b=0,dep_low=0x3f,dep_high=0;
  bj[x]=1;
  for(i=head[x];i!=0;i=a[i].from)
  {
   int d=a[i].to;
   if(bj[d]==0)  
   {	
    fa[d]=x;
   	son[x]=1;
    as(d);
    if(dep[d]<dep_low)  dep_low=dep[d];
	if(dep[d]>dep_high)  dep_high=dep[d];  
   }
  }
  if(son[x]==0)  {dep[x]=1;hei[x]=1;}
  else  {dep[x]=dep_low+1;hei[x]=dep_high;}	
}
int main()
{
  freopen("industry.in","r",stdin);
  freopen("industry.out","w",stdout);	
  ios::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  int c;
  c=read();
  n=read();
  n--;
  int i,j;
  int u,v;
  for(i=1;i<=n;i++)
  {
   u=read();v=read();
   add(u,v);
   add(v,u);	
  }
  m=read();
  for(i=1;i<=m;i++)
  {
   cin>>s>>t>>o_x>>o_y>>r;
   memset(bj,0,sizeof(bj));
   if(r<1)  {cout<<0<<'\n';continue;}
   if(s==t)  {cout<<1<<'\n';continue;}
   bj[s]=1;
   as(s);
   for(j=1;j<=n;j++)
   if(dep[t]>dep[j]||hei[t]>hei[j])  r--;
   if(r==0)  {cout<<1<<'\n';continue;}
   else  cout<<0<<'\n';
  }

return 0;	
} 
