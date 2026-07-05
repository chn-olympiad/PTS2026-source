#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define mk make_pair
#define eb emplace_back
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef long long lr;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef vector<int> vi;
constexpr int N=255;
int cid,n,m,a[N],b[N],aa[N*3];
struct stp { int x,y,z; };
bool f[N][N][N]; stp g[N][N][N];
void Solve()
{
	cin>>n>>m;
	rep(i,1,n)
		cin>>a[i];
	rep(i,1,m)
		cin>>b[i];
	if(n<=16)
	{
		int d=n-m;
		rep(i,0,(1<<d)-1)
		{
			rep(i,1,n) aa[i+n]=a[i];
			int l=n+1,r=n+n;
			rep(j,0,d-1)
			{
				if(~i&1<<j) aa[r+1]=aa[l]^aa[l+1],l+=2,++r;
				else aa[l-1]=aa[r-1]^aa[r],--l,r-=2;
			}
			bool flag=1;
			rep(i,l,r) if(aa[i]!=b[i-l+1]) { flag=0; break; }
			if(flag)
			{
				cout<<"Yes\n";
				rep(j,0,d-1) cout<<(i>>j&1)+1<<' ';
				cout<<'\n'; return;
			}
		}
		cout<<"No\n"; return;
	}
	if(m==1)
	{
		int sum=0;
		rep(i,1,n) sum^=a[i];
		if(sum!=b[1]) { cout<<"No\n"; return; }
		cout<<"Yes\n";
		rep(j,1,n-m) cout<<1<<' ';
		cout<<'\n'; return;
	}
	if(m==2)
	{
		rep(i,1,n) aa[i]=aa[i+n]=a[i];
		rep(l,0,n-1)
			rep(r,0,n-1)
				if(l!=r)
				{
					int L=l+1,R=r>l? r:r+n,sum=0;
					rep(i,L,R) sum^=aa[i];
					f[0][l][r]=(sum==b[1]);
				}
		rep(i,1,n-m)
		{
			rep(l,0,n-1)
				rep(r,0,n-1)
					f[i][l][r]=0;
			int nn=n-i+1;
			rep(l,0,n-1)
				rep(r,0,n-1)
					if(l!=r)
					{
						if(!f[i-1][l][r]) continue;
						if(l!=1&&r!=1)
						{
							int l2=!l? l-2+nn:l-2,r2=!r? r-2+nn:r-2;
							if(!f[i][l2][r2]) f[i][l2][r2]=1,g[i][l2][r2]=(stp){l,r,1};
						}
						if(l!=nn-1&&r!=nn-1)
						{
							int l2=l==nn-2? l+2-nn:l+1,r2=r==nn-2? r+2-nn:r+1;
							if(!f[i][l2][r2]) f[i][l2][r2]=1,g[i][l2][r2]=(stp){l,r,2};
						}
					}
		}
		if(!f[n-m][0][1]) { cout<<"No\n"; return; }
		cout<<"Yes\n"; vector<int> ans;
		int x=0,y=1;
		rep_(i,n-m,1)
		{
			stp cur=g[i][x][y];
			x=cur.x,y=cur.y,ans.eb(cur.z);
		}
		while(!ans.empty()) cout<<ans.back()<<' ',ans.pop_back();
		cout<<'\n'; return;
	}
	int suma=0,sumb=0;
	rep(i,1,n) suma^=a[i];
	rep(i,1,m) sumb^=b[i];
	if(suma!=sumb) { cout<<"No\n"; return; }
	cout<<"Yes\n";
	rep(i,1,n-m) cout<<1<<' ';
	cout<<'\n'; return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T; cin>>cid>>T;
	while(T--) Solve();
	return 0;
}