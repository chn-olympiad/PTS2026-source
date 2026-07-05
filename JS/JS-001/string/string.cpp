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
int n,k;
string s;
const int Lim=80;
int f[202][3003][Lim][2];
int pi[202];
array<int,3> trans[202][2];
int lst[202][3003][Lim][2];
void solve()
{
	cin>>n>>k>>s;
	pi[0]=-1;
	for(int i=1;i<=n;i++)
	{
		int cur=pi[i-1];
		while(~cur&&s[i-1]!=s[cur]) cur=pi[cur];
		pi[i]=cur+1;
	}
	for(int i=0;i<=n;i++)
		for(int j=0;j<2;j++)
		{
			int ni=i;
			while(~ni&&((ni==n)||((s[ni]&1)!=j))) ni=pi[ni];
			ni++;
			int addln=0;
			int addgd=0;
			if(j<(s[0]&1)) addgd++,addln++;
			else if((j==(s[0]&1))&&n>1) addln++;
			for(int x=i;x;x=pi[x])
			{
				if(x==n)
					continue;
				if(j==(s[x]&1)&&x<n-1) addln++;
				else if(j<(s[x]&1)) addgd++,addln++;
			}
			trans[i][j]={ni,addln,addgd};
		}
	memset(f,-1,sizeof(f));
	f[0][0][0][0]=0;
	queue<int> q;
	q.push(0);
	q.push(0);
	q.push(0);
	q.push(0);
	array<int,4> dest={-1,-1,-1,-1};
	const int C1=(k+2)*(Lim+2)*4;
	const int C2=(Lim+2)*4;
	const int C3=4;
	const int C4=2;
	while(!q.empty())
	{
		auto i=q.front();
		q.pop();
		auto ln=q.front();
		q.pop();
		auto gd=q.front();
		q.pop();
		auto st=q.front();
		q.pop();
		if(ln==k&&st)
		{
			dest={i,ln,gd,st};
			break;
		}
		for(int x=0;x<2;x++)
		{
			int ni=trans[i][x][0];
			int addln=trans[i][x][1];
			int addgd=trans[i][x][2];
			int nln=ln+gd+addln;
			int ngd=gd+addgd;
			int nst=st|(ni==n);
			if(nln<=k&&ngd<=Lim&&(!~f[ni][nln][ngd][nst]))
			{
				f[ni][nln][ngd][nst]=f[i][ln][gd][st]+1;
				lst[ni][nln][ngd][nst]=i*(k+2)*(Lim+2)*4+ln*(Lim+2)*4+gd*4+st*2+x;
				q.push(ni);
				q.push(nln);
				q.push(ngd);
				q.push(nst);
			}
		}
	}
	if(!~dest[0])
		cout<<"Impossible\n";
	else
	{
		string ans;
		while(dest!=array<int,4>{0,0,0,0})
		{
			int i=dest[0];
			int ln=dest[1];
			int gd=dest[2];
			int st=dest[3];
			int ni=lst[i][ln][gd][st]/C1;
			int nln=lst[i][ln][gd][st]%C1/C2;
			int ngd=lst[i][ln][gd][st]%C2/C3;
			int nst=lst[i][ln][gd][st]%C3/C4;
			int ch=lst[i][ln][gd][st]%C4;
			ans+=(char)(ch^48);
			dest={ni,nln,ngd,nst};
		}
		rev(ans);
		cout<<ans<<'\n';
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}