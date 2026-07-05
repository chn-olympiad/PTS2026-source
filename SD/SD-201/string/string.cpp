#include <bits/stdc++.h>
#define ll long long
#define lowbit(x) (x&-x)
#define mk make_pair
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define PIL pair<int,ll>
#define PLI pair<ll,int>
#define N 20005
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
int n,k;
string s;
int nxt[N];
int f[205][3005][205][2];
array<int,4> xin[205][2][2];
struct node{
	int i,j,k,l;
};
string ans;
void dfs(int i,int j,int k,int l){
	if(f[i][j][k][l]==0)return ;
	for(int p=0;p<=n;++p){
		for(int w=0;w<2;++w){
			for(int jie=0;jie<2;++jie){
				if(xin[p][w][jie][0]!=i||xin[p][w][jie][3]!=l||k-xin[p][w][jie][2]<0||j-xin[p][w][jie][1]-(k-xin[p][w][jie][2])<0)continue;
				if(f[p][j-xin[p][w][jie][1]-(k-xin[p][w][jie][2])][k-xin[p][w][jie][2]][w]!=f[i][j][k][l]-1)continue;
				dfs(p,j-xin[p][w][jie][1]-(k-xin[p][w][jie][2]),k-xin[p][w][jie][2],w);
				cout<<jie;
				ans+=jie+'0';
				return ;
			}
		}
	}
}
ll ge(){
	string ss=s;
	ss.erase(ss.begin());
	ll sum=0;
	for(int i=0;i<ans.size();++i){
		for(int j=i;j<ans.size();++j){
			if(ans.substr(i,j-i+1)<ss){
				++sum;
			}
		}
	}
	return sum;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	s=" "+s;
	nxt[1]=0;
	for(int i=2;i<=n;++i){
		int j=nxt[i-1];
		while(j&&s[i]!=s[j+1])j=nxt[j];
		if(s[i]==s[j+1])++j;
		nxt[i]=j;
	} 
	for(int i=0;i<=n;++i){
		vector<int> g;
		int xian=i;
		if(i==n)xian=nxt[i];
		int oo=xian;
		while(xian){
			g.push_back(xian+1);
			xian=nxt[xian];
		}
		g.push_back(1);
		for(int j=0;j<2;++j){
			int sum=0,sum2=0;
			for(int u:g){
				if(j<s[u]-'0'){
					++sum;
				}
				if(j<=s[u]-'0'){
					++sum2;
				}
			}
			int pi=oo;
			while(pi&&s[pi+1]-'0'!=j)pi=nxt[pi];
			if(s[pi+1]-'0'==j)++pi;
			if(pi==n)--sum2;
			xin[i][0][j]={pi,sum2,sum,(pi==n)};
			xin[i][1][j]={pi,sum2,sum,1};
		}
	}
	memset(f,0x3f,sizeof(f));
	queue<node> dui;
	dui.push({0,0,0,0});
	f[0][0][0][0]=0;
	ans="";
	int fg=0;
//	cerr<<xin[1][0][0][0]<<"oo\n";
	while(!dui.empty()){
		node u=dui.front();
		dui.pop();
		if(u.j==k&&u.l==1){
			fg=1;
			dfs(u.i,u.j,u.k,u.l);
			break;
		}
//		cerr<<u.i<<' '<<u.j<<' '<<u.k<<' '<<u.l<<' '<<f[u.i][u.j][u.k][u.l]<<"[[\n";
		for(int w=0;w<2;++w){
			int xi=xin[u.i][u.l][w][0],xj=u.j+xin[u.i][u.l][w][1]+u.k,xk=u.k+xin[u.i][u.l][w][2],xl=xin[u.i][u.l][w][3];
			if(xj>k||xk>200)continue;
			if(f[xi][xj][xk][xl]>1e9){
				f[xi][xj][xk][xl]=f[u.i][u.j][u.k][u.l]+1;
				dui.push({xi,xj,xk,xl});
			}
		}
	}
	if(!fg){
		cout<<"Impossible\n";
		return ;
	}
//	if(ge()!=k){
//		cerr<<"No\n";
//	}
	cout<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int tt;
	cin>>tt>>tt;
	while(tt--){
		solve();
		
	}
	return 0;
}
/*

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
