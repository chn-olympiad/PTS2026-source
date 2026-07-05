#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int MAXN=1e5+5,MR=3005,NBS=2e6+5;
bool Mbe;
int n,k,tot,bsc;string s;
int trie[MAXN][2],fail[MAXN],bonus[MAXN];bool gts[MAXN];
vector<int> son[MAXN];
//  bonus: + k (k>=0) or + all (k=-1)
bitset<MR> dp[NBS],I,J;
bool Med;
// dp[i][j][k][t]: now length = i, at DFA j, yes/no include s, can be t
inline int Id(int i,int j,int k){return (i*(tot+1)+j)*2+k;}
void init(){
	memset(trie,0,sizeof(trie));
	memset(fail,0,sizeof(fail));
	memset(bonus,0,sizeof(bonus));
	memset(gts,0,sizeof(gts));
	for(int i=0;i<MAXN;i++) son[i].clear();
	for(int i=0;i<=bsc;i++) dp[i].reset();
	I.reset();
}
void add(string s){
//	cerr<<"add "<<s<<endl;
	int u=0;
	reverse(s.begin(),s.end());
	for(char ch:s){
		int c=ch-'0';
		if(!trie[u][c]) trie[u][c]=++tot;
		u=trie[u][c];
	}
}

void build_bonus(int u,string t){
	if(trie[u][0]) build_bonus(trie[u][0],"0"+t);
	if(trie[u][1]) build_bonus(trie[u][1],"1"+t);
	bonus[u]=-1;
	for(int i=0;i<t.length()&&i<s.length();i++){
		if(s[i]=='0'&&t[i]=='1') {bonus[u]=i;return;}
		if(s[i]=='1'&&t[i]=='0') return;
	}
	if(t.length()>=s.length()) bonus[u]=(int)s.length()-1;
}
void dfs_g(int u){
	gts[u]=true;
	for(int v:son[u]) dfs_g(v);
}
void build_ACAM(){
	// build ACAM
	queue<int> q;
	for(int i:{0,1}) if(trie[0][i]) q.push(trie[0][i]);
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int c:{0,1}){
			if(trie[u][c]) fail[trie[u][c]]=trie[fail[u]][c],q.push(trie[u][c]);
			else trie[u][c]=trie[fail[u]][c];
		}
	}
	for(int i=1;i<=tot;i++) son[fail[i]].push_back(i);
	
	// build gts
	string t=s;reverse(t.begin(),t.end());
	int u=0;
	for(auto ch:t) u=trie[u][ch-'0'];
	assert(u>0);
	dfs_g(u);
	
//	cerr<<"tot = "<<tot<<endl;
	
//	cerr<<"build ACAM"<<endl;
//	for(int i=0;i<=tot;i++){
//		cerr<<i<<" -> "<<trie[i][0]<<' '<<trie[i][1]<<"  bonus = "<<bonus[i]<<endl;
//	}
}
bool check_self(){
	int sum=0,u=0,len=0;
	string t=s;reverse(t.begin(),t.end());
	for(auto ch:t){
		len++,u=trie[u][ch-'0'];
		if(bonus[u]==-1) sum+=len;
		else sum+=bonus[u];
	}
	return sum<=k;
}
void answer(int len,int u,int oo,int k){
	assert(dp[Id(len,u,oo)][k]==1);
//	cerr<<"answer: "<<len<<' '<<u<<' '<<oo<<' '<<k<<'\n'; 
	if(len==0) return;
	for(int v=0;v<=tot;v++) for(int o:{0,1}) if(dp[Id(len-1,v,o)].any()){
		for(int c:{0,1}){
			int w=trie[v][c];
			if(w!=u||(o|gts[w])!=oo) continue;
			J=dp[Id(len-1,v,o)];
			J<<=(bonus[w]==-1?len:bonus[w]);
			if(J[k]){
				cout<<c;
				answer(len-1,v,o,k-(bonus[w]==-1?len:bonus[w]));
				return;
			}
		}
	}
	assert(0);
}
void solve(){
	init();
	cin>>n>>k>>s;
//	cerr<<"string = "<<s<<endl;
	tot=0;
	for(int i=0;i<n;i++) for(int j=1;i+j<=n;j++){
		string t=s.substr(i,j);
		add(t+"0");add(t+"1");
	}
	build_bonus(0,"");build_ACAM();
	
	// check whether #s <= k
	if(!check_self()){
		cout<<"Impossible\n";
		return;
	}
	
	// start dp
	for(int i=0;i<=k;i++) I[i]=true;
	
	// dp[i][j][k][t]: now length = i, at DFA j, yes/no include s, can be t
	dp[Id(0,0,0)][0]=true;
	for(int len=1;;len++){
//		cerr<<len<<' '<<tot<<'\n';
		if(Id(len,tot,1)>=NBS){
			cout<<"Impossible\n";
//			cerr<<"Fail"<<endl;
//			cerr<<n<<' '<<k<<'\n'<<s<<'\n';
			return;
		}
		bsc=Id(len,tot,1); // for init
		assert(Id(len,tot,1)<NBS);
		for(int u=0;u<=tot;u++) for(int o:{0,1}) if(dp[Id(len-1,u,o)].any()){
			// move 0
			for(int c:{0,1}){
				int v=trie[u][c];
				J=dp[Id(len-1,u,o)];
				J<<=(bonus[v]==-1?len:bonus[v]);
				J&=I;
				dp[Id(len,v,o|gts[v])]|=J;
			}
		}
		for(int u=0;u<=tot;u++) if(dp[Id(len,u,1)][k]){
			answer(len,u,1,k);cout<<'\n';
			return;
		}
		bool flag=false;
		for(int u=0;u<=tot;u++) for(int o:{0,1}) flag|=(dp[Id(len-1,u,o)]!=dp[Id(len,u,o)]);
		if(!flag) break;
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
//	cerr<<"Memory: "<<1.*(&Mbe-&Med)*1.0/1024/1024<<'\n';
	int c,T;cin>>c>>T;
	while(T--) solve();
}

