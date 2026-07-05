#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pb push_back
#define fi first
#define se second
#define mkp make_pair
#define pii pair<int,int>
#define chkmax(a,b) a=max(a,b)
#define chkmin(a,b) a=min(a,b)
using namespace std;
int Testid,T;
string s;
int n,k;
int calc(string t){
	int l=t.size();
	bool flag=0;
	for(int i=0;i+n-1<l;i++){
		bool nw=1;
		for(int j=0;j<n;j++)if(t[i+j]!=s[j])nw=0;
		if(nw)flag=1;
	}
	if(!flag)return -1;
	int cal=0;
	for(int i=0;i<l;i++){
		string q="";
		for(int j=i;j<l;j++){
			q.pb(t[j]);
			if(q<s)cal++;
		}
	}
	return cal;
}
void solveA(){
	cin>>n>>k;
	cin>>s;
	string ans;
	for(int len=n;len<=15;len++){
		for(int s=0;s<(1<<len);s++){
			ans="";
			for(int i=0;i<len;i++){
				if(s>>i&1)ans.pb('1');
				else ans.pb('0');
			}
			if(calc(ans)==k){cout<<ans<<'\n'; return ;}
		}
	}
	cout<<"Impossible\n";
}
bitset<2015>dp[2][52][2002];
struct Node{
	int y,z;
	bool x,w;
	void init(int yy,int zz,int xx,int ww){
		y=yy,z=zz,x=xx,w=ww;
	}
};
vector<Node> f[2][52][2002];
Node trs(Node t,int x){
	Node nx;
	if(x==0){
		nx.y=min(n,t.y+1);
		nx.z=min(k+1,min(n-1,nx.y)+t.z);
		nx.x=t.x|(nx.y==n);
		nx.w=x;
		return nx;
	}
	else{
		nx.y=0;
		nx.z=t.z;
		nx.x=t.x;
		nx.w=x;
		return nx;
	}
}
Node trsx(Node t,int x,int len){
	Node nx;
	if(x==1){
		nx.y=min(n,t.y+1);
		int ad=(nx.y==n)?(n-1):len;
		nx.z=min(k+1,ad+t.z);
		nx.x=t.x|(nx.y==n);
		nx.w=x;
		return nx;
	}
	else{
		nx.y=0;
		nx.z=min(k+1,t.z+len);
		nx.x=t.x;
		nx.w=x;
		return nx;
	}
}
void construct(int j,int w,int l,int i){
	if(!i){cout<<endl;return ;}
	Node ls=f[j][l][w][i];
	cout<<ls.w;
	construct(ls.x,ls.z,ls.y,i-1);
}
void solveB(){
	cin>>n>>k;
	cin>>s;
	int mx=10;
	if(n!=1)mx=(k/(n-1))+3*n+1;
	for(int i:{0,1})for(int j=0;j<=k+1;j++)for(int w=0;w<=n;w++){
		f[i][w][j].resize(mx+1);
		for(int r=0;r<=mx;r++)dp[i][w][j][r]=0;
	}
	dp[0][0][0][0]=1;
	for(int i=0;i<mx;i++){
		for(int j=0;j<=n;j++)if(dp[1][j][k][i])return construct(1,k,j,i);
		for(int j:{0,1})for(int w=0;w<=k;w++)for(int l=0;l<=n;l++)if(dp[j][l][w][i]){
			for(int x:{0,1}){
				Node nw; nw.init(l,w,j,x);
				Node nx=trs(nw,x);
				dp[nx.x][nx.y][nx.z][i+1]=1;
				f[nx.x][nx.y][nx.z][i+1]=nw;
			}
		}
	}
	cout<<"Impossible\n";
}
void solveC(){
	cin>>n>>k;
	cin>>s;
	int mx=100;
	if(n!=1)mx=(k/(n-1))+3*n+1;
	for(int i:{0,1})for(int j=0;j<=k+1;j++)for(int w=0;w<=n;w++){
		f[i][w][j].resize(mx+1);
		for(int r=0;r<=mx;r++)dp[i][w][j][r]=0;
	}
	dp[0][0][0][0]=1;
	for(int i=0;i<mx;i++){
		for(int j=0;j<=n;j++)if(dp[1][j][k][i])return construct(1,k,j,i);
		for(int j:{0,1})for(int w=0;w<=k;w++)for(int l=0;l<=n;l++)if(dp[j][l][w][i]){
			for(int x:{0,1}){
				Node nw; nw.init(l,w,j,x);
				Node nx=trsx(nw,x,i+1);
				dp[nx.x][nx.y][nx.z][i+1]=1;
				f[nx.x][nx.y][nx.z][i+1]=nw;
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>Testid>>T;
	if(Testid<=3)while(T--)solveA();
	if(4<=Testid && Testid<=6)while(T--)solveB();
	if(7<=Testid && Testid<=9)while(T--)solveC();
}
