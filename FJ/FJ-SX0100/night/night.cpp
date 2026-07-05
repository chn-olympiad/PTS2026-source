#include <cstdio>
#define filename "night"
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
unsigned a[251], b[251], c, t, n, m;
int main(){
	begin_proc();
	scanf("%u%u", &c, &t);
	while (t--){
		scanf("%u%u", &n, &m);
		for (unsigned i = 0u; i < n; ++i){
			scanf("%u", a + i);
		}
		for (unsigned i = 0u; i < m; ++i){
			scanf("%u", b + i);
		}
	}
	end_proc();
}
#endif