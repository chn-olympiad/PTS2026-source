#include <bits/stdc++.h>
#define int long long
#define FAST ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz
10 10
2
1 2

873482579
24221162
533965767
160335375
832211714

--------------------------------
Process exited after 0.6947 seconds with return value 0
请按任意键继续. . .

9.43
*/
int n;
vector<int> v[5010];
int top[5010];
int f[5010][5010];
int g[5010],G[5010],O[5010];
int sz[5010],dpt[5010],R[5010];
//dpt 最深的，sz 神秘变量，R 字数大小 
const int p = 998244353;
int mny[5010];
/*
*/
int fpm(int a,int b){
	int res = 1;
	while(b){
		if(b&1) res = (res*a)%p;
		a = (a*a)%p;
		b >>= 1;
	}
	return res;
}
int final;
int Y;

void dfs(int d,int fa,int zz){
	final = (final+zz)%p;
	dpt[d] = 0;
	sz[d] = 0;
	R[d] = 1;
	
	int son = 0;
	for (auto i : v[d]){
		if(i!=fa){
			dfs(i,d,zz+1);
			++son;
			R[d] += R[i];
		}
	}
	
	memset(g,0,sizeof(g));
	g[0] = 1;
	
	for (auto i : v[d]){
		if(i!=fa){
			memset(G,0,sizeof(G));
			for (int A=0;A<=sz[d];A++) for (int B=0;B<=dpt[i];B++) G[A+B] = (G[A+B]+g[A]*f[i][B])%p;
			sz[d] += dpt[i];
			for (int i=0;i<=sz[d];i++) g[i] = G[i];
			dpt[d] = max(dpt[d],dpt[i]);
		}
	}
	++dpt[d];
	
	if(son==0){
		f[d][1] = 1;
	}
	else{
		for (auto i : v[d]){
			if(i!=fa){
				for (int j=0;j<=sz[d];j++) G[j] = g[j];
				//g / f[i](sz[i])
//				cout << dpt[i] << " " << sz[d] << "^\n";
				memset(O,0,sizeof(O));
				int Z = fpm(f[i][dpt[i]],p-2)%p;
//				assert(f[i][dpt[i]]);
				
				for (int j=sz[d];j>=dpt[i];j--){
					int A = G[j]*Z%p;
					O[j-dpt[i]] = A;
					for (int k=j;k>=j-dpt[i];k--) G[k] = (G[k]-A*f[i][dpt[i]-(j-k)]%p+p)%p;
				}
				
				//G[k] 就是总长为 k 的方案数
				for (int my=1;my<=dpt[i];my++){
					for (int j=0;j<=sz[d]-dpt[i];j++){
						int hv = f[i][my]*my%p*mny[j+my]%p*O[j]%p;
						f[d][my+1] = (f[d][my+1]+hv)%p;
						//f[i][my]*my%p*fpm(j,p-2)%p*G[j-my] 这么大的概率作为重边
//						cout << hv << "*\n";
//						cout << j << "**\n";
//						cout << f[i][my] << " " << my << " " << O[j-my] << "\n";
						final = (final-R[i]*hv%p+p)%p;
					}
				} 
			}
		}
	}
}

void solve(){
	cin >> n;
	for (int i=1;i<=n;i++) v[i].clear();
	mny[1] = 1;
	for (int i=2;i<=n;i++) mny[i] = (mny[p%i]*(p-p/i))%p;
	final = 0;
	for (int i=0;i<=n+1;i++){
		for (int j=0;j<=n+1;j++){
			f[i][j] = 0;
			g[i] = 0;
		}
	}
	for (int i=1;i<=n-1;i++){
		int x,y;
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1,0,0);
	cout << final << "\n";
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	FAST;
	int c,t;
	cin >> c >> t;
	while(t--) solve();
	return 0;
}

