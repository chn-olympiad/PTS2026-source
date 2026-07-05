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

signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int T = 1; cin>>id>>T;
	while(T--) 
	{
		try{
			work();
		}catch(...)
		{
			
		}
	}
}

int n,m;
int a[510],b[510];
vector<int> op;
deque<int> d,d2;
int ok = 0;

void dfs(int i)
{
	if(i==m)
	{
		d.clear();
		rep(i,1,n) d.push_back(a[i]);
		for(auto i : op)
		{
			if(i == 1)
			{
                int x = d.front(); d.pop_front();
                int y = d.front(); d.pop_front();
                d.push_back(x^y);
			}
			if(i == 2)
			{
                int x = d.back(); d.pop_back();
                int y = d.back(); d.pop_back();
                d.push_front(x ^ y);
			}
		}
		if(d == d2)
		{
			cout<<"Yes";
			for(auto i : op) cout<<i<<" ";
			cout<<endl;
			cout<<flush;
			ok=1;
		}
		return;
	}
	op.push_back(1);
	dfs(i-1);
	if(ok) return;
	op.pop_back();
	op.push_back(2);
	dfs(i-1);
	if(ok) return;
	op.pop_back();
}

void work()
{
	cin>>n>>m;
	ok = 0;
	op.clear();
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i], d2.push_back(b[i]);
	dfs(n);
	cout<<"No\n";
}

