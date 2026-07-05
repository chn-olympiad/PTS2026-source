#include "starmap.h"

int C;

void init(int c, int t) {
	C = c;
    return;
}

const int MAXN = 2 * 1e5 + 5;
std::vector<int> ans[MAXN];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	if(C == 5 || C == 6 || C == 7){
		int path = 0;
		
		int mp[605][605];
		for(int i = 0;i < 605;i ++){
			for(int j = 0;j < 605;j ++){
				mp[i][j] = 0;
			}
		}
		for(int i = 0;i < m;i ++){
			mp[u[i]][v[i]] = 1;
			mp[v[i]][u[i]] = 1;
		}
		for(int fix = 1;fix <= n;fix ++){
			std::vector<int> s;
			s.clear();
			s.push_back(fix);
			for(int i = 1;i <= n;i ++){
				if(s.size() == 3) break;
				if(i == fix) continue;
				int cnt = 0;
				for(int j = 0;j < s.size();j ++){
					if(mp[s[j]][i] == 1){
						cnt ++;
					}
				}
				if(cnt == 0) s.push_back(i);
			}
			if(s.size() != 3) continue;
			for(int i = 0;i < 3;i ++){
				for(int j = 0;j < 3;j ++){
					if(i == j) continue;
					mp[s[i]][s[j]] = !mp[s[i]][s[j]];
				}
			}
			ans[path ++] = s;
		}
		for(int f1 = 1;f1 <= n;f1 ++){
			for(int f2 = f1;f2 <= n;f2 ++){
				std::vector<int> s;
				if(f1 == f2) continue;
				s.push_back(f1);
				s.push_back(f2);
				int cnt = 0;
				if(mp[f1][f2]) cnt ++;
				for(int i = 1;i <= n;i ++){
					if(i == f1 || i == f2) continue;
					if(s.size() == 3) break;
					int res = 0;
					for(int j = 0;j < 2;j ++){
						if(mp[s[j]][i] == 1) res ++;
					}
					if(res + cnt <= 1) s.push_back(i);
 				}
 				if(s.size() != 3) continue;
				for(int i = 0;i < 3;i ++){
					for(int j = 0;j < 3;j ++){
						if(i == j) continue;
						mp[s[i]][s[j]] = !mp[s[i]][s[j]];
					}
				}
				ans[path ++] = s;
			}
		}
		int sum = 0; 
		for(int i = 1;i <= n;i ++){
			for(int j = i;j <= n;j ++){
				if(mp[i][j]) sum ++;
			}
		}
		report(sum);
		for(int  i = 0;i < path;i ++){
			invert(ans[i]);
		}
	}
	else{
		report(n * (n - 1) / 2 - m * (k - 1));
	}
}
