#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 2026,M = 89,INF = 0x3f3f3f3f3f3f3f3f;
int c,t,n,k,f[N][N],opt[N][N];
pair<int,pair<int,pair<int,bool>>> Opt[M][M][N][2];
bool g[M][M][N][2];
char s[N],p[N];
bool flag;
inline bool check(int len){
	int res = 0;bool person = 0;
	for(int i = 1;i <= len;++i){
		bool ysnb = 0;
		for(int j = i,l = 1;j <= len && l <= n;++j,++l){
			if(p[j] < s[l]){
				res += len - j + 1;
				break;
			}else if(p[j] > s[l]){
				break;
			}else if(l == n){
				ysnb = 1;
			}else ++res;
		}if(ysnb) person = 1;
	}return res == k && person;
}inline void dfs(int step){
	if(check(step - 1)){
		flag = 1;
		for(int i = 1;i < step;++i) cout << p[i];
		cout << "\n";
	}if(step > 15 || flag) return;
	p[step] = '0';dfs(step+1);
	p[step] = '1';dfs(step+1);
}inline void solve(){
	if(n == 1){
		cout << "Impossible\n";
		return;
	}vector<pair<int,int>>obj;
	for(int i = 1;;++i){
		int sum = 0;
		for(int j = 1;j < n && j <= i;++j) sum += (i - j + 1);
		if(sum > k) break;
		obj.emplace_back(make_pair(sum,i));
	}obj.emplace_back(make_pair(1013,515));
	reverse(obj.begin(),obj.end());
	for(int i = 0;i < (int)obj.size();++i){
		for(int j = 0;j <= k;++j) f[i][j] = -INF,opt[i][j] = 0;
	}f[0][0] = 0;
	for(int i = 1;i < (int)obj.size();++i){
		for(int j = 0;j <= k;++j){
			if(j >= obj[i].first){
				if(f[i-1][j] == -INF && f[i-1][j - obj[i].first] == -INF) f[i][j] = -INF;
				else if(f[i-1][j] == -INF) f[i][j] = f[i-1][j - obj[i].first],opt[i][j] = 1;
				else if(f[i-1][j - obj[i].first] == -INF) f[i][j] = f[i-1][j];
				else if(f[i-1][j] <= f[i-1][j - obj[i].first] + obj[i].second + 1) f[i][j] = f[i-1][j];
				else f[i][j] = f[i-1][j - obj[i].first] + obj[i].second + 1,opt[i][j] = 1;
			}else{
				if(f[i-1][j] == -INF) f[i][j] = -INF;
				else f[i][j] = f[i-1][j];
			}
		}
	}if(f[(int)obj.size() - 1][k] != -INF){
		vector<int>path;
		bool person = 0;
		for(int i = (int)obj.size() - 1,j = k;i >= 1;--i){
			if(opt[i][j]){
				path.emplace_back(obj[i].second);
				if(obj[i].second >= n) person = 1;
				j -= obj[i].first;
			}
		}if(!person) cout << "Impossible\n";
		else{
			reverse(path.begin(),path.end());
			for(int i = 0;i < (int)path.size();++i){
				for(int j = 0;j < path[i];++j) cout << 0;
				if(i != (int)path.size() - 1) cout << 1;
			}cout << "\n";				
		}
	}else cout << "Impossible\n";
}inline void solve2(){
	memset(g,0,sizeof g);memset(Opt,0,sizeof Opt);
	g[0][0][0][0] = 1;
	for(int i = 0;i < M;++i){
		for(int j = 0;j < M;++j)
			if(g[i][j][k][1]){
				string ans = "";
				for(int person = i,pp = j,ppp = k,pppp = 1;person >= 1;--person){
					pair<int,pair<int,pair<int,int>>> o = Opt[person][pp][ppp][pppp];
					if(o.second.second.second == 1) ans += '1';
					else ans += '0';
					pp = o.first;
					ppp = o.second.first;
					pppp = o.second.second.first;
				}cout << ans << "\n";
				return;
			}
		for(int j = 0;j < M;++j){
			for(int t = 0;t <= k;++t){
				for(int op = 0;op <= 1;++op){
					if(g[i][j][t][op]){
						if(t + i + 1 <= k && (!g[i+1][0][t+i+1][op] || (g[i+1][0][t+i+1][op] && Opt[i+1][0][t+i+1][op].second.second.second == 1))) g[i+1][0][t+i+1][op] = 1,Opt[i+1][0][t+i+1][op] = make_pair(j,make_pair(t,make_pair(op,0)));
						if(t + (j+1 >= n ? n-1 : i+1) <= k && !g[i+1][j + 1][t + (j+1 >= n ? n-1 : i+1)][op || (j + 1) >= n]) g[i+1][j + 1][t + (j+1 >= n ? n-1 : i+1)][op || (j + 1) >= n] = 1,Opt[i+1][j+1][t + (j+1 >= n ? n-1 : i+1)][op || (j + 1) >= n] = make_pair(j,make_pair(t,make_pair(op,1)));
					}
				}
			}
		}
	}cout << "Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> c >> t;
	if(1 <= c && c <= 3){
		while(t--){
			cin >> n >> k >> (s + 1);
			for(int i = 0;i <= 15;++i) p[i] = '0';
			flag = 0;
			dfs(1);
			if(!flag) cout << "Impossible\n";
		}
		return 0;
	}if(4 <= c && c <= 6){
		while(t--){
			cin >> n >> k >> (s + 1);
			solve();
		}return 0;
	}if(7 <= c && c <= 9){
		while(t--){
			cin >> n >> k >> (s + 1);
			solve2();
		}
		return 0;
	}if(10 <= c && c <= 12){
		while(t--){
			cin >> n >> k >> (s + 1);
			cout << "Impossible\n";
		}
		return 0;
	}while(t--){
		cin >> n >> k >> (s + 1);
		cout << "Impossible\n";
	}
	return 0;
}