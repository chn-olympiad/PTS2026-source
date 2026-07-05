#include <bits/stdc++.h>
using namespace std;
typedef long long LL;

constexpr int N = 255;

int read(){
	int x = 0, f = 1; char c = getchar_unlocked();
	while(c < '0' || c > '9'){if(c == '-') f = -1; c = getchar_unlocked();}
	while(c >= '0' && c <= '9'){x = (x << 1) + (x << 3) + (c ^ 48); c = getchar_unlocked();}
	return x * f;
}

int C, T, n, m, a[N], b[N];

namespace sub1{
    deque<int> q;
    void Clean(){
        q = deque<int>();
        for(int i = 1; i <= n; i++) a[i] = 0;
        for(int i = 1; i <= m; i++) b[i] = 0;
        n = m = 0;
    }
    void _main(){
        n = read(), m = read();
        for(int i = 1; i <= n; i++) a[i] = read();
        for(int i = 1; i <= m; i++) b[i] = read();
        const int len = n - m;
        bool fl = 0;
        for(int i = 0; i < (1 << len); i++){
        	bool flag = 1;
            q = deque<int>();
            for(int j = 1; j <= n; j++)
                q.push_back(a[j]);
            for(int j = 1; j <= len; j++){
                if((i >> j - 1) & 1){
                    const int x = q.front(); q.pop_front();
                    const int y = q.front(); q.pop_front();
                    q.push_back(x ^ y);
                }
                else{
                    const int x = q.back(); q.pop_back();
                    const int y = q.back(); q.pop_back();
                    q.push_front(x ^ y);
                }
            }
            for(int j = m; j; j--){
            	const int x = q.back(); q.pop_back();
            	if(b[j] != x){
            		flag = 0;
            		break;
				}
			}
			if(flag){
	            fl = 1;
	            puts("Yes");
	            for(int j = 1; j <= len; j++)
	                printf("%d ", ((i >> j - 1) & 1)? 1: 2);
	            puts("");
	            break;
			}
        }
        if(!fl) puts("No");
        Clean();
    }
}

int main(){
	freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    C = read(), T = read();
    while(T--){
        if(C <= 2) sub1::_main();
        else puts("No");
    }
	return 0;
}