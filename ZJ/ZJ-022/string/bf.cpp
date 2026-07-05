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
constexpr int N=202,M=3030,K=77,NN=N*K*M*2/3*2;
int n,m;
int id[N][K][2][M];
void Solve()
{
	cin>>n>>m;
	int lim=1;
	while((lim+1)*(lim+1+1)/2<=m) ++lim;
	int cnt=0;
	rep(i,0,n)
		rep(j,0,lim)
			rep(k,0,1)
			{
				int L=j*(j+1)/2;
				rep(l,L,m) if(!k||l<m) ++cnt;
			}
	cerr<<NN<<' '<<cnt<<'\n';
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int T; cin>>T>>T;
	while(T--) Solve();
	return 0;
}