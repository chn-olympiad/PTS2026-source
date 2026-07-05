#include<bits/stdc++.h>
using namespace std;
#define fi first;
#define se second
#define pb push_back
#define eb emplace_back
#define lowbit(x) (x&-(x))
#define popcount(x) __builtin_popcount(x)
#define clr(a,n) memset(a,0,(n)<<2)
#define cpy(a,b,n) memcpy(a,b,(n)<<2)
typedef long long ll;
typedef array<int,3> st;
typedef array<short,4> st2;
constexpr int N=202,K=3002;
st2 fr[81][N][K][2];
int f[81][N][K][2],to[N][2],fa[N],cnt[N][2],c[N],ss[N],n,k,ans,i,j,l,tp,mi,mj,ml,mt;
priority_queue<pair<int,st > >q;
char s[N];
void init()
{
	memset(to,0,sizeof to),memset(cnt,0,sizeof cnt),memset(ss,0,sizeof ss),s[n+1]=0;
	int j=0;
	to[0][s[1]-'0']=1,to[1][s[1]-'0']=1;
	if(n>=2)
		to[1][s[2]-'0']=2;
	for(int i=1;i<n;++i)
	{
		while(j&&s[j+1]!=s[i+1])
			j=fa[j];
		if(s[j+1]==s[i+1])
			++j;
		fa[i+1]=j;
		to[i+1][0]=to[fa[i+1]][0],to[i+1][1]=to[fa[i+1]][1];
		if(s[i+2]=='0')
			to[i+1][0]=i+2;
		if(s[i+2]=='1')
			to[i+1][1]=i+2;
	}
	for(int i=0;i<n;++i)
		++cnt[i][s[i+1]-'0'],ss[i]=i>0;
	for(int i=1;i<=n;++i)
		cnt[i][0]+=cnt[fa[i]][0],cnt[i][1]+=cnt[fa[i]][1],ss[i]+=ss[fa[i]];
}
inline void chkmin(const int x,const int y,const int z,const int t,const int v,const int cc)
{
	if(z>k)
		return;
	bool fl;
	(fl=(v<f[x][y][z][t]))&&(f[x][y][z][t]=v);
	//cerr<<"*"<<x<<' '<<y<<' '<<z<<' '<<t<<' '<<'\n';
	if(z==k&&t&&v<ans)
		ans=v,mi=x,mj=y,ml=z;
	if(fl)
		fr[x][y][z][t]=st2{(short)i,(short)j,(short)l,(short)(tp+(cc<<1))};
	if(!x&&fl)
		q.emplace(-v,st{y,z,t});//,cerr<<y<<' '<<z<<' '<<t<<'\n';
}
void output(const int i,const int j,const int l,const int t)
{
	if(i==0&&j==0&&l==0&&t==0)
		return;
	//cerr<<"*"<<f[i][j][l][t]<<'\n';
	int x=fr[i][j][l][t][0],y=fr[i][j][l][t][1],z=fr[i][j][l][t][2],w=fr[i][j][l][t][3];
	output(x,y,z,w&1);
	cout<<(w>>1);
}
void solve()
{
	int u,SS;
	cin>>n>>k>>s+1,ans=1e8,mt=1;
	init();
	memset(f,0x1f,sizeof f),f[0][0][0][0]=0;
	//cerr<<"*"<<to[n][1]<<' '<<to[0][0]<<'\n';
	q.emplace(0,st{0,0,0});
	while(!q.empty())
	{
		i=0,j=q.top().se[0],l=q.top().se[1],tp=q.top().se[2];
		q.pop();
		u=f[i][j][l][tp]+1;
		if(u<ans)
		{
			//0:
			chkmin(i+cnt[j][1],to[j][0],l+i+cnt[j][1]+ss[to[j][0]],to[j][0]==n||tp,u,0);
			//1:
			chkmin(i,to[j][1],l+i+ss[to[j][1]],to[j][1]==n||tp,u,1);
		}
	}
	for(i=1,SS=0;SS<=k;++i,SS+=i)
	{
		for(l=0;l+i<=k;++l)
		{
			for(j=0;j<=n;++j)
			{
				u=f[i][j][l][0]+1,tp=0;
				if(u<ans&&u<f[i][j][l][1]+1)
				{
					//0:
					chkmin(i+cnt[j][1],to[j][0],l+i+cnt[j][1]+ss[to[j][0]],to[j][0]==n,u,0);
					//1:
					chkmin(i,to[j][1],l+i+ss[to[j][1]],to[j][1]==n,u,1);
				}
				u=f[i][j][l][1]+1,tp=1;
				if(u<ans)
				{
					chkmin(i+cnt[j][1],to[j][0],l+i+cnt[j][1]+ss[to[j][0]],1,u,0);
					chkmin(i,to[j][1],l+i+ss[to[j][1]],1,u,1);
				}
			}
		}
	}
	if(ans>k*100)
		cout<<"Impossible\n";
	else
		output(mi,mj,ml,1),cout<<'\n';
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int c,T;
	cin>>c>>T;
	while(T--)
		solve();
	return 0;
} 
// -fsanitize=address,undefine
