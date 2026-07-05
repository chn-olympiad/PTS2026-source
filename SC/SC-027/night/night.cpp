#include<bits/stdc++.h>
using namespace std;
const int N=1000,inf=1e9;
int n,m,a[N],b[N],c[N],res[N],hd,tl,r[N];
int rd()
{
	int f=1;char c;
	while(!isdigit(c=getchar())) if(c=='-') f=-1;
	int x=(c^48);
	while(isdigit(c=getchar())) x=x*10+(c^48);
	return x*f;
}
void solve(int len,int op)
{
	if(len==1) return ;
	int x=op+1,y=(!op)+1;
	for(int i=1;i<=len/2;i++) printf("%d ",x);
	if(len%2) printf("%d %d ",y,x);
	int nlen=(len%2)?(len/2-1):(len/2);
//	cout<<len<<' '<<nlen<<endl;
	solve(nlen,!op);
}
void sol()
{
	for(int i=0;i<(1<<(n-m));i++)
	{
		for(int j=1;j<=n-m;j++) res[j]=((i>>(j-1))&1);
		hd=500,tl=hd+n-1;
		for(int j=1;j<=n;j++) c[hd+j-1]=a[j];
		for(int j=1;j<=n-m;j++)
		{
			
			if(res[j]==0) c[tl+1]=c[hd]^c[hd+1],hd+=2,tl++; 
			else c[hd-1]=c[tl]^c[tl-1],tl-=2,hd--; 
		} 
		bool fl=1;
		for(int j=1;j<=m;j++)if(b[j]!=c[hd+j-1]) fl=0;
		if(fl)
		{
			puts("Yes");
			for(int j=1;j<=n-m;j++) printf("%d ",res[j]+1);
			puts("");
			return ;
		}
	}
	puts("No");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	for(int c=rd(),t=rd();t--;)
	{
		n=rd(),m=rd();int s1=0,s2=0;
		for(int i=1;i<=n;i++) s1^=(a[i]=rd());
		for(int i=1;i<=m;i++) s2^=(b[i]=rd());
		if(c>=1&&c<=2){sol();continue;}
		if(c<=11&&c>=7||c==0)
		{
			if((n-m)%3){puts("No");continue;}
			int cnt=3,fl=1,f2=0;
			r[3]=3;
			for(int i=4;i<=m;i++)
			{
				int x=a[++cnt];int l=cnt;
				while(cnt<n&&(x!=b[i]||(cnt-l+1)%3!=1||(f2&&(cnt==l)))) x^=a[++cnt];
				if(x!=b[i]) fl=0;
				if(cnt!=l) f2==1;
				r[i]=cnt;
			}
			if(fl)
			{	
				puts("Yes");
				for(int i=m;i>=4;i--)
				{
					int len=r[i]-r[i-1];
					for(int j=1;j<=len/2;j++) printf("2 ");
					if(len%2&&len>1) printf("1 2 ");
				}
				for(int i=4;i<=m;i++)
				{
					int len=r[i]-r[i-1];
					if(len%2) len=len/2-1;else len/=2;
					solve(len,0);
				}
				puts("");
			}
			else puts("No");
			continue;
		}
		if(s1==s2) 
		{
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("%d ",i%2+1);
			puts("");
		}
		else puts("No");
	}
	return 0;
}