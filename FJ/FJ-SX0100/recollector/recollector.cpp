#include <cstdio>
#define filename "recollector"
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
#include <vector>
std::vector<unsigned> to[5001];
unsigned c, t, n, u, v;
int main(){
	begin_proc();
	scanf("%u%u", &c, &t);
	while (t--){
		scanf("%u", &n);
		for (unsigned i = 1u; i < n; ++i){
			scanf("%u%u", &u, &v);
			to[u].push_back(v);
			to[v].push_back(u);
		}
	}
	end_proc();
}
#endif