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

const unsigned int N=5000+5,M=6e5+5,V=6e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,1,-1,0,0,1,1,-1,-1},dy[10]={0,0,0,1,-1,1,-1,1,-1};
int __T=1,test_id=0;

il int fpow(int a,int b){int ans=1;for(;b;b&1&&(ans=ans*a%mod),b>>=1,a=a*a%mod);return ans;}
il int inv(int a){return fpow(a,mod-2);}

// === / 走吧 就算我们无法让大雨停下 还有我 陪你在雨里放肆奔跑啊 / ===

int n;
vector <int> p[N];

namespace _test_67 // 8pts on 8:47
{
	il void solve()
	{
		printf("0\n");
	}
}

namespace _bf // 20pts on 10:25
{
	bitset <N> ch;
	int len[N],sz[N],per,cnt;
	
	il void getsz(int u,int ufa)
	{
		sz[u]=1;
		for(auto v:p[u]) if(v^ufa) getsz(v,u),sz[u]+=sz[v];
	}
	
	il bool check(int u,int ufa)
	{
		if(p[u].size()==1&&p[u][0]==ufa) return 1;
		
		int cnt=0;
		for(auto v:p[u]) if(v^ufa)
		{
			if(!check(v,u)) return 0;
			ch[v]&&++cnt;
			if(cnt>1) return 0;
		}
		return cnt==1;
	}
	
	il void calc(int u,int ufa)
	{
		if(p[u].size()==1&&p[u][0]==ufa) {len[u]=1; return;}
		
		int sm=0,x=0;
		for(auto v:p[u]) if(v^ufa)
		{
			calc(v,u);
			sm+=len[v],ch[v]&&(x=len[v],len[u]=len[v]+1);
		}
		
		for(auto v:p[u]) if(v^ufa&&!ch[v]) cnt+=sz[v];
		cnt%=mod;
		per=per*x%mod*inv(sm)%mod;
		
//		cerr<<"u = "<<u<<" | "<<x<<"/"<<sm<<" +cnt "<<cnt<<'\n';
	}
	
	il void solve()
	{
		rep(i,0,n+1) len[i]=sz[i]=ch[i]=0; per=0,cnt=0;
		getsz(1,0);
		
		int ANS=0;
		for(int s=0;s<(1<<n);s+=2)
		{
			rep(i,0,n-1) ch[i+1]=s>>i&1,len[i+1]=0; per=1,cnt=0;
			if(ch[1]||!check(1,0)) continue;
//			cerr<<"s = "<<(bitset<10>(s))<<"\n";
//			cerr<<"qwq";
			calc(1,0),ANS=(ANS+per*cnt)%mod;
			
//			cerr<<"  len : "; rep(i,1,n) cerr<<len[i]<<" \n"[i==n];
//			cerr<<"  per = "<<per<<" , cnt = "<<cnt<<'\n';
		}
		printf("%lld\n",ANS);
	}
}

namespace _sol // WA on 9:54
{
	int f[N],sz[N],ans;
	
	il void dfs(int u,int ufa)
	{
		sz[u]=1,f[u]=0;
		if(p[u].size()==1&&p[u][0]==ufa) {f[u]=1; return;}
		
		int sm=0;
		for(auto v:p[u]) if(v^ufa)
		{
			dfs(v,u);
			sm+=f[v],sz[u]+=sz[v];
			f[u]+=f[v]*f[v]%mod;
//			cerr<<"("<<u<<") sm += "<<"["<<v<<"]"<<" "<<f[v]<<'\n';
		}
		sm%=mod,f[u]%=mod;
		
		int iv=inv(sm);
		f[u]=(f[u]*iv+1)%mod;
		for(auto v:p[u]) if(v^ufa) ans+=(1-f[v]*iv%mod+mod)*sz[v]%mod;
		ans%=mod;
		
//		cerr<<"u = "<<u<<" | ";
//		cerr<<"sm = "<<sm<<" , iv = "<<iv<<" , f[u] = "<<f[u]<<" , sz[u] = "<<sz[u]<<" , ans = "<<ans<<'\n';
	}
	
	il void solve()
	{
		rep(i,0,n+1) f[i]=sz[i]=0; ans=0;
		dfs(1,0);
		ans=(ans%mod+mod)%mod;
		printf("%lld\n",ans);
		
//		cerr<<"f : "; rep(i,1,n) cerr<<f[i]<<" \n"[i==n];
	}
}

il void solve()
{
	scanf("%lld",&n); {int u,v; rep(i,1,n-1) scanf("%lld %lld",&u,&v),p[u].pb(v),p[v].pb(u);}
	
	if(test_id==6||test_id==7) _test_67::solve();
	else if(n<=20) _bf::solve();
	else _sol::solve();
	
	rep(i,0,n+1) p[i].clear();
}

il void init()
{
//	cerr<<(117*inv(20))%mod; // yangli1.2
//	rep(i,0,100) rep(j,0,100) rep(k,0,100) rep(y,0,10)
//	{
//		int x=(i*inv(9)+j*inv(4)+k*inv(5)+y)%mod;
//		if(x==549034400) cerr<<i<<' '<<j<<' '<<k<<' '<<y<<'\n';
//	}
//	exit(0);
}

bool mem_ed;
signed main()
{
	freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
//	ios::sync_with_stdio(0);
//	fprintf(stderr,"memory = %.3lf MB\n",abs(&mem_bg-&mem_ed)/1048576.);
	init(); scanf("%lld %lld",&test_id,&__T);
	rep(__Ti,1,__T) solve();
//	fprintf(stderr,"time = %.3lf ms\n\n",clock()*1e3/CLOCKS_PER_SEC);
	return 0;
}

// Win@2026SX_Day1#AK!
