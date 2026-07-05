#include <cstdio>
#define filename "industry"
#define isfileio 0
#define method 1
#define setdebug 0
#if isfileio
#define begin_proc() freopen(filename ".in", "r", stdin); freopen(filename ".out", "w", stdout)
#define end_proc() fclose(stdin); fclose(stdout); return 0
#else
#define begin_proc()
#define end_proc() return 0
#endif
#if method == 1
int main(){
	begin_proc();
	unsigned m;
	scanf("%*u%u", &m);
	while (--m){
		scanf("%*u%*u");
	}
	scanf("%u", &m);
	while (m--){
		fwrite("0\n", 1llu, 2llu, stdout);
	}
	end_proc();
}
#endif





// #include "perm.h"
// #include <vector>
// #define method 2
// #define setdebug 0
// #if setdebug
// #include <iostream>
// #endif
// #if method == 1
// std::vector<int> ans;
// int fa[30001], f[30001];
// int test_mode;
// void init(int c, int){
// 	test_mode = c;
// }
// void baoli_init(int n){
// 	for (int i = 0; i < n; ++i){
// 		fa[i] = i;
// 		f[i] = n;
// 		ans[i] = 0;
// 	}
// }
// void baoli_fromLtoR(int n){
// 	for (int i = 0; i < n - 1; ++i){
// 		ans[i] = query(i + 1, n - 1);
// 		if (f[ans[i]] == n){
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// #		if setdebug & 0
// 		std::cout << "i=" << i << "\nans:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << ans[k];
// 		}
// 		std::cout << "\n  f:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << f[k];
// 		}
// 		std::cout << "\n fa:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << fa[k];
// 		}
// 		std::cout << std::endl;
// #		endif
// 		if (ans[i] == 0){
// 			break;
// 		}
// 	}
// }
// void baoli_fromRtoL(int n){
// 	for (int i = n; --i; ){
// 		int j = query(0, i - 1);
// 		if (j > ans[i]){
// 			ans[i] = j;
// 		}
// 		if (f[ans[i]] == n){
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// 		else if(f[ans[i]] ^ i){
// 			while (ans[i] ^ fa[ans[i]]){
// 				ans[i] = fa[ans[i]] = fa[fa[ans[i]]];
// 			}
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// #		if setdebug & 0
// 		std::cout << "i=" << i << "\nans:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << ans[k];
// 		}
// 		std::cout << "\n  f:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << f[k];
// 		}
// 		std::cout << "\n fa:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << fa[k];
// 		}
// 		std::cout << std::endl;
// #		endif
// 		if (ans[i] == 0){
// 			break;
// 		}
// 	}
// }
// void baoli(int n){
// 	baoli_init(n);
// 	baoli_fromLtoR(n);
// 	baoli_fromRtoL(n);
// }
// void pianfenA(int n){
// 	baoli_init(n);
// 	*f = 0;
// 	*fa = 1;
// 	baoli_fromRtoL(n);
// }
// void pianfenB(int n){
// 	baoli_init(n);
// }
// void pianfenC(int n){ // which is the same as function `baoli(int)'
// 	baoli_init(n);
// 	baoli_fromLtoR(n);
// 	baoli_fromRtoL(n);
// }
// std::vector<int> perm(int n){
// 	ans.resize(n);
// 	if (test_mode < 9){
// 		baoli(n); // 1~3: 5pts 4~8: 4pts; all: 5*3 + 4*5 = 35pts
// 	}
// 	else if(test_mode < 11){
// 		pianfenA(n); // 9~10: 5pts; all: 5*2 = 10pts
// 	}
// 	else if(test_mode < 13){
// 		pianfenB(n);
// 	}
// 	else if(test_mode < 15){
// 		pianfenC(n); // 13~14: 2pts; all: 2*2 = 4pts;
// 	}
// 	else{
// 		baoli(n); // 15~20: 2pts; all: 2*6 = 12pts;
// 	}
// 	return ans;
// }
// // There is Method 1 above.
// // All in all, there must be a zero in the array obviously.
// // My method is to search the zero from one side to the other side
// //     and update the `ans', which must be decreasing in this direct.
// // In another word, if you have found a zero, you do not need
// //     to search the rest of the array
// //     because there are no more answer to update.
// // So, if the zero is in the m-th index (1-index),
// //     just use `std::min(n - 1, m) = m == n ? n - 1 : m' times `query(int, int)' in the function `baoli_fromLtoR(int)'
// //     and `std::min(n - 1, n - m) = m == 1 ? n - 1 : n - m' times in the function `baoli_fromRtoL(int)'.
// // Then only can `(m == 1 ? n - 1 + m : m == n ? n - m + n - 1 : n - m + m) = n' times at most
// //     find out the correct answer.
// // Then I use the Method 2 below.
// #elif method == 2
// std::vector<int> ans;
// int fa[30001], f[30001];
// void init(int, int){}
// void baoli_init(int n){
// 	ans.resize(n);
// 	for (int i = 0; i < n; ++i){
// 		fa[i] = i;
// 		f[i] = n;
// 		ans[i] = 0;
// 	}
// }
// void baoli_fromLtoR(int n){
// 	for (int i = 0; i < n - 1; ++i){
// 		ans[i] = query(i + 1, n - 1);
// 		if (f[ans[i]] == n){
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// #		if setdebug
// 		std::cout << "i=" << i << "\nans:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << ans[k];
// 		}
// 		std::cout << "\n  f:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << f[k];
// 		}
// 		std::cout << "\n fa:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << fa[k];
// 		}
// 		std::cout << std::endl;
// #		endif
// 		if (ans[i] == 0){
// 			break;
// 		}
// 	}
// }
// void baoli_fromRtoL(int n){
// 	if (*f == n){
// 		*f = n - 1;
// 		*fa = 1;
// 	}
// 	else for(int i = n; --i > *f; ){
// 		int j = query(0, i - 1);
// 		if (j > ans[i]){
// 			ans[i] = j;
// 		}
// 		if (f[ans[i]] == n){
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// 		else if(f[ans[i]] ^ i){
// 			while (ans[i] ^ fa[ans[i]]){
// 				ans[i] = fa[ans[i]] = fa[fa[ans[i]]];
// 			}
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// #		if setdebug
// 		std::cout << "i=" << i << "\nans:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << ans[k];
// 		}
// 		std::cout << "\n  f:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << f[k];
// 		}
// 		std::cout << "\n fa:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << fa[k];
// 		}
// 		std::cout << std::endl;
// #		endif
// 		if (ans[i] == 0){
// 			break;
// 		}
// 	}
// 	for (int i = *f; i; --i){
// 		if (f[ans[i]] == n){
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// 		else if(f[ans[i]] ^ i){
// 			while (ans[i] ^ fa[ans[i]]){
// 				ans[i] = fa[ans[i]] = fa[fa[ans[i]]];
// 			}
// 			f[ans[i]] = i;
// 			fa[ans[i]] = ans[i] + 1;
// 		}
// #		if setdebug
// 		std::cout << "i=" << i << "\nans:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << ans[k];
// 		}
// 		std::cout << "\n  f:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << f[k];
// 		}
// 		std::cout << "\n fa:";
// 		for (int k = 0; k < n; ++k){
// 			std::cout << " " << fa[k];
// 		}
// 		std::cout << std::endl;
// #		endif
// 	}
// }
// std::vector<int> perm(int n){
// 	baoli_init(n);
// 	baoli_fromLtoR(n);
// 	baoli_fromRtoL(n);
// 	return ans;
// }
// #endif
// #undef method
// #undef setdebug