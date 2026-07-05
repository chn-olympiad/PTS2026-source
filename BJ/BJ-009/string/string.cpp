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
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
}
template<typename T>inline void chkmax(T&x,const T&y){ x=max(x,y); }
template<typename T>inline void chkmin(T&x,const T&y){ x=min(x,y); }
bool ST;
const int maxn=205,KR=3005;
string str;
int fail[maxn],a[maxn],n,k,nxt[maxn][2],testid,dt[maxn][2],td[maxn][2];
#define node array<int,4>
vector<node>vec[114514];
namespace ds{
	const ll down=(1<<24)-1;
	const int AR=2.5e7;
	int hd[1<<24],nxt[AR],tot=0;
	pair<ll,bool>Val[AR];
	ll id[AR];
	inline void clear(){
		memset(hd,0,sizeof hd),tot=0;
	}
	inline bool chk(ll x){
		for(int u=hd[x&down];u;u=nxt[u])if(id[u]==x)return 1;
		return 0;
	}
	inline void ins(ll x,pair<ll,bool>y){
		Val[++tot]=y,id[tot]=x,nxt[tot]=hd[x&down],hd[x&down]=tot;
	}
	inline pair<ll,bool>qry(ll x){
		for(int u=hd[x&down];u;u=nxt[u])if(id[u]==x)return Val[u];
		return {-1,0};
	}
}
void solve(){
	cin>>n>>k>>str,str=' '+str;
	F(i,0,12000)vec[i].clear();
	memset(fail,0,sizeof fail);
	memset(nxt,0,sizeof nxt);
	F(i,1,n)a[i]=(str[i]=='1');
	F(i,2,n){
		int j=fail[i-1];
		for(;j&&a[j+1]!=a[i];j=fail[j]);
		if(a[j+1]==a[i])++j;
		fail[i]=j;
	}
	F(i,0,n-1){
		F(c,0,1)
			if(a[i+1]==c)nxt[i][c]=i+1;
			else nxt[i][c]=nxt[fail[i]][c];
	}
	F(c,0,1){
		int pos=fail[n];
		if(a[pos+1]==c)nxt[n][c]=pos+1;
		else nxt[n][c]=nxt[fail[pos]][c];
	}
	F(i,0,n)F(c,0,1){
		int cnt=0,tot=0;
		for(int p=(i==n?fail[n]:i);;p=fail[p]){
			if(c==0){
				if(a[p+1]==0){
					if(p<n-1)++tot;
				} else{
					// t'<s
					++cnt;
				}
			} else{
				if(a[p+1]==0){
					// t'>s
				} else{
					if(p<n-1)++tot;
				}
			}
			if(!p)break;
		}
		dt[i][c]=cnt,td[i][c]=tot+cnt;
	}
	ds::clear();
	auto Hash=[&](int u,int x,int y,int mch)->ll{
		return 1ll*u+205ll*x+616025ll*y+1851155125ll*mch;
	};
	vec[0].push_back({0,0,0,0});
	ds::ins(0,mkp(-1,0));
	int cnt=0;
	F(d,0,(k<<2)){
		if(vec[d].empty())return cout<<"Impossible\n",void();
		for(auto&[u,x,y,mch]:vec[d]){
			const ll H=Hash(u,x,y,mch);
			F(c,0,1){
				int v=nxt[u][c],dx=dt[u][c],dy=x+td[u][c];
				if(v==u&&!dx&&!dy)continue;
				ll tmp=Hash(v,x+dx,y+dy,mch|(v==n));
				if(ds::chk(tmp)||y+dy>k)continue;
				if(y+dy==k&&(mch||(v==n))){
					ll cur=H;
					vector<int>ans;
					F(_,1,d){
						pair<ll,bool>val=ds::qry(cur);
						ans.push_back(val.se);
						cur=val.fi;
					}
					reverse(all(ans));
					ans.push_back(c);
					for(int&i:ans)cout<<i;
					cout<<'\n';
					return;
				}
				ds::ins(tmp,mkp(H,c));
				vec[d+1].push_back({v,x+dx,y+dy,mch|(v==n)});
			}
		}
	}
	cout<<"Impossible\n";
}
bool ED;
signed main(){
	fre(),ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int zsy=1;cin>>testid>>zsy;
	F(_,1,zsy)solve();
	// cerr<<"time used: "<<((double)clock()/CLOCKS_PER_SEC)<<endl;
	// cerr<<"memory used: "<<(abs(&ST-&ED)/1024.0/1024.0)<<"MiB"<<endl;
}
// g++ string.cpp -o a -std=gnu++14 -O2 -static