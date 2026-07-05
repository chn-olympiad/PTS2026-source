#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 -o ${0%.*} $* && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
using namespace std;
#define deb(a...) [&](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)
const int maxn=800;

int n,m;

int a[maxn],b[maxn],ca[maxn];

void sol_brute(){
	cin>>n>>m;
	for(int i=1;i<=n;++i){
		cin>>a[i];
	}
	for(int i=1;i<=m;++i)cin>>b[i];
	for(int S=0;S<(1<<(n-m));++S){
		int hd=n,tl=n+n-1;
		for(int i=1;i<=n;++i)ca[i+hd-1]=a[i];
		for(int i=0;i<n-m;++i){
			if(S>>i&1)ca[++tl]=ca[hd]^ca[hd+1],hd+=2;
			else ca[--hd]=ca[tl]^ca[tl-1],tl-=2;
		}
		bool ok=1;
		for(int i=1;i<=m;++i)ok&=ca[i+hd-1]==b[i];
		if(ok){
			cout<<"Yes\n";
			for(int i=0;i<n-m;++i)cout<<((S>>i&1)?'1':'2')<<' ';
			cout<<"\n";
			return;
		}
	}cout<<"No\n";
}

unordered_map<bitset<250>,bool> ok[251];

// int m2ok[250][250][250];

bool chkok(int n,bitset<250> S){
	// int n=S.size();
	if(n==2)return (S[0]==0)&&(S[1]==1);
	if(ok[n].count(S))return ok[n][S];
	if(S[0]==S[1]){
		bitset<250> nS=S>>2;
		nS[n-2]=S[0];

		if(chkok(n-1,nS))return ok[n][S]=1;
	}
	if(S[n-1]==S[n-2]){
		bitset<250> nS=S<<1;
		nS[n-1]=nS[n]=0;
		nS[0]=S[n-1];
		// bitset<250> nS=S[n-1]+S.substr(0,n-2);
		if(chkok(n-1,nS))return ok[n][S]=1;
	}return ok[n][S]=0;
}

// int dfs(int n,int l,int r){
// 	l=(l-1+n)%n+1;
// 	r=(r-1+n)%n+1;

// 	if(m2ok[n][l][r]!=-1)return m2ok[n][l][r];

// 	if(n==2){
// 		if(l==2&&r==2)return 1;
// 		return 0;
// 	}

// 	//pop front
// 	m2ok[n][l][r]=0;
// 	if((l<=r&&3<=l)||(l==1&&2<=r)||(l>=r && r>=2)){
// 		m2ok[n][l][r]|=dfs(n-1,(l-2 +n-1)%n+1,(r-2 +n-1)%n+1);
// 		// l-=2,r-=2
// 	}
// 	if((l<=r&&r<=n-2)||(r==n&&l<=n-1)||(l>=r&&l<=n-1)){
// 		m2ok[n][l][r]|=dfs(n-1,(l+1 +n-1)%n+1,(r+1 +n-1)%n+1);
// 	}
// 	return m2ok[n][l][r];
// }

string try_gen(int n,bitset<250> S){
	// deb(n,l,r);
	// l=(l-1+n)%n+1;
	// r=(r-1+n)%n+1;
	// if(n==2)return"";

	// if((l<=r&&3<=l)||(l==1&&2<=r)||(l>=r && r>=2)){
	// 	if(dfs(n-1,(l-2 +n-1)%n+1,(r-2 +n-1)%n+1)){
	// 		return"1"+try_gen(n-1,(l-2 +n-1)%n+1,(r-2 +n-1)%n+1);
	// 	}
	// 	// l-=2,r-=2
	// }
	// if((l<=r&&r<=n-2)||(r==n&&l<=n-1)||(l>=r&&l<=n-1)){
	// 	if(dfs(n-1,(l+1 +n-1)%n+1,(r+1 +n-1)%n+1)){
	// 		return"2"+try_gen(n-1,(l+1 +n-1)%n+1,(r+1 +n-1)%n+1);
	// 	}
	// }

	// assert(0);
	// int n=S.size();
	if(n==2)return"";
	if(S[0]==S[1]){
		bitset<250> nS=S>>2;
		nS[n-2]=S[0];
		// string nS=S.substr(2)+S[0];
		if(chkok(n-1,nS))return'1'+try_gen(n-1,nS);
	}
	if(S[n-1]==S[n-2]){
		bitset<250> nS=S<<1;
		nS[n-1]=nS[n]=0;
		nS[0]=S[n-1];
		// string nS=S[n-1]+S.substr(0,n-2);
		if(chkok(n-1,nS))return'2'+try_gen(n-1,nS);
	}
	assert(0);
}

void sol_m2(){

	cin>>n>>m;int xo=0;
	for(int i=1;i<=n;++i){
		cin>>a[i];xo^=a[i];
	}
	for(int i=1;i<=m;++i)cin>>b[i],xo^=b[i];
	if(xo){
		cout<<"No\n";return;
	}
	if(m==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;++i)cout<<"1 ";
			cout<<'\n';
			return;
	}
	for(int l=1;l<=n;++l)for(int r=1;r<=n;++r){
		bitset<250> pos;
		
		int xa=0;

		if(l<=r){
			for(int i=l;i<=r;++i)pos[i-1]=1,xa^=a[i];
		}else{
			for(int i=l;i<=n;++i)pos[i-1]=1,xa^=a[i];
			for(int i=1;i<=r;++i)pos[i-1]=1,xa^=a[i];
		}

		if(xa==b[2] && chkok(n,pos)){
			string s=try_gen(n,pos);
			// if(!s.empty()){
				cout<<"Yes\n";
				for(char c:s)cout<<c<<' ';
				cout<<'\n';
				return;
			// }
		}
	}cout<<"No\n";
}

void sol_B(){
	int xo=0;
	cin>>n>>m;
	for(int i=1;i<=n;++i){
		cin>>a[i],xo^=a[i];
	}
	for(int i=1;i<=m;++i)cin>>b[i],xo^=b[i];
	if(xo){
		cout<<"No\n";return;
	}



	int hd=n,tl=n+n-1;
	for(int i=1;i<=n;++i)ca[i+hd-1]=a[i];
	string res="";
	for(int S=0;S<=n-m;++S){
		if(ca[hd]%2==0 && ca[hd+1]%2==0){
			res+='1';
			ca[++tl]=ca[hd]^ca[hd+1],hd+=2;

			// if(S>>i&1)
		}else{
			res+='2';
			ca[--hd]=ca[tl]^ca[tl-1],tl-=2;
		}
	}

		bool ok=1;
		for(int i=1;i<=m;++i)ok&=ca[i+hd-1]==b[i];
		if(ok){
			cout<<"Yes\n";
			for(int i=0;i<n-m;++i)cout<<res[i]<<' ';
			cout<<"\n";
			return;
		}
	cout<<"No\n";
}

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int cas,T;cin>>cas>>T;
	if(cas<=2){
		while(T--)sol_brute();
		exit(0);
	}
	if(cas<=6){
		// memset(m2ok,-1,sizeof m2ok);
		while(T--)sol_m2();
		exit(0);
	}
	// if(cas<=11){
	// 	while(T--)sol_B();
	// 	exit(0);
	// }
}