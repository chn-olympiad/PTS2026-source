#include<bits/stdc++.h>
#define rg register int
#define fo(i,l,r) for(rg i=(l);i<=(r);i++)
#define dfo(i,r,l) for(rg i=(r);i>=(l);i--)
#define fe(i,x) for(rg i=hd[x];i;i=nex[i])
#define frein freopen("in.txt","r",stdin)
#define freout freopen("out.txt","w",stdout)
#define fre(p) freopen(#p".in","r",stdin),freopen(#p".out","w",stdout)
#define vi vector<int>
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
#define db double
#define i8 __int128
#define ll long long
#define ull unsigned long long
using namespace std;
bool deb=1;
void ck(){cerr<<"\n";}
template<typename T,typename...R>void ck(T x,R...y){cerr<<x<<" ",ck(y...);}
template<typename T>void outa(int l,int r,T *a){if(deb){fo(i,l,r)cerr<<a[i]<<" ";cerr<<"\n";}}
#define Bz Bz_()
void Bz_(){if(deb){cerr<<"-------------------------------------------------------------------------\n";}}
const int N=205,M=2005;char aa[N];bool a[N];
int Id,T,n,k,s,t;
#define bit(x,y) ((x>>(y-1))&1)
void bf()
{
	cin>>n>>k>>(aa+1);
	fo(i,1,n)a[i]=aa[i]-'0';
	fo(o,n,15)
	{
		fo(v,0,(1<<o)-1)
		{
			bool p=0;
			fo(i,1,o-n+1)
			{
				bool is=1;
				fo(j,i,i+n-1)if(bit(v,j)!=a[j-i+1]){is=0;break;}
				if(is){p=1;break;}
			}
			if(p==0)continue;
			s=0;
			fo(i,1,o)fo(j,i,o)
			{
				int is=0;
				fo(p,1,min(n,j-i+1))
				{
					if(bit(v,i+p-1)<a[p]){is=1;break;}
					else if(bit(v,i+p-1)>a[p]){is=2;break;}
				}
				if(is==1||(is==0&&j-i+1<n))s++;
			}
			if(s==k)
			{
				fo(i,1,o)cout<<bit(v,i);cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
inline int s2(int n){return n<0?0:n*(n+1)/2;}
int m,f[M],g[M],h[M];
void A()
{
	cin>>n>>k>>(aa+1);
	if(k<s2(n)-1){cout<<"Impossible\n";return;}
	fo(i,0,k)f[i]=1e9,g[i]=0;
	f[0]=0;
	fo(i,0,k)
	{
		rg p=1;
		while((t=i+s2(p)-s2(p-n+1))<=k)
		{
			if(f[i]+p+1<f[t])f[t]=f[i]+p+1,g[t]=i,h[t]=p;
			p++;
		}
	}
	int x=k;
	while(x)
	{
		fo(i,1,h[x])cout<<"0";
		x=g[x];
		if(x)cout<<"1";
	}cout<<"\n";
}
int main()
{
//	frein;
//	freout;
	fre(string);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Id>>T;
	while(T--)
	{
		if(Id<=3)bf();
		else A();
	}
	return 0;
}





























