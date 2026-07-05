#include "perm.h"
#include <vector>
std::vector<int> ans;
int fa[30001], f[30001];
void init(int, int){}
void baoli_init(int n){
	ans.resize(n);
	for (int i = 0; i < n; ++i){
		fa[i] = i;
		f[i] = n;
		ans[i] = 0;
	}
}
void baoli_fromLtoR(int n){
	for (int i = 0; i < n - 1; ++i){
		ans[i] = query(i + 1, n - 1);
		if (f[ans[i]] == n){
			f[ans[i]] = i;
			fa[ans[i]] = ans[i] + 1;
		}
		if (ans[i] == 0){
			break;
		}
	}
}
void baoli_fromRtoL(int n){
	if (*f == n){
		*f = n - 1;
		*fa = 1;
	}
	else for(int i = n; --i > *f; ){
		int j = query(0, i - 1);
		if (j > ans[i]){
			ans[i] = j;
		}
		if (f[ans[i]] == n){
			f[ans[i]] = i;
			fa[ans[i]] = ans[i] + 1;
		}
		else if(f[ans[i]] ^ i){
			while (ans[i] ^ fa[ans[i]]){
				ans[i] = fa[ans[i]] = fa[fa[ans[i]]];
			}
			f[ans[i]] = i;
			fa[ans[i]] = ans[i] + 1;
		}
		if (ans[i] == 0){
			break;
		}
	}
	for (int i = *f; i; --i){
		if (f[ans[i]] == n){
			f[ans[i]] = i;
			fa[ans[i]] = ans[i] + 1;
		}
		else if(f[ans[i]] ^ i){
			while (ans[i] ^ fa[ans[i]]){
				ans[i] = fa[ans[i]] = fa[fa[ans[i]]];
			}
			f[ans[i]] = i;
			fa[ans[i]] = ans[i] + 1;
		}
	}
}
std::vector<int> perm(int n){
	baoli_init(n);
	baoli_fromLtoR(n);
	baoli_fromRtoL(n);
	return ans;
}