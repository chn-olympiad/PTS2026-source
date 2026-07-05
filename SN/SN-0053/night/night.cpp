//SN-0053 陈和骏 西安高新第一中学 
#include<bits/stdc++.h>
using namespace std;
#define il inline
#define int long long
struct IO
{
	static const int Size=1<<21;
	char buf[Size],*p1,*p2;
	int st[105],Top;
	~IO(){clear();}
	il void clear(){fwrite(buf,1,Top,stdout);Top=0;}
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,Size,stdin),p1==p2)?EOF:*p1++;}
	il void pc(const char c){Top==Size&&(clear(),0);buf[Top++]=c;}
	il IO& operator >>(char& c){while(c=gc(),c==' ' || c=='\n' || c=='\r');return *this;}
	template<typename T>il IO& operator >>(T& x)
	{
		x=0;bool f=0;char c=gc();
		while(!isdigit(c)){if(c=='-') f=1;c=gc();}
		while(isdigit(c)){x=(x<<1)+(x<<3)+(c^48);c=gc();}
		f?x=-x:0;return *this;
	}
	il IO& operator >>(string& s)
	{
		s="";char c=gc();
		while(c==' ' || c=='\n' || c=='\r') c=gc();
		while(c!=' ' && c!='\n' && c!='\r' && c!=EOF) s+=c,c=gc();
		return *this;
	}
	il IO& operator <<(const char c){pc(c);return *this;}
	template<typename T>il IO& operator <<(T x)
	{
		if(x<0) pc('-'),x=-x;
		do st[++st[0]]=x%10,x/=10;while(x);
		while(st[0]) pc(st[st[0]--]^48);
		return *this;
	}
	il IO& operator <<(const string s){for(auto c:s) pc(c);return *this;}
	il IO& operator <<(const char* c){for(int i=0;c[i];i++) pc(c[i]);return *this;}
} fin,fout;
const int N=300;
int a[N],b[N],tmp[N<<2];
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;fin>>c>>t;
	if(c==3)
	{
		while(t--)
		{
			int n,m,sum=0;fin>>n>>m;
			for(int i=1;i<=n;i++) fin>>a[i],sum^=a[i];
			for(int i=1;i<=m;i++) fin>>b[i];
			if(sum==b[1])
			{
				fout<<"Yes\n";
				for(int i=1;i<=n-m;i++) fout<<1<<" ";
				fout<<"\n";
			}
			else
			{
				fout<<"No\n";
			}
		}
		return 0;
	}
	while(t--)
	{
		int n,m;fin>>n>>m;
		for(int i=1;i<=n;i++) fin>>a[i];
		for(int i=1;i<=m;i++) fin>>b[i];
		int fl=0;
		for(int i=0;i<(1<<(n-m));i++)
		{
			for(int i=1;i<=n;i++) tmp[i+n]=a[i];
			int hh=n+1,tt=n*2;
			for(int j=1;j<=n-m;j++)
			{
				if(i>>(j-1)&1)
				{
					tmp[hh-1]=tmp[tt]^tmp[tt-1];
					hh--;tt-=2;
				}
				else
				{
					tmp[tt+1]=tmp[hh]^tmp[hh+1];
					hh+=2,tt++;
				}
			}
			int flag=1;
			for(int j=hh;j<=tt;j++)
			{
				if(tmp[j]!=b[j-hh+1]) flag=0;
			}
			if(flag)
			{
				fout<<"Yes\n";
				for(int j=1;j<=n-m;j++) fout<<(i>>(j-1)&1)+1<<" ";
				fout<<"\n";
				fl=1;
				break;
			}
		}
		if(!fl) fout<<"No\n";
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
