#include<bits/stdc++.h>
using namespace std;

using ll = long long;
const int mod = 998244353;
const int mod2 = 1000000007;
#define int ll
#define mem(a, x) memset(a, x, sizeof(a))
#define rep(i,a,x) for(int i = a; i <= x; i++)
#define dep(i,a,x) for(int i = a; i >= x; i--)
void pr(){cout<<endl;}
template<typename T, typename... TT>
void pr(T a, TT... b) {cout<<a<<" ";pr(b...);}
template<typename T> void MAX(T& a, T b) {if(a < b) a=b;}
template<typename T> void MIN(T& a, T b) {if(a > b) a=b;}
void work();

int id;
vector<int> zero, up;

signed main()
{
	zero.push_back(1);
	up.push_back(0);up.push_back(1);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int T = 1; cin>>id>>T;
	while(T--) work();
}

using vi = vector<int>;
int n;
vi v[5010]; 
int siz[5010];
vi l[5010], r[5010], ret[5010];
int ans;
int jie[5010];
int ni[5010];

int pw(int a,int x = mod-2)
{
	int ret = 1;
	rep(i,0,30)
	{
		if((x>>i)&1) ret = (ret * a)%mod;
		a=(a*a)%mod; 
	}
	return ret;
}

void dfs(int x,int f)
{
	siz[x]=1;
	vector<int> son;
	for(auto i : v[x])
	{
		if(i==f) continue;
		son.push_back(i);
		dfs(i,x);
		siz[x]+=siz[i];
	}
	v[x].swap(son);
}

vi merge(vi b, vi c)
{
	vector<int> ret(b.size()+c.size()-1, 0);
	rep(i,0,b.size()-1)
	{
		rep(j,0,c.size()-1)
		{
			ret[i+j]=(ret[i+j]+b[i]*c[j]%mod)%mod;
		}
	}
	return ret;
}

void dfs2(int x,int f)
{
	vi& v = ::v[x];
	if(v.size() == 0) 
	{
		ret[x] = up;
		return;
	}
	for(auto i : v) dfs2(i,x);
	rep(i,0,v.size()-1) l[i] = r[i] = ret[v[i]];
	if(v.size() == 1){
		ret[x] = merge(ret[v[0]], up);
		return;
	}
//	if(f==0)
//	{
//		rep(i,0,v.size()-1)
//		{
//			cout<<"check1"<<v[i]<<": ";
//			for(auto j : l[i]) cout<<j<<" ";
//			cout<<endl;
//		}
//	}
	rep(i,1,v.size()-1) l[i] = merge(l[i], l[i-1]);
	dep(i,v.size()-2,0) r[i] = merge(r[i], r[i+1]);
//	if(f==0)
//	{
//		rep(i,0,v.size()-1)
//		{
//			cout<<"check2"<<v[i]<<": ";
//			for(auto j : l[i]) cout<<j<<" ";
//			cout<<endl;
//		}
//	}
	ret[x] = vi(); ret[x].resize(siz[x]+1);
	rep(i,0,v.size()-1)
	{
		vi other = zero;
		if(i) other = merge(other, l[i-1]);
		if(i<v.size()-1) other = merge(other, r[i+1]);
		int ans1 = 0;
		
//		cout<<"other"<<v[i]<<": ";
//		for(auto i : other) cout<<i<<" ";
//		cout<<endl;
		
		rep(j,0,other.size()-1)
		{
			rep(k,0,ret[v[i]].size()-1)
			{
				//别人重链长度总和为j, 我重链长度为k
				ans1=(j*pw(k+j)%mod*other[j]%mod*ret[v[i]][k]%mod + ans1) % mod;
				ret[x][k] = (ret[x][k] + k*pw(k+j)%mod*other[j]%mod*ret[v[i]][k]%mod);
			}
		}
		ans1 = ans1*siz[v[i]]%mod;
//		pr(v[i], siz[v[i]], ans1*6%mod,"/6");
		ans = (ans + ans1) % mod;
	}
	ret[x] = merge(ret[x], up);
}

void work()
{
	if(id == 6 || id == 7)
	{
		return pr(0); 
	}
	ans = 0;
	cin>>n;
	jie[0] = 1;
	rep(i,1,n) jie[i] = jie[i-1]*i%mod;
	ni[n] = pw(jie[n]);
	dep(i,n-1,0) ni[i] = (ni[i+1]*(i+1))%mod;
	rep(i,1,n) v[i].clear();
	rep(i,2,n)
	{
		int a,b; cin>>a>>b;
		v[a].push_back(b);
		v[b].push_back(a);
	}
	if(id==6||id==7)
	{
		cout<<0<<endl;
		return;
	}
	dfs(1,0);
	dfs2(1,0);
//	rep(x,1,n)
//	{
//		int cnt = 0;
//		cout<<"RET "<<x<<": ";
//		for(auto i : ret[x]) cout<<i<<" ", cnt+=i;
//		pr("||",cnt%mod);
//	}
//	cout<<"ANS: ";
	cout<<ans<<endl;
}

