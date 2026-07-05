#include<cstdio>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<string>
#include<map>
#include<queue>
#include<cstdlib>
#include<ctime>
#define int long long
const int N=5200;
const int M=5200;
const int mod=998244353;
using namespace std;
int re()
{
	int fgh=1,dfg=0;
	char chh;
	chh=getchar();
	while(chh<'0'||chh>'9')
	{
		if(chh=='-') fgh=-1;
	chh=getchar();
		}
	while(chh>='0'&&chh<='9')
    {
		dfg=(dfg<<3)+(dfg<<1)+chh-'0';
	chh=getchar();
		}
	return fgh*dfg;
}
int c,t,n,tot,head[N],x,y,ans,sum;
int p[N][N],l[N],r[N],L[N],R[N],si[N],P[N][N][2]; 
int ny[N];
int ksm(int ds,int zs)
{
	int mc=1;
	while(zs)
	{
		if(zs%2) mc=mc*ds%mod;
		ds=ds*ds%mod;
		zs/=2;
	}
	return mc;
}
struct ed
{
	  int val,to,nxt;
  /*operator <(const ed& a) const{
  val<a.val;
}*/
}e[M<<1];
void add(int u,int v)
{
	e[++tot].nxt=head[u];
	e[tot].to=v;
	head[u]=tot;
	return;
}
void dfs(int now,int fa)
{
	//printf("%lld %lld\n",now,fa);
	int d=0,bj;
	si[now]=1;
	r[now]=0; 
	l[now]=N;
	for(int i=head[now];i;i=e[i].nxt)
	  if(e[i].to!=fa)
	  {
		  dfs(e[i].to,now);
		  si[now]+=si[e[i].to];
		  //cout<<now<<' '<<e[i].to<<' '<<si[now]<<' '<<si[e[i].to]<<endl;
		  r[now]=max(r[now],r[e[i].to]+1);
		  l[now]=min(l[now],l[e[i].to]+1);
		  d++;
		  }
	//if(now>1) sum+=si[now];
	if(si[now]==1) {l[now]=r[now]=p[now][1]=1; return;}
	if(d==1)
	  for(int i=head[now];i;i=e[i].nxt)
	  if(e[i].to!=fa)
	  {
		  ans+=si[e[i].to];
		  for(int j=l[now];j<=r[now];j++) p[now][j]=p[e[i].to][j-1];
		  return;
		  }
		  
		  
	for(int ii=head[now];ii;ii=e[ii].nxt){
	if(e[ii].to==fa) continue;
    L[now]=R[now]=0;
    P[now][0][0]=1;
    bj=e[ii].to;
	for(int i=head[now];i;i=e[i].nxt)
	  if(e[i].to!=fa&&i!=ii)
	  {
		  for(int j=L[now];j<=R[now];j++)
		    for(int k=l[e[i].to];k<=r[e[i].to];k++)
		    {
				P[now][j+k][1]+=P[now][j][0]*p[e[i].to][k];
				P[now][j+k][1]%=mod;
			//	cout<<now<<' '<<e[i].to<<' '<<j<<' '<<k<<' '<<P[now][j][0]<<' '<<p[e[i].to][k]<<endl;
		    }
		  L[now]+=l[e[i].to];
		  R[now]+=r[e[i].to];
		  for(int j=L[now];j<=R[now];j++)
		  {
			  P[now][j][0]=P[now][j][1];
			  P[now][j][1]=0;
			  }
	  }
		 // printf("%lld %lld %lld %lld %lld %lld\n",now,e[i].to,l[e[i].to],r[e[i].to],L[now],R[now]);
    //cout<<now<<' '<<L[now]<<' '<<R[now]<<' '<<bj<<endl;
	//for(int j=L[now];j<=R[now];j++) cout<<P[now][j][0]<<' ';
	//cout<<endl;
		  for(int j=l[bj];j<=r[bj];j++)
		  {
			  for(int k=L[now];k<=R[now];k++)
			  {
				  p[now][j+1]+=((p[bj][j]*j%mod)*ny[k+j]%mod)*P[now][k][0];
				  ans+=(((p[bj][j]*j%mod)*ny[k+j]%mod)*P[now][k][0]%mod)*si[bj];
				  ans%=mod;
				  p[now][j+1]%=mod;
				//  cout<<now<<' '<<p[e[i].to][j]<<' '<<j<<' '<<ny[k]<<' '<<k<<' '<<P[now][k][0]<<' '<<p[now][j+1]<<endl;
				  }
		  }
		  }
	  } 

signed main()
{
  freopen("recollector.in","r",stdin);
  freopen("recollector.out","w",stdout);
  c=re();
  t=re();
  for(int i=1;i<=5000;i++) ny[i]=ksm(i,mod-2);
  //cout<<ny[10]*3%mod<<"   ";
  //for(int i=1;i<=5000;i++) cout<<ny[i]<<endl;
  while(t--)
  {
	  n=re();
	  sum=ans=tot=0;
	  for(int i=0;i<=n;i++){
	    for(int j=0;j<=n;j++)
	    {
	      P[i][j][0]=P[i][j][1]=p[i][j]=0;
	      if(j==0) P[i][j][0]=1;
	  }
	    si[i]=head[i]=0;
	    l[i]=r[i]=L[i]=R[i]=0;
	      }
	  for(int i=1;i<n;i++)
	  {
		  x=re();
		  y=re();
		  add(x,y);
		  add(y,x);
		  }
	  dfs(1,0);
	  //cout<<sum<<' ';
	  for(int i=2;i<=n;i++) sum+=si[i];
	  //for(int i=1;i<=n;i++){ printf("%lld %lld\n",L[i],R[i]); for(int j=1;j<=n;j++) {printf("%lld ",P[i][j][0]); }  cout<<endl;}
	  //cout<<endl;
	  //for(int i=1;i<=n;i++){printf("%lld %lld    ",l[i],r[i]); for(int j=1;j<=n;j++) {printf("%lld ",p[i][j]); }  cout<<endl;}
	  //cout<<endl;
	  printf("%lld\n",(sum+mod-ans)%mod);
   }
  return 0;
}
