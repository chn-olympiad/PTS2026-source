#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define fd(i,r,l) for(int i=r;i>=l;i--)
#define pii pair<int,int>
#define fi first
#define se second
#define pb push_back
const int mod=998244353;
template<typename T>inline void cmax(int&x,int y){x=(x>y?x:y);}
template<typename T>inline void cmin(int&x,int y){x=(x<y?x:y);}
inline void read(int&x){
	x=0;
	int b=1;
	char c=getchar();
	while(c<48||c>57)b=(c=='-'?-b:b),c=getchar();
	while(c>=48&&c<=57)x=x*10+(c^48),c=getchar();
	x*=b;
}
inline void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar((x%10)^48);
}
int n,x,y,m,s,t,ox,oy,r,ans;
bool flg,b[100005],b_[100005];
vector<int>e[100005];
void dfs(int x,int y,int fa,bool*B){
	B[x]=1;
	if(x==y)return flg=1,void();
	for(int i:e[x])if(i^fa){
		dfs(i,y,x,B);
		if(flg)return;
	}
	B[x]=0;
}
pair<vector<int>,int>v[100005];
int siz[100005];
void dfs2(int x,int f){
	siz[x]=1,v[x]={{},x};
	for(int i:e[x])if(i^f){
		dfs2(i,x),v[x].fi.pb(siz[i]),siz[x]+=siz[i];
		if(v[x].fi.size()>=v[i].fi.size())for(int j:v[i].fi)v[x].fi.pb(j);
		else{
			vector<int>tmp=v[i].fi;
			for(int j:v[x].fi)tmp.pb(j);
			v[x].fi=tmp;
		}
	}
}
inline bool cmp(pair<vector<int>,int>x,pair<vector<int>,int>y){
	fo(i,0,min((int)x.fi.size()-1,(int)y.fi.size()-1))
		if(x.fi[i]^y.fi[i])return x.fi[i]>y.fi[i];
	return x.fi.size()>y.fi.size();
}
void work(int x,int r){
	dfs2(x,0);
	fo(i,1,n)sort(v[i].fi.rbegin(),v[i].fi.rend());
	sort(v+1,v+1+n,cmp);
	int rnk=1;
//	cout<<x<<'\n';
	fo(i,1,n){
//		cout<<"-- "<<v[i].se<<' '<<rnk<<"   "<<r<<' '<<b_[v[i].se]<<'\n';
		if(b_[v[i].se])ans+=(rnk<=r);
		if(i<n&&cmp(v[i],v[i+1]))rnk=i+1;
	}
//	cout<<x<<' '<<r<<'\n';
}
void solve(int _){
	cin>>n;
	fo(i,2,n)cin>>x>>y,e[x].pb(y),e[y].pb(x);
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r,ans=0;
		flg=0,dfs(s,ox?t:s,0,b),flg=0,dfs(oy?s:t,t,0,b_);
		fo(i,1,n)if(b[i])work(i,r);
		cout<<ans<<'\n',fill(b+1,b+1+n,0),fill(b_+1,b_+1+n,0);
	}
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	int C,T=1;
	cin>>C;
	fo(_,1,T)solve(C);
	return 0;
}
