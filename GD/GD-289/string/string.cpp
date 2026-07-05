#include<bits/stdc++.h>
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
int c,t,n,k;
STR s;
namespace Subtask1{
	int a[20],up,tag,ans[20],len;
	void dfs(int x){
		if(tag) return ;
		if(x==up+1){
			int cnt=0;
			bool fla=0;
			for(int l=1;l<=up;++l)
				for(int r=l;r<=up;++r){
					STR p="";
					for(int i=l;i<=r;++i) p+=(char)(a[i]^48);
					if(p<s) ++cnt;
					if(p==s) fla=1;
				}
			if(fla && cnt==k){
				tag=1,len=up;
				for(int i=1;i<=up;++i) ans[i]=a[i];
			}
			return ;
		}
		a[x]=0,dfs(x+1),a[x]=1,dfs(x+1);
		return ;
	}
	void solve(){
		tag=len=0,mem(ans,0);
		for(up=(int)s.size();up<=15;++up){
			dfs(1);
			if(tag) break;
		}
		if(!tag) cout<<"Impossible\n";
		else{
			for(int i=1;i<=len;++i) cout<<ans[i];
			cout<<"\n";
		}
		return ;
	}
}
struct node{int val,w1,w2,w3;node(){val=w1=w2=w3=0;}node(int a,int b,int c,int d) {val=a,w1=b,w2=c,w3=d;}};
namespace Subtask2{
	vector<vector<vector<node> > > dp[2];
//	int dp[2010][2][2050][60];
	void dfs(int a,int b,int c,int d){
		if(!a && !b && !c && !d) return ;
		node e=dp[a][b][c][d];
		dfs(e.w1,b-1,e.w2,e.w3),cout<<e.val-1;
		return ;
	}
	void solve(){
		int UP;
		if(n<=5){
			UP=2040,dp[0].resize(2050),dp[1].resize(2050);
			for(int i=0;i<2050;++i){
				dp[0][i].resize(2010),dp[1][i].resize(2010);
				for(int j=0;j<2010;++j) dp[0][i][j].resize(6),dp[1][i][j].resize(6);
			}
		}else if(n<=20){
			UP=475,dp[0].resize(480),dp[1].resize(480);
			for(int i=0;i<480;++i){
				dp[0][i].resize(2010),dp[1][i].resize(2010);
				for(int j=0;j<2010;++j) dp[0][i][j].resize(21),dp[1][i][j].resize(21);
			}
		}else{
			UP=215,dp[0].resize(220),dp[1].resize(220);
			for(int i=0;i<220;++i){
				dp[0][i].resize(2010),dp[1][i].resize(2010);
				for(int j=0;j<2010;++j) dp[0][i][j].resize(51),dp[1][i][j].resize(51);
			}
		}
		int xy=0;
		for(int l=0;l<(int)s.size();++l)
			for(int r=0;r<(int)s.size();++r){
				STR p="";
				for(int i=l;i<=r;++i) p+=s[i];
				if(p<s) ++xy;
			}
		if(xy>k) {cout<<"Impossible\n";return ;}
		dp[0][0][0][0]=(node){-1,0,0,0};
		for(int i=0;i<UP;++i){
			for(int j=0;j<=n;++j)
				for(int x=0;x<=k;++x)
					for(int y=0;y<2;++y){
						if(!dp[y][i][x][j].val) continue;
						// fill 0
						int w1=min(j+1,n),w2=x+min(j+1,n-1),w3=(y|(j+1==n));
						if(w2<=k && !dp[w3][i+1][w2][w1].val)
							dp[w3][i+1][w2][w1]=(node){1,y,x,j};
						// fill 1
						w1=0,w2=x,w3=y;
						if(!dp[w3][i+1][w2][w1].val)
							dp[w3][i+1][w2][w1]=(node){2,y,x,j};
					}
			int pos=-1;
			for(int j=0;j<=n;++j)
				if(dp[1][i+1][k][j].val) {pos=j;break;}
			if(~pos) {Subtask2::dfs(1,i+1,k,pos),cout<<"\n",dp[0].clear(),dp[1].clear();return ;}
		}
		cout<<"Impossible\n";
		dp[0].clear(),dp[1].clear();
		return ;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c>=1 && c<=3) {Subtask1::solve();continue;}
		if(c>=4 && c<=6) {Subtask2::solve();continue;}
	}
	return 0;
}

/*
input1:

1 5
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

output1:

10
Impossible
0101
011100
001100

*/ 
