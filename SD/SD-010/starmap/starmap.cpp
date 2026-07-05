// 华风夏韵，洛水天依！
// 天依宝宝可爱！

#include<bits/stdc++.h>
#include "starmap.h"
//#define int long long
#define il inline
#define rep(i,a,b) for(int i=(a),i##_END=(b);i<=i##_END;++i)
#define rpe(i,a,b) for(int i=(a),i##_END=(b);i>=i##_END;--i)
#define pii pair<long long,long long>
#define st first
#define nd second
#define mp make_pair
#define pb push_back

using namespace std;
bool mem_bg;

const int N=3000+5,M=6e5+5,V=6e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,0,0,1,-1,1,1,-1,-1},dy[10]={0,1,-1,0,0,1,-1,1,-1};
int __T=1,__Ti,test_id;

il double lty(){return clock()*1e3/CLOCKS_PER_SEC;}

// === / 至少此刻我们的心意相连 愿那片纯蓝天空一般高远 / ===
// === / 因为你是我的慰藉 多么沉重的负担 好在你始终微笑着 浑然不觉 / ===
// === / “怎会不知你挚爱纯蓝” / === 

bitset <N> e[N],f[N];
int a[N],n,m,k;

il int SA()
{
	srand(time(0));
	rep(i,1,n)rep(j,1,n) e[i][j]=f[i][j];
	int ans=m,now=m,qwq;
	rep(i,1,n) a[i]=i;
	
	int u,v,dlt;
	double T1=1e12,T2=1e-7,T0=0.99999;
	for(double T=T1;T>=T2;T*=T0)
	{
		rep(i,1,n/2) u=rand()%n+1,v=rand()%n+1,swap(a[u],a[v]);
		qwq=now;
		rep(i,1,k) rep(j,i+1,k) e[a[i]][a[j]]?--qwq:++qwq;
		dlt=qwq-now;
		if(qwq>=now || (qwq<now && exp(dlt/T)>=rand()*1.0/RAND_MAX))
		{
//			if(1)
//			{
//				cout<<now<<' '<<qwq<<'\n';
//				rep(i,1,n) rep(j,1,n) cout<<e[i][j]<<" \n"[j==n];
//				rep(i,1,k) cout<<a[i]<<' ';
//				exit(0);
//			}
//			if(qwq<now&&exp(dlt/T)>1.) cout<<exp(-dlt/T)<<'\n';
			rep(i,1,k) rep(j,i+1,k) e[a[i]][a[j]]=e[a[j]][a[i]]=!e[a[i]][a[j]];
			now=qwq,now>ans&&(ans=now);
		}
	}
	
	return ans;
}

bool mem_ed;
void init(int c, int t) 
{
	__T=t,test_id=c;
    return;
}

void starmap(int _n, int _m, int _k, int p, std::vector<int> u,std::vector<int> v) 
{
//	if(test_id>2) {report(n*(n-1)/2); return;}
	
	n=_n,m=_m,k=_k;
	rep(i,0,m-1) f[u[i]][v[i]]=f[v[i]][u[i]]=1;
	int ans=m,now;
	while(lty()<=5500.0/__T*__Ti) now=SA(),now>ans&&(ans=now);
	++__Ti;
	report(ans);
}

// 好吧，看起来我 T1 花那么长时间是正确的，因为 T2 很可能连暴力都不会打 :) ——写这句话的时候剩余 2h 
// 剩 30min 回来了，尝试写个爆搜吧 
// lol 结束前 10min 改样例解释，然后延时了 15min 供我写完这个 SA 

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
// 我的退火过不了样例 #3 XD 
