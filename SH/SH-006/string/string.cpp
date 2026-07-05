#include<bits/stdc++.h>
using namespace std;
namespace IO
{
	char buf[1<<15],*p1,*p2,ibuf;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,sizeof(buf),stdin)),p1==p2?EOF:*p1++)
	int rd(int x=0,int f=1)
	{
		for(;!isdigit(ibuf);ibuf=getchar())if(ibuf=='-')f=-1;
		for(;isdigit(ibuf);ibuf=getchar())x=x*10+(ibuf^48);
			return x*f;
	}
	int rds(char*s,int n=0)
	{
		for(;!isgraph(ibuf);ibuf=getchar());
		for(;isgraph(ibuf);ibuf=getchar())s[n++]=ibuf;
			return s[n]=0,n;
	}
}
using IO::rd;using IO::rds;
#define pii pair<int,int>
#define a first
#define b second
char s[202020];
int n,k;
namespace nnnn1
{
	pii S;
	void solve1()
	{
		const int M=15;
		S.a=0,S.b=n;
		for(int i=0;i<n;i++)S.a|=s[i]-'0'<<M-1-i;
		pii ans={20,20};
		for(int l=1,flag=0;l<=M;l++){for(int i=0;i<(1<<l);i++)
		{
			int c0=0,c1=0;
			for(int j=0;j<l;j++)for(int k=j+1;k<=l;k++)
			{
				pii T={0,k-j};
				T.a=i>>l-k<<M-T.b;
				T.a&=(1<<M)-1;
				if(S==T)c0++;
				if(T<S)c1++;
				// cerr<<"COMP: "<<T.a<<' '<<S.a<<' '<<j<<' '<<k<<endl;
			}
			// cerr<<l<<' '<<i<<' '<<c0<<' '<<c1<<endl;
			if(c0&&c1==k){ans={i,l};flag=1;break;}
		}if(flag)break;}
		if(ans==pii{20,20})return cout<<"Impossible"<<endl,void();
		for(int i=0;i<ans.b;i++)cout<<(ans.a>>ans.b-1-i&1);cout<<endl;
	}
}
namespace nnnn2
{
	bool f[5050][2020];
	int pre[5050][2020];
	void solve2()
	{
		k-=n*(n+1)/2-1;
		if(k<0)return cout<<"Impossible"<<endl,void();
		if(k==0)return cout<<s<<endl,void();
		memset(f,0,sizeof(f));
		f[n-1][0]=1;//n-1 combo
		for(int i=0;i<4000/n;i++)//append i chars
		{
			// cerr<<"DP: "<<i<<endl;
			//combo<=n-1
			int flag=-1;
			for(int j=0;j<n;j++)
			{
				int ccc=min(j+1,n-1);
				for(int c:{ccc,0})for(int l=c;l<=k;l++)if(!f[(i+1)*n+c][l]&&f[i*n+j][l-c])f[(i+1)*n+c][l]=1,pre[(i+1)*n+c][l]=j;
				if(f[(i+1)*n+j][k]){flag=j;break;}
			// for(int l=0;l<=k;l++)cerr<<f[i*n+j][l];cerr<<endl;
			}
			if(flag!=-1)
			{
				int combo=flag;
				i++;
				while(i!=0)
				{
					// cerr<<i<<endl;
					if(combo)s[n+i-1]='0';else s[n+i-1]='1';
					int p=k-combo;
					combo=pre[i*n+combo][k];
					k=p;
					i--;
				}
				return cout<<s<<endl,void();
			}
		}
		cout<<"Impossible"<<endl;
	}
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=rd(),T=rd();
	while(T--)
	{
		// cerr<<"CASE"<<endl;
		n=rd(),k=rd();
		rds(s);
		// cerr<<s<<endl;
		// cerr<<rd()<<endl;
		// cerr<<"Er"<<endl;
		if(c==1||c==2||c==3)nnnn1::solve1();
		else if(c==4||c==5||c==6)nnnn2::solve2();
		// else if(c==7||c==8||c==9)nnnn3::solve3();
		// else if(c==10||c==11||c==12)nnnn4::solve4();
	}
}