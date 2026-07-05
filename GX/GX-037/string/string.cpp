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
int pd,c,t,n,k,m,x,sum,ans,bj;
string s,xs;
queue<string>q;
map<string,int>tu;
signed main()
{
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  c=re();
  t=re();
  while(t--)
  {
	  n=re();
	  k=re();
	  cin>>s;
	 // cout<<s;
	 if(c<=3)
	 {
	 // cout<<s;
		pd=0;
		while(!q.empty()) q.pop();
		q.push(s);
		while(!q.empty())
		{
			ans=0;
			xs=q.front();
			//cout<<xs<<endl;
			q.pop();
			if(tu[xs]==t) continue;
			tu[xs]=t;
			string ss="";
			int len=xs.size();
			if(len>16) {printf("Impossible\n"); break;}
			for(int i=0;i<len;i++){
			  for(int j=i;j<len;j++){
			     ss+=xs[j];
			     if(ss<s) ans++;
			     }
			   ss="";
			  }
		   if(ans==k){cout<<xs<<endl; q.push(xs); break;}
		   q.push("1"+xs);
		   q.push("0"+xs);
		   q.push(xs+"1");
		   q.push(xs+"0");
	    }
	    continue;
     }
	  if(c>=4&&c<=6)
	  {
	 // cout<<s;
	 ans=N;
	 sum=0;
		  if(n==1&&k>0){ printf("Impossible\n"); continue;}
		  if(n==1) {printf("0\n"); continue;}
		  k-=n*(n+1)/2-1;
		  if(k<0){cout<<"Impossible"<<endl; continue;}
		  if(k==0){cout<<s<<endl; continue;}
		  cout<<s;
		  bj=m=k/(n-1);
		  for(int i=1;i<=n-1&&m>0;m--,i++)
		  {
			  sum=0;
			  x=k-m*(n-1);
			  while(x){sum++; for(int j=1;j<=x;j++){x-=min(j,n-1); sum++;} }
			  if(sum+m<ans) {ans=sum+m; bj=m;}
		  }
		  x=k-bj*(n-1);
		  while(bj--) printf("0");
		  while(x){printf("1"); for(int j=1;j<=x;j++) {x-=min(j,n-1); printf("0");}}
	     cout<<endl;
	     continue;
      }
      if(c>=7&&c<=9)
      {
		  if(k<n*(n+1)/2-1) {cout<<"Impossible"<<endl; continue;}
		  if(k==n*(n+1)/2-1){cout<<s<<endl; continue;}
		  
	  }
	  if(c>9) printf("Impossible");
  }
  return 0;
}
