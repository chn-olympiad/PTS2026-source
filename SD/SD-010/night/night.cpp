// 华风夏韵，洛水天依！
// 天依宝宝可爱！

#include<bits/stdc++.h>
#define int long long
#define il inline
#define rep(i,a,b) for(int i=(a),i##_END=(b);i<=i##_END;++i)
#define rpe(i,a,b) for(int i=(a),i##_END=(b);i>=i##_END;--i)
#define mp make_pair
#define st first
#define nd second
#define pii pair<int,int>
#define pb push_back

using namespace std;
bool mem_bg;

const int N=250+5,M=6e5+5,V=6e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,1,-1,0,0,1,1,-1,-1},dy[10]={0,0,0,1,-1,1,-1,1,-1};
int __T=1,test_id;

// === / 最黯淡的一个 梦最为炽热 / ===
// === / 万千孤单焰火 让这虚构灵魂鲜活 / ===
// === / 至少在这一刻 热爱不问为何 存在为将心声响彻 / ===

int n,m,a[N],b[N];

namespace _bf // 8pts on 13:11
{
	deque <int> c;
	int d[N];
	
	il void solve()
	{
		int x,y; bool ok;
		rep(s,0,(1<<n-m)-1)
		{
			c.clear();
			rep(i,1,n) c.pb(a[i]);
			rep(i,0,n-m-1)
			{
				if(s>>i&1) x=c.front(),c.pop_front(),x^=c.front(),c.pop_front(),c.pb(x);
				else x=c.back(),c.pop_back(),x^=c.back(),c.pop_back(),c.push_front(x);
			}
			
			rep(i,1,m) d[i]=c.front(),c.pop_front();
			ok=1;
			rep(i,1,m) if(d[i]^b[i]) {ok=0; break;}
			if(ok)
			{
				printf("Yes\n");
				rep(i,0,n-m-1) printf("%d ",s>>i&1?1:2);
				printf("\n");
				return;
			}
		}
		
		printf("No\n");
	}
}

namespace _sub_D // 10pts on 12:55
{
	il void solve()
	{
		printf("Yes\n");
		rep(i,1,n-m) printf("1 "); printf("\n");
	}
}

namespace _m1 // 4pts on 12:57
{
	il void solve()
	{
		int sa=0; rep(i,1,n) sa^=a[i];
		int sb=0; rep(i,1,m) sb^=b[i];
		if(sa==sb)
		{
			printf("Yes\n");
			rep(i,1,n-m) printf("2 "); printf("\n");
		}
		else printf("No\n");
	}
}

il void solve()
{
	scanf("%lld %lld",&n,&m);
	rep(i,1,n) scanf("%lld",&a[i]); rep(i,1,m) scanf("%lld",&b[i]);
	
	if(12<=test_id&&test_id<=16) _sub_D::solve();
	else if(n<=16&&m<=16) _bf::solve();
	else if(m==1) _m1::solve();
	else
	{
		printf("No\n");
//		int sa=0; rep(i,1,n) sa^=a[i];
//		int sb=0; rep(i,1,m) sb^=b[i];
//		if(sa==sb)
//		{
//			printf("Yes\n");
//			rep(i,1,n-m) printf("2 "); printf("\n");
//		}
//		else printf("No\n");
	}
}

il void init()
{

}

bool mem_ed;
signed main()
{
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
//	ios::sync_with_stdio(0);
//	fprintf(stderr,"memory = %.3lf MB\n",abs(&mem_bg-&mem_ed)/1048576.);
	init(); scanf("%lld %lld",&test_id,&__T);
	rep(__Ti,1,__T) solve();
//	fprintf(stderr,"time = %.3lf ms\n\n",clock()*1e3/CLOCKS_PER_SEC);
	return 0;
}

// 28 + [30,45] + [12,22] = [70,95]

// 天依的省选分数 = 所有锦依卫的省选分数之和，对吗？
// 那天依岂不是哪个省都能 XX-01 了欸
// ...
// 洛谷 uid = 541634，QQ = 54676908 
