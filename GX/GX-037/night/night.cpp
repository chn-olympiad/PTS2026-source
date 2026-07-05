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
const int N=200000;
const int M=200000;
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
struct ed
{
	  int val,to,nxt;
  /*operator <(const ed& a) const{
  val<a.val;
}*/
}e[M<<1];
int pd,n,m,t,c,b[N],d[N],sum1,sum2,cz[N];
void dfs(int L,int R)
{
	/*for(int i=L;i<=R;i++) printf("%lld ",b[i]);
	cout<<"        ";
	for(int i=1;i<=n-m;i++) {printf("%lld ",cz[i]);}
	cout<<endl;*/
	int cc;
	if(R-L==m-1)
	{
		pd=1;
		for(int i=L;i<=R&&pd;i++) if(b[i]!=d[i-L+1]) pd=0;
		if(pd) {printf("Yes\n"); for(int i=1;i<=n-m;i++) {printf("%lld ",cz[i]);}cout<<endl;}
		return;
    }
    //if(pd) return;
    cc=b[L-1];
    b[L-1]=b[R]^b[R-1];
    cz[n-(R-L+1)+1]=2;
    dfs(L-1,R-2);
    b[L-1]=cc;
    cz[n-(R-L+1)+1]=0;
    //if(pd) return;
    cc=b[R+1];
    b[R+1]=b[L]^b[L+1];
    cz[n-(R-L+1)+1]=1;
    dfs(L+2,R+1);
    b[R+1]=cc;
    cz[n-(R-L+1)+1]=0;
    //if(pd) return;
}
void blcqj()
{
	//cout<<"muscle!!!";
	for(int i=1;i<=n;i++) b[20+i]=b[i];
	dfs(21,20+n);
	if(!pd) printf("No\n");
}
signed main()
{
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  c=re();
  t=re();
  while(t--)
  {
	  n=re();
	  m=re();
	  int ntpd=1;
	  pd=0;
	  sum1=sum2=0;
	  for(int i=1;i<=n;i++) {b[i]=re(); sum1^=b[i];}
	  for(int i=1;i<=m;i++) {d[i]=re();sum2^=d[i]; if(d[i]!=b[i]){ntpd=0;}}
	  //cout<<sum1<<' '<<sum2<<endl;
	  if(sum1!=sum2) {printf("No\n"); continue;}
	  if(n==m&&ntpd) {printf("Yes\n\n"); continue;}
	  if(c<=2||n<=40) {blcqj(); continue;}
	  if(c<=3) {printf("Yes\n"); 
		  for(int i=1;i<n;i++) printf("1 ");
		  printf("\n");
		  continue;}
	  if(c<=6)
	  {
		  
	  }
	  printf("No\n");
  }
  return 0;
}
