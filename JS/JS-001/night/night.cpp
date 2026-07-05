#include<bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pb emplace_back
#define sz(v) (int)((v).size())
#define ALL(v) (v).begin(),(v).end()
#define rALL(v) (v).rbegin(),(v).rend()
#define rev(v) reverse(ALL(v))
#define srt(v) sort(ALL(v))
#define rsrt(v) sort(rALL(v))
#define uni(v) (v).resize(unique(ALL(v))-(v).begin())
#define lb(v,x) (int)(lower_bound(ALL(v),(x))-(v).begin())
#define ub(v,x) (int)(upper_bound(ALL(v),(x))-(v).begin())
#define inf 0x3f3f3f3f
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;
using ld=long double;
using db=double;
using i128=__int128_t;
const int N=250;
int n,m;
int dp[N+2][N+2][3];
int dp2[N+2][N+2][3];
int precalc[N+2][N*2+2];
int bel[N*2+2];
int lst[N*2+2][3][3],fst[N*2+2][3][3];
bool solve_acyclic(vector<int> a,vector<int> b,int reversed=0)
{
	vector<int> seq;
	for(int j=0;j<n*2;j++) seq.pb(a[j%n]);
	vector<int> ps={0};
	for(auto x:seq) ps.pb(ps.back()^x);
	map<int,int> Mp;
	for(int i=n*2;i>=0;i--)
		Mp[ps[i]]=i;
	for(int i=0;i<=n*2;i++)
		bel[i]=Mp[ps[i]];
	for(int i=0;i<=n*2;i++)
		for(int j=0;j<m;j++)
		{
			precalc[j][i]=-1;
			int vval=ps[i]^b[j];
			if(Mp.find(vval)!=Mp.end())
				precalc[j][i]=Mp[vval];
		}
	for(int i=0;i<n;i++)
	{
		{
			int v=0;
			int lst=0;
			for(int j=1;j<=n&&v<m;j++)
				if((ps[i+j]^ps[i+lst])==b[v])
				{
					lst=j;
					v++;
				}
			if(v!=m||ps[i+lst]!=ps[i+n])
				continue;
		}
		for(int j=0;j<=n;j++)
			memset(dp[j],0,sizeof(dp[j]));
		dp[0][0][0]=1;
		int po=n-i;
		for(int s=1;s<=m;s++)
		{
			memset(fst,-1,sizeof(fst));
			memset(lst,-1,sizeof(lst));
			for(int j=0;j<=n;j++)
			{
				if(j>=2)
				{
					{
						#define k 0
						if(dp[j-2][s-1][k])
						{
							lst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)]=(j-2)*3+k;
							int &vfst=fst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)];
							if(!~vfst) vfst=(j-2)*3+k;
						}
						#undef k
					}
					{
						#define k 1
						if(dp[j-2][s-1][k])
						{
							lst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)]=(j-2)*3+k;
							int &vfst=fst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)];
							if(!~vfst) vfst=(j-2)*3+k;
						}
						#undef k
					}
					{
						#define k 2
						if(dp[j-2][s-1][k])
						{
							lst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)]=(j-2)*3+k;
							int &vfst=fst[bel[i+j-2]][(j-2)%3][(k==1)?2:(k)];
							if(!~vfst) vfst=(j-2)*3+k;
						}
						#undef k
					}
				}
				{
					#define k 0
					int need=precalc[s-1][i+j];
					if(!~need) continue;
					if(j<=po&&~lst[need][(j+2)%3][k])
					{
						dp[j][s][k]=1,dp2[j][s][k]=lst[need][(j+2)%3][k];
						continue;
					}
					if(j>po&&~lst[need][(j+1)%3][k]&&lst[need][(j+1)%3][k]/3>=po)
					{
						dp[j][s][k]=1,dp2[j][s][k]=lst[need][(j+1)%3][k];
						continue;
					}
					if(j>po)
					{
						int ln=(j-po+1)%3;
						int x=fst[need][(po+3-ln)%3][k];
						if(~x&&x/3<po) dp[j][s][k]=1,dp2[j][s][k]=x;
					}
					#undef k
				}
				{
					#define k 2
					int need=precalc[s-1][i+j];
					if(!~need) continue;
					if(j<=po&&~lst[need][(j+2)%3][k])
					{
						dp[j][s][k]=1,dp2[j][s][k]=lst[need][(j+2)%3][k];
						continue;
					}
					if(j>po&&~lst[need][(j+1)%3][k]&&lst[need][(j+1)%3][k]/3>=po)
					{
						dp[j][s][k]=1,dp2[j][s][k]=lst[need][(j+1)%3][k];
						continue;
					}
					if(j>po)
					{
						int ln=(j-po+1)%3;
						int x=fst[need][(po+3-ln)%3][k];
						if(~x&&x/3<po) dp[j][s][k]=1,dp2[j][s][k]=x;
					}
					#undef k
				}
				{
					#define k 0
					if(j<n&&dp[j][s-1][k])
					{
						int ln=1;
						if((ps[i+j+ln]^ps[i+j])==b[s-1])
							if(k<2&&j<po) dp[j+ln][s][1]=1,dp2[j+ln][s][1]=j*3+k;
					}
					#undef k
				}
				{
					#define k 1
					if(j<n&&dp[j][s-1][k])
					{
						int ln=1;
						if((ps[i+j+ln]^ps[i+j])==b[s-1])
							if(k<2&&j<po) dp[j+ln][s][1]=1,dp2[j+ln][s][1]=j*3+k;
					}
					#undef k
				}
			}
			int fail=1;
			for(int j=0;j<=n;j++)
				for(int k=0;k<3;k++)
					if(dp[j][s][k])
						fail=0;
			if(fail) break;
		}
		if(dp[n][m][0]||dp[n][m][1]||dp[n][m][2])
		{
			cout<<"Yes\n";
			if(n==m)
			{
				cout<<"\n";
				return true;
			}
			vector<int> vec;
			vector<pii> vr;
			int a=n,b=m,c=0;
			while(!dp[a][b][c]) c++;
			while(b)
			{
				int na=dp2[a][b][c]/3;
				int nb=b-1;
				int nc=dp2[a][b][c]%3;
				if(a-na>1) vr.pb(na,a);
				swap(a,na);
				swap(b,nb);
				swap(c,nc);
			}
			rev(vr);
			int p=0;
			while(p<sz(vr)&&vr[p].second<=po) p++;
			int bp=-1;
			if(vr[0].first!=0) bp=0;
			for(int p=1;p<sz(vr);p++)
				if(vr[p].first!=vr[p-1].second)
					bp=p;
			if(vr.back().second!=n) bp=sz(vr);
			if(!~bp) bp=0;
			assert(bp<=p);
			if(p==sz(vr)||vr[p].first==po)
			{
				for(int j=p-1;j>=bp;j--)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==1&&ln>1);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(2);
						vec.pb(2);
						if(x<ln/3-1)
							vec.pb(1);
					}
				}
				for(int j=bp;j<p;j++)
					vec.pb(1);
				for(int j=p;j<sz(vr);j++)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==2);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(1);
						vec.pb(1);
						vec.pb(2);
					}
					vec.pb(1);
				}
				for(int j=0;j<bp;j++)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==1&&ln>1);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(1);
						vec.pb(1);
						if(x<ln/3-1)
							vec.pb(2);
					}
				}
				for(int j=0;j<bp;j++)
					vec.pb(2);
			}
			else
			{
				int lna=po-vr[p].first;
				int lnb=vr[p].second-po;
				assert(lna&&lnb&&(lnb+1)%3==lna%3);
				while(lna>3)
				{
					vec.pb(2);
					vec.pb(2);
					vec.pb(1);
					lna-=3;
				}
				while(lnb>3)
				{
					vec.pb(1);
					vec.pb(1);
					vec.pb(2);
					lnb-=3;
				}
				if(lna==3)
				{
					vec.pb(2);
					vec.pb(1);
					vec.pb(2);
				}
				if(lna==2)
				{
					vec.pb(2);
				}
				if(lna==1)
				{
					vec.pb(1);
					vec.pb(2);
				}
				for(int j=p-1;j>=bp;j--)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==1&&ln>1);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(2);
						vec.pb(2);
						if(x<ln/3-1)
							vec.pb(1);
					}
				}
				for(int j=bp;j<p;j++)
					vec.pb(1);
				vec.pb(1);
				for(int j=p+1;j<sz(vr);j++)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==2);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(1);
						vec.pb(1);
						vec.pb(2);
					}
					vec.pb(1);
				}
				for(int j=0;j<bp;j++)
				{
					int ln=vr[j].second-vr[j].first;
					assert(ln%3==1&&ln>1);
					for(int x=0;x<ln/3;x++)
					{
						vec.pb(1);
						vec.pb(1);
						if(x<ln/3-1)
							vec.pb(2);
					}
				}
				for(int j=0;j<bp;j++)
					vec.pb(2);
			}
			if(reversed) for(auto &x:vec) x=3-x;
			for(auto x:vec)
				cout<<x<<" ";
			cout<<'\n';
			return true;
		}
	}
	if(!reversed)
	{
		rev(a);
		rev(b);
		return solve_acyclic(a,b,1);
	}
	return false;
}
bool solve_cyclic(vector<int> a,vector<int> b)
{
	if(sz(b)==1)
	{
		int sum=0;
		for(auto x:a) sum^=x;
		if(sum==b[0])
		{
			cout<<"Yes\n";
			for(int i=1;i<=sz(a)-sz(b);i++)
				cout<<"1 ";
			cout<<'\n';
			return true;
		}
		return false;
	}
	if(sz(a)<=16)
	{
		for(int i=0;i<(1<<(sz(a)-sz(b)));i++)
		{
			deque<int> dq(ALL(a));
			for(int j=0;j<sz(a)-sz(b);j++)
				if(i>>j&1)
				{
					int a=dq.front();
					dq.pop_front();
					a^=dq.front();
					dq.pop_front();
					dq.push_back(a);
				}
				else
				{
					int a=dq.back();
					dq.pop_back();
					a^=dq.back();
					dq.pop_back();
					dq.push_front(a);
				}
			int ok=1;
			for(int j=0;j<sz(b);j++)
				if(dq[j]!=b[j])
				{
					ok=0;
					break;
				}
			if(ok)
			{
				cout<<"Yes\n";
				for(int j=0;j<sz(a)-sz(b);j++)
					cout<<(2-(i>>j&1))<<" ";
				cout<<'\n';
				return true;
			}
		}
		return false;
	}
	return false;
}
void solve()
{
	cin>>n>>m;
	vector<int> a(n),b(m);
	for(auto &x:a) cin>>x;
	for(auto &x:b) cin>>x;
	if(solve_acyclic(a,b)) return ;
	if(solve_cyclic(a,b)) return ;
	cout<<"No\n";
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}