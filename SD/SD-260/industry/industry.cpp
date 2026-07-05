#include<bits/stdc++.h>
using namespace std;
#define int long long
#define FOR(i,x,y) for(int i=(x);i<=(y);i++)
#define ROF(i,x,y) for(int i=(x);i>=(y);i--)
#define pb push_back

const int N=1e5+5;
int root;

void print(int x){
	if(x<0) putchar('-'),x=-x;
	if(x<10) putchar(x+'0');
	else print(x/10),putchar(x%10+'0'); 
}

vector<int> e[N];
string s[N];

void DaFaShi(int u,int fa){
	if(e[u].size()<=1 and u!=root) {
		s[u].pb('E');return;
	}
	for(auto v:e[u]){
		if(v==fa) continue;
		DaFaShi(v,u);
		s[u].pb('{');s[u]+=s[v];s[u].pb('0');
	}
	//cout<<u<<s[u]<<'\n';
} 

bool larger(int x,int y){
	string a=s[x],b=s[y];
//	cout<<"?"<<x<<a<<'\n'<<y<<b<<'\n'<<'\n'; 
	int la=a.size(),lb=b.size();
	for(int i=0;i<min(la,lb);i++){
		if(a[i]>b[i]) return 1;
	}
	return 0;
}

int solve0d00(int n,int S,int t,int r){
	root=S;
	DaFaShi(S,0);
	int ans=1;
	FOR(i,1,n){
		if(larger(i,t)) ans++;
	}
	if(ans<=r) return 1;
	else return 0;
}

void solve(int n,int S,int t,int ox,int oy,int r){
	FOR(i,0,n) s[i].clear();
	print(solve0d00(n,S,t,r)),putchar('\n');
}

signed main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	
	int c,n;
	cin>>c>>n;
	FOR(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].pb(v);e[v].pb(u);
	}
	int m;cin>>m;
	FOR(i,1,m){
		//s,t,ox,oy,r
		int S,T,OX,OY,R;
		cin>>S>>T>>OX>>OY>>R;
		solve(n,S,T,OX,OY,R);
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
