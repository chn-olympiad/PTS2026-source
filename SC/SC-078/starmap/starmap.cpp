#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int MAXN = 550;
int tn , tk , tp;
int idcnt;
__int128 sta;
map <pair <int , int> , int> id;
map <__int128 , vector <vector <int>>> dp; //dp[sta]表示走到sta这个状态最少需要的操作次数对应的操作
bool vis[MAXN][MAXN];
int deg[MAXN];
int setval(__int128 x , int pos , int op){ //pos已经减过1
	if(op){
		x |= __int128(1) << pos;
		return x;
	}
	else{
		__int128 mask = (__int128(1) << pos) - 1;
		mask &= x;
		x >>= pos;
		x -= (x & 1);
		x <<= pos;
		x |= mask;
		return x;
	}
}
int popcnt(__int128 x){
	int res = 0;
	for(int i = 0 ; i < 120 ; i++) res += (x >> i) & 1;
	return res;
}
void dfs(__int128 now , vector <vector <int>> res , int k , int nowcnt){
	// cout << (long long)now << ' ' << res.size() << ' ' << k << ' ' << nowcnt << '\n';
	// for(auto i : res){
	// 	for(int j : i) cout << j << ' ';
	// 	cout << '\n';
	// }
	if(dp.count(now) && dp[now].size() < res.size()) return;
	dp[now] = res;
	if(k == tn + 1) return;
	vector <int> ktmp;
	vector <vector <int>> tmp;
	tmp.clear() , ktmp.clear();
	ktmp.resize(tk - 1);

	auto getvec = [&](int nowid , int lst , int lim , auto &&self) -> void { //给出有tk-1个元素的，所有数都小于lim的上升vector
		if(nowid == tk){
			tmp.push_back(ktmp);
			return;
		}
		if(tk - nowid + lst >= lim) return;
		for(int i = lst + 1 ; i < lim ; i++){
			ktmp[nowid - 1] = i;
			self(nowid + 1 , i , lim , self);
		}
		return;
	};
	dfs(now , res , k + 1 , 0);
	if(nowcnt < k - tk + 1){
		getvec(1 , 0 , k , getvec);
		for(auto i : tmp){
			__int128 newsta = now;
			vector <int> nowvec = i;
			vector <vector <int>> newvec = res;
			nowvec.push_back(k);
			newvec.push_back(nowvec);
			for(int t1 : nowvec){
				for(int t2 : nowvec){
					if(t1 < t2){
						newsta = setval(newsta , id[{t1 , t2}] - 1 , ((now >> (id[{t1 , t2}] - 1)) & 1) ^ 1);
					}
				}
			}

			// cout << tk << ' ' << k << ' ' << 1111111111 << '\n';
			// for(int i : nowvec) cout << i << ' ';
			// cout << '\n';
			// cout << bitset<6>(now) << ' ' << bitset<6>(newsta) << '\n';
			dfs(newsta , newvec , k , nowcnt + 1); 
		}
	}
	return;
}
void init(int c , int t){
	return;
}
void starmap(int n , int m , int k , int p , vector <int> u , vector <int> v){
	if(n <= 8){
		tn = n , tk = k , tp = p;
		id.clear() , sta = 0 , dp.clear();
		for(int i = 1 ; i <= n ; i++){
			for(int j = i + 1 ; j <= n ; j++){
				idcnt++;
				id[{i , j}] = idcnt;
				sta = setval(sta , idcnt - 1 , 0);
			}
		}
		for(int i = 0 ; i < m ; i++) sta = setval(sta , id[{min(u[i] , v[i]) , max(u[i] , v[i])}] - 1 , 1);
		dp[sta] = {};
		dfs(sta , {} , k , 0);

		pair <int , __int128> ans;
		ans.first = popcnt(sta) , ans.second = sta;
		for(auto i : dp){
			// cout << bitset <6>(i.first) << ' ' << i.second.size() << '\n';
			if(ans.first < popcnt(i.first)) ans = {popcnt(i.first) , i.first};
			else if(ans.first == popcnt(i.first) && dp[ans.second].size() > i.second.size()) ans.second = i.first;
		}
		report(ans.first);
		for(auto i : dp[ans.second]){
			invert(i);
			// for(int j : i) cout << j << ' ';
			// cout << '\n';
		}
		return;
	}
	if(k == 3){
		for(int i = 1 ; i <= n ; i++) deg[i] = 0;
		for(int i = 1 ; i <= n ; i++) for(int j = 1 ; j <= n ; j++) vis[i][j] = 1;
		for(int i = 0 ; i < m ; i++) vis[u[i]][v[i]] = vis[v[i]][u[i]] = 0;
		for(int i = 1 ; i <= n ; i++){
			for(int j = i + 1 ; j <= n ; j++) if(vis[i][j]) deg[i]++ , deg[j]++;
		}
		int tmpcnt = 0;
		for(int i = 1 ; i <= n ; i++) if(deg[i] & 1) tmpcnt++;
		report((n * (n - 1) - tmpcnt) / 2);
		while(true){
			int nowpos = -1;
			for(int i = 1 ; i <= n ; i++){
				if(deg[i] >= 2){
					nowpos = i;
					break;
				}
			}
			if(nowpos == -1) break;
			bool flag = 0;
			for(int i = 1 ; i <= n ; i++){
				if(vis[nowpos][i] && i != nowpos){
					for(int j = 1 ; j <= n ; j++){
						if(vis[nowpos][j] && j != i && j != nowpos){
							vis[nowpos][i] = 0 , vis[i][nowpos] = 0;
							deg[nowpos]-- , deg[i]--;
							vis[nowpos][j] = 0 , vis[j][nowpos] = 0;
							deg[nowpos]-- , deg[j]--;
							if(vis[i][j]){
								vis[i][j] = vis[j][i] = 0;
								deg[i]-- , deg[j]--;
							}
							else{
								vis[i][j] = vis[j][i] = 1;
								deg[i]++ , deg[j]++;
							}
							flag = 1;
							vector <int> tmp(tk);
							tmp.push_back(nowpos) , tmp.push_back(i) , tmp.push_back(j);
							invert(tmp);
						}
						if(flag) break;
					}
				}
				if(flag) break;
			}
		}
	}
	return;
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
./starmap < starmap1.in
*/