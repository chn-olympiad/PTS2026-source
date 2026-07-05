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
const int N=255;
int Id,T,n,m,a[N],b[N],c[N<<1],l,r;
#define bit(x,y) ((x>>(y-1))&1)
void bf()
{
	cin>>n>>m;
	fo(i,1,n)cin>>a[i];
	fo(i,1,m)cin>>b[i];
	fo(o,0,(1<<(n-m))-1)
	{
		l=n+1,r=n+n;
		fo(i,1,n)c[i+n]=a[i];
		fo(i,1,n-m)
		{
			if(bit(o,i)==0)c[++r]=c[l]^c[l+1],l+=2;
			else c[--l]=c[r]^c[r-1],r-=2;
		}
		bool is=0;
		fo(i,1,m)if(b[i]!=c[i+l-1]){is=1;break;}
		if(is==0)
		{
			cout<<"Yes\n";
			fo(i,1,n-m)cout<<bit(o,i)+1<<" ";cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
int s,t;
void A()
{
	cin>>n>>m;s=0,t=0;
	fo(i,1,n)cin>>a[i],s^=a[i];
	fo(i,1,m)cin>>b[i],t^=b[i];
	if(s==t)
	{
		cout<<"Yes\n";
		fo(i,1,n-m)cout<<"1 ";cout<<"\n";
	}else cout<<"No\n";
}
int main()
{
//	frein;
//	freout;
	fre(night);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Id>>T;
	while(T--)
	{
		if(Id<=2)bf();
		else A();
	}
	return 0;
}





























