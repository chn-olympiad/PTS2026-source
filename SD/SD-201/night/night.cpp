#include <bits/stdc++.h>
#define ll long long
#define lowbit(x) (x&-x)
#define mk make_pair
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define PIL pair<int,ll>
#define PLI pair<ll,int>
#define x first
#define y second
#define N 50005
#define mod 998244353
using namespace std;
struct mint{
	int x;
	mint(ll y=0,int fg=0){
		if(fg)x=(int)(y);
		else x=(int)((y%mod+mod)%mod);
	}
	friend mint ksm(mint a,ll b);
	const mint inv(){
		return ksm(*this,mod-2);
	}
};
mint operator +(const mint a,const mint b){
	int res=a.x+b.x;
	if(res>=mod)res-=mod;
	return mint(res,1);
}
mint operator -(const mint a,const mint b){
	int res=a.x-b.x;
	if(res<0)res+=mod;
	return mint(res,1);
}
mint operator *(const mint a,const mint b){
	return mint(1ll*a.x*b.x%mod,1);
}
mint operator +=(mint &a,const mint b){
	a=a+b;
	return a;
}
mint operator -=(mint &a,const mint b){
	a=a-b;
	return a;
}
mint operator *=(mint &a,const mint b){
	a=a*b;
	return a;
}
mint ksm(mint a,ll b){
	mint res(1,1);
	for(;b;b>>=1,a*=a)
		if(b&1)res*=a;
	return res;
}
istream& operator >>(istream& in,mint &b){
	ll y;
	in>>y;
	b=mint(y);
	return in;
}
ostream& operator <<(ostream& out,mint b){
	return out<<b.x;
}
int f[505][505];
int a[N],b[N];
int n,m,c;
void zuo(int l,int r){
	if(l+r==1)return ;
	if(l>=2){
		cout<<"1 ";
		zuo(l-2,r+1);
		return ;
	}
	if(r>=2){
		cout<<"2 ";
		zuo(l+1,r-2);
		return ;
	}
}
namespace baoli{
	deque<int> s1,s2;
	vector<int> xv;
	int fg;
	void dfs(int st){
		if(fg)return ;
		if(s2.size()==s1.size()){
			if(s1!=s2)return ;
			fg=1;
			cout<<"Yes\n";
			for(int u:xv)cout<<u<<" ";
			cout<<'\n';
			return ;
		}
		int u1=s1.front(),u2;
		s1.pop_front();
		u2=s1.front();
		s1.pop_front();
		s1.push_back(u1^u2);
		xv.push_back(1);
		dfs(st+1);
		xv.pop_back();
		s1.pop_back();
		s1.push_front(u2),s1.push_front(u1);
		
		
		u1=s1.back();
		s1.pop_back();
		u2=s1.back();
		s1.pop_back();
		s1.push_front(u1^u2);
		xv.push_back(2);
		dfs(st+1);
		xv.pop_back();
		s1.pop_front();
		s1.push_back(u2),s1.push_back(u1);
	}
	void sol(){
		s1.clear(),s2.clear();
		for(int i=1;i<=n;++i)s1.push_back(a[i]);
		for(int i=1;i<=m;++i)s2.push_back(b[i]);
		fg=0;
		dfs(0);
		if(!fg){
			cout<<"No\n";
			return ;
		}
		
	}	
};
namespace m_2{
	int qian[N],hou[N];
	void sol(){
		for(int i=1;i<=n;++i)qian[i]=qian[i-1]^a[i];
		hou[n+1]=0;
		for(int i=n;i>=1;--i)hou[i]=hou[i+1]^a[i];
		if(qian[n]!=(b[1]^b[2])){
			cout<<"No\n";
			return ;
		}
//		cerr<<qian[37]<<' '<<(hou[1]^hou[38])<<"oo\n";
		for(int l=0;l<=n;++l){
			for(int r=n+1;r>=l+2;--r){
				if((qian[l]^hou[r])==b[1]){
					if((f[l][n-r+1]==1&&f[0][r-l-1]==2)||(f[l][n-r+1]==2&&f[r-l-1][0]==2)){
//						cerr<<l<<' '<<r<<' '<<f[l][n-r+1]<<"oo\n";
						cout<<"Yes\n";
						zuo(l,n-r+1);
						if(f[l][n-r+1]==1&&f[0][r-l-1]==2){
							zuo(0,r-l-1);
						}
						else{
							zuo(r-l-1,0);
						}
						cout<<'\n';
						goto IE;
					}
				}
				if((qian[l]^hou[r])==b[2]){
					if((f[l][n-r+1]==2&&f[r-l-1][0]==1)||(f[l][n-r+1]==1&&f[0][r-l-1]==1)){
//						cerr<<l<<' '<<r<<' '<<f[l][n-r+1]<<' '<<"oo\n";
						cout<<"Yes\n";
						zuo(l,n-r+1);
						if(f[l][n-r+1]==2&&f[r-l-1][0]==1){
							zuo(r-l-1,0);
						}
						else{
							zuo(0,r-l-1);
						}
						cout<<'\n';
						goto IE;
					}
				}
				
			}
		}
		cout<<"No\n";
		IE:;
	}
};
namespace bx{
	int dp[255][255];
	int lst[255][255];
	int qian[N];
	void sol(){
		memset(dp,0,sizeof(dp));
		for(int i=1;i<=n;++i)qian[i]=qian[i-1]^a[i];
		dp[2][2]=1;
		for(int i=3;i<=n;++i){
			if(i>m||a[i]!=b[i]){
				break;
			}
			dp[i][i]=1;
			lst[i][i]=i-1;
		}
		for(int i=2;i<n;++i){
			for(int j=2;j<m;++j){
				if(!dp[i][j])continue;
//				cerr<<i<<" "<<j<<"kk\n";
				for(int k=i+1;k<=n;++k){
					if((qian[k]^qian[i])==b[j+1]&&f[0][k-i]==2){
						dp[k][j+1]=1;
						lst[k][j+1]=i;
					}
				}
			}
		}
		if(!dp[n][m]){
			cout<<"No\n";
			return ;
		}
		cout<<"Yes\n";
		vector<PII> s;
		int now=n,n2=m;
		while(now!=2){
			s.push_back({lst[now][n2]+1,now});
			now=lst[now][n2];
			--n2;
		}
		for(PII o:s){
			int len=o.y-o.x+1;
			if(len==1)break;
			while(len){
				cout<<"2 2 ";
				len-=4;
				if(!len)break;
				cout<<"1 ";
				len+=1;
			}
		}
		for(PII o:s){
			int len=o.y-o.x+1;
			if(len==1)break;
			cout<<"1 ";
		}
		cout<<'\n';
	}	
};
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;++i)cin>>a[i];
	for(int i=1;i<=m;++i)cin>>b[i];
	if(n<=16&&m<=16){
		baoli::sol();
		return ;
	}
	if(m==1){
		int yi=0;
		for(int i=1;i<=n;++i)yi^=a[i];
		if(yi==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;++i)cout<<"1 ";
			cout<<'\n';
			return ;
		}
		cout<<"No\n";
		return ;
	}
	if(m==2){
//		cerr<<1<<"::\n";
		m_2::sol();
		return ;
	}
//	if(c>=7&&c<=11){
		bx::sol();
		return ;
//	}
//	cx::sol();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	f[1][0]=1,f[0][1]=2;
	for(int len=2;len<=250;++len)
		for(int i=0;i<=len;++i){
			int j=len-i;
			if(i>=2){
				f[i][j]|=f[i-2][j+1];
			}
			if(j>=2){
				f[i][j]|=f[i+1][j-2];
			}
//			if(i==0)
//			cerr<<i<<' '<<j<<" "<<f[i][j]<<"[[\n";
		}
	int tt;
	cin>>c>>tt;
//	tt=1;
	while(tt--){
		solve();
		
	}
	return 0;
}
/*


*/
