#include <bits/stdc++.h>
using namespace std;

using ui = unsigned;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(l);i>=(r);--i)
#define repn(i,n) for(int i=0;i<(n);++i)
#define sizc(x) ((int)(x).size())
#define allc(x) (x).begin(),(x).end()
#define fir first
#define sec second

bool Mst;

constexpr int N = 205, L = 505;

int tc;
int n,k,m;
char s[N];
int lcp[N];
int kmp[N];
bitset<3001> f[3000000];
int id[505][205][505][2];
int ak[N][2],ap[N][2],to[N][2];
int tot;
namespace B{
	int dp[3005];
	int fr[3005];
	void solve(){
		if(n==1){
			cout<<"Impossible\n";
			return;
		}
		auto pri=[&](int l){
			int t=min(l,n-1);
			return (l+l-t+1)*t/2;
		};
		rep(i,1,k){
			dp[i]=1e9,fr[i]=0;
			for(int j=1;;++j){
				ll s=pri(j);
				if(s>i)break;
				int v=dp[i-s]+j+1;
				if(v<dp[i])dp[i]=v,fr[i]=j;
			}
		}
		int fj=-1;
		int val=1e9;
		for(int j=n;;++j){
			int s=pri(j);
			if(s>k)break;
			int v=dp[k-s]+j;
			if(v<val)val=v,fj=j;
		}
		if(val==1e9){
			cout<<"Impossible\n";
			return;
		}
		string ans;
		int p=k-pri(fj);
		ans+=string(fj,'0');
		while(p){
			ans+='1';
			ans+=string(fr[p],'0');
			p-=pri(fr[p]);
		}
		cout<<ans<<'\n';
	}
}
void solve(){
	cin>>n>>k;
	rep(i,1,n)cin>>s[i];
	s[n+1]=0;
	if(count(s+1,s+n+1,'0')==n){
		B::solve();
		return;
	}
	int cnt=0;
	rep(i,1,n)rep(j,i,n)cnt+=string(s+i,s+j+1)<string(s+1,s+n+1);
	if(cnt>k){
		cout<<"Impossible\n";
		return;
	}
	lcp[1]=n;
	rep(i,2,n){
		lcp[i]=0;
		while(s[lcp[i]+1]==s[lcp[i]+i])++lcp[i];
	}
	rep(i,2,n){
		kmp[i]=kmp[i-1];
		while(kmp[i]&&s[kmp[i]+1]!=s[i])kmp[i]=kmp[kmp[i]];
		if(s[kmp[i]+1]==s[i])++kmp[i];
	}
	rep(x,0,1)ap[0][x]=(x==0&&s[1]=='1'),ak[0][x]=string(1,char(x+'0'))<string(s+1,s+n+1),to[0][x]=s[1]-'0'==x;
	rep(i,1,n)rep(x,0,1){
		int p=i;while(p&&s[p+1]!=x+'0')p=kmp[p];
		if(s[p+1]==x+'0')++p;
		to[i][x]=p;
		ak[i][x]=ap[i][x]=0;
		rep(j,1,i+1){
			string ss=string(s+j,s+i+1);ss+=x+'0';
			if(ss<string(s+1,s+n+1)){
				++ak[i][x];
				if(j<=i+1-p)++ap[i][x];
			}
		}
	}
	id[0][0][0][0]=++tot;
	f[tot][0]=1;
	int len=0;
	int X=-1,Y=-1,Z=-1,K=k;
	while(true){
		++len;
		rep(x,0,n)repn(y,len)rep(z,0,1)if(id[len-1][x][y][z]){
			rep(w,0,1){
				int xx=to[x][w];
				int yy=y+ap[x][w];
				int zz=z||xx==n;
				if(!id[len][xx][yy][zz])id[len][xx][yy][zz]=++tot;
				f[id[len][xx][yy][zz]]|=f[id[len-1][x][y][z]]<<ak[x][w]+y;
			}
		}
		bool ok=0;
		rep(x,0,n)rep(y,0,len)if(id[len][x][y][1]&&f[id[len][x][y][1]][k]){
			X=x,Y=y,Z=1,ok=1;
			break;
		}
		if(ok)break;
	}
	string ans;
	per(i,len-1,0){
		bool ok=0;
		rep(x,0,n)rep(y,0,i)rep(z,0,1)if(id[i][x][y][z])rep(w,0,1)if(!ok){
			int xx=to[x][w];
			int yy=y+ap[x][w];
			int zz=z||xx==n;
			if(xx!=X||yy!=Y||zz!=Z)continue;
			int ad=ak[x][w]+y;
			if(ad<=K&&f[id[i][x][y][z]][K-ad])X=x,Y=y,Z=z,K-=ad,ok=1,ans+=w+'0';
		}
	}
	reverse(allc(ans));
	cout<<ans<<'\n';
	rep(i,1,tot)f[i].reset();
	rep(i,0,len)rep(j,0,n)rep(k,0,len)rep(l,0,1)id[i][j][k][l]=0;
	tot=0;
}

bool Med;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	int T;cin>>tc>>T;
	while(T--)solve();
}