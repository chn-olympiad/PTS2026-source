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
#define inf (long long)(0x3f3f3f3f3f3f3f3f)

using namespace std;
bool mem_bg;

const int N=200+5,M=3000+5,V=1e5+5,mod=998244353;
const double eps=1e-9;
const int dx[10]={0,1,-1,0,0,1,1,-1,-1},dy[10]={0,0,0,1,-1,1,-1,1,-1};
int __T=1,test_id;

// === / 我要陪你走下去 一直到无边天际 感谢我们无数次交付彼此的勇气 / ===

int n,k;
string aaa;
bitset <V> a;

namespace _bf // 15pts on 11:03
{
	string s,t;
	
	il bool solll(int n)
	{
		int cnt; string tmp;
		rep(S,0,(1<<n)-1)
		{
			t=""; rep(i,0,n-1) t+=(S>>i&1?'1':'0');
			if(t.find(s)==t.npos) continue;
			
			cnt=0;
			rep(l,0,n-1)
			{
				tmp="";
				rep(r,l,n-1)
				{
					tmp+=t[r],tmp<s&&++cnt;
					if(cnt>k) break;
				}
				if(cnt>k) break;
			}
			
			if(cnt==k) return 1;
		}
		
		return 0;
	}
	
	il void solve()
	{
		s="",t=""; rep(i,1,n) s+=(a[i]?'1':'0');
		rep(i,n,15) if(solll(i)) {cout<<t<<'\n'; return;}
		cout<<"Impossible\n";
	}
}

namespace _sub_B // 15pts on 11:48
{
	int v[V],w[V],f[V],g[V],c[V];
	
	il void solve()
	{
		if(n*(n+1)/2-1>k || n==1) {cout<<"Impossible\n"; return;}
		if(n*(n+1)/2-1==k) {cout<<aaa; cout<<'\n'; return;}
		
		rep(i,0,max(n,k)+3) v[i]=w[i]=c[i]=0,f[i]=inf,g[i]=0;
		
		k-=n*(n+1)/2-1;
		int tot=0; v[++tot]=n-1,w[tot]=1;
		rep(i,1,n-1) v[++tot]=i*(i+1)/2,w[tot]=i+1;
		
//		cerr<<"tot = "<<tot<<'\n';
//		cerr<<"v : "; rep(i,1,tot) cerr<<v[i]<<" \n"[i==tot];
//		cerr<<"w : "; rep(i,1,tot) cerr<<w[i]<<" \n"[i==tot];
		
		f[0]=0;
		rep(i,1,k) rep(j,1,tot) if(i-v[j]>=0 && f[i-v[j]]+w[j]<f[i]) f[i]=f[i-v[j]]+w[j],g[i]=j;
		
		if(f[k]>=inf-712) {cout<<"Impossible\n"; return;}
		{
			int pos=k;
			while(pos) ++c[g[pos]],pos-=v[g[pos]];
		}
		
//		cerr<<"c : "; rep(i,1,tot) cerr<<c[i]<<" \n"[i==tot];
		
		cout<<aaa;
		rep(i,1,c[1]) cout<<0;
		rpe(i,tot,2) if(c[i])
		{
			string tmp="1";
			rep(j,1,i-1) tmp+='0';
			rep(j,1,c[i]) cout<<tmp;
		}
		
		cout<<'\n';
	}
} 

namespace _sub_C // 15pts on 12:30
{
	il void solve()
	{
		if(n*(n+1)/2-1>k) {cout<<"Impossible\n"; return;}
		
		int m=n;
		while(m*(m+1)/2-1-k<0) ++m;
		int x=m*(m+1)/2-k;
		
//		cerr<<"x = "<<x<<'\n';
		
		string t="$";
		rep(i,1,m) t+='0';
		rep(i,1,m-n+1)
		{
			int now=m-(i+n-1)+1;
			if(x-now>=0)
			{
				x-=now;
				rep(j,i,i+n-1) t[j]='1';
			}
		}
		
		if(x) {cout<<"Impossible\n"; return;}
		cout<<t.substr(1,m)<<'\n';
	}
}

il void solve()
{
	cin>>n>>k>>aaa; rep(i,1,n) a[i]=aaa[i-1]=='1';
	
//	_sub_B::solve();_bf::solve();cout<<endl;return;
	
	if(1<=test_id&&test_id<=3) _bf::solve();
	else if(4<=test_id&&test_id<=6) _sub_B::solve();
	else if(7<=test_id&&test_id<=9) _sub_C::solve();
	else _sub_C::solve();
	
	rep(i,0,n+1) a[i]=0; aaa="";
}

il void init()
{

}

bool mem_ed;
signed main()
{
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
//	ios::sync_with_stdio(0);
//	fprintf(stderr,"memory = %.3lf MB\n",abs(&mem_bg-&mem_ed)/1048576.);
	init(); scanf("%lld %lld",&test_id,&__T);
	rep(__Ti,1,__T) solve();
//	fprintf(stderr,"time = %.3lf ms\n\n",clock()*1e3/CLOCKS_PER_SEC);
	return 0;
}

