#include<bits/stdc++.h>
#define ll long long
#define uint unsigned
#define ull unsigned long long
#define pb push_back
#define fi first
#define se second
#define mkp make_pair
#define pii pair<int,int>
#define F(i,a,b) for(int i=(a),i##end=(b);i<=i##end;++i)
#define dF(i,a,b) for(int i=(a),i##end=(b);i>=i##end;--i)
#define all(x) x.begin(),x.end()
#define SZ(x) ((int)x.size())
#define inf 1000000000
#define infll 1000000000000000000ll
using namespace std;
void fre(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
}
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
bool ST;
const int maxn=255;
int testid,n,m,a[maxn],b[maxn];
namespace bf{
	vector<int>A,B,stk;
	bool flag=0;
	void dfs(int u){
		if(flag)return;
		if(u==n-m){
			if(A!=B)return;
			cout<<"Yes\n";
			for(int&i:stk)cout<<i<<' ';cout<<'\n';
			flag=1;
			return;
		}
		vector<int>tmp=A;
		{
			int x=A[0],y=A[1];
			A.erase(A.begin()),A.erase(A.begin());
			A.push_back(x^y);
			stk.push_back(1);
			dfs(u+1);
			stk.pop_back();
			A=tmp;
		}
		{
			int x=A.back();
			A.pop_back();
			int y=A.back();
			A.pop_back();
			A.insert(A.begin(),x^y);
			stk.push_back(2);
			dfs(u+1);
			stk.pop_back();
			A=tmp;
		}
	}
	void sol(){
		A.clear(),B.clear(),stk.clear(),flag=0;
		F(i,1,n)A.push_back(a[i]);
		F(i,1,m)B.push_back(b[i]);
		dfs(0);
		if(flag)return;
		cout<<"No\n";
	}
}
void solve(){
	cin>>n>>m;
	F(i,1,n)cin>>a[i];
	F(i,1,m)cin>>b[i];
	if(n==m){
		bool flag=1;
		F(i,1,n)if(a[i]!=b[i])flag=0;
		if(!flag)return cout<<"No\n",void();
		cout<<"Yes\n\n";
		return;
	}
	if(m==1){
		int sum=0;
		F(i,1,n)sum^=a[i];
		if(sum!=b[1])return cout<<"No\n",void();
		cout<<"Yes\n";
		F(i,1,n-m)cout<<1<<' ';
		cout<<'\n';
		return;
	}
	if(n<=16)return bf::sol(),void();
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int zsy=1;cin>>testid>>zsy;
	F(_,1,zsy)solve();
	// cerr<<"time used: "<<((double)clock()/CLOCKS_PER_SEC)<<endl;
	// cerr<<"memory used: "<<(abs(&ST-&ED)/1024.0/1024.0)<<"MiB"<<endl;
}
// g++ C.cpp -o a -std=c++14 -O2