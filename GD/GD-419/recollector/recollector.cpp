#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
int ca,T,n,uu,vv;
vector<int> g[N];
int dep[N],sum;
int dp[N],f[N],gai[N];
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1){
			b--;
			res=(res*a)%mod;
		}
		else{
			b=b/2;
			a=(a*a)%mod;
		}
	}
	return res;
}
int calc(int fez,int fem){
	return (fez*ksm(fem,mod-2))%mod;
}
void gdep(int x,int fa){
	f[x]=fa;
	dep[x]=dep[fa]+1;
	for(int v:g[x]){
		if(v==fa){
			continue;
		}
		gdep(v,x);
	}
}

int dt(int x){
	return ksm(x,mod-2);
}

void gfs(int x,int fa){
	bool flag=0;
	int j = 0;
	for(int v:g[x]){
		if(v==fa)continue;
		flag=1;
		gfs(v,x);
		j += dp[v];
	}
	if(flag==0){//leaf
		dp[x]=1;
	}
	else{
		int nw=0;
		int dtj=dt(j); 
		for(int v:g[x]){
			if(v==fa)continue;
			nw=(nw+(((dp[v]*dtj%mod)*((dp[v]+1)))%mod))%mod;
			gai[v]=(dp[v]*dtj%mod);
//			cout << "gai["<<v<<"]="<<gai[v]<<endl;
		}
		dp[x]=nw;
	}
//	cout << "dp["<<x<<"]="<<dp[x]<<endl;
}
int solve(int x,int pp){
	if(x==1){
		return pp;
	}
	return solve(f[x],(gai[x]+pp)%mod);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> ca >> T;
	while(T --) {
		sum = 0;
		cin >> n;
		for(int i = 1; i <= n; i ++) {
			g[i].clear();
		}
		for(int i = 1; i < n; i ++){
			cin >> uu >> vv;
			g[uu].push_back(vv);
			g[vv].push_back(uu); 
		}
		gdep(1,0);
		for(int i=1;i<=n;i++){
			sum += dep[i];
		}
		sum-=n;
		gfs(1,0);
		int cnt = 0;
		for(int i=2;i<=n;i++){
			cnt += solve(i,0);
			cnt%=mod;
		}
		cout << (sum-cnt+mod)%mod << endl;
	}
	return 0;
}
/*
0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8


*/
/*
117 20
*/
