

#include <cstdio>
#include <vector>

using namespace std;

int C, T;
int N, M;
int A[259], B[259];
int sa, sb;
vector<int> ta;
bool f;
bool ans;

int main () {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &C, &T);
    while (T--) {
        scanf("%d%d", &N, &M);
        sa = 0, sb = 0;
        for (int i = 1; i <= N; i++) scanf("%d", &A[i]), sa ^= A[i];
        for (int i = 1; i <= M; i++) scanf("%d", &B[i]), sb ^= B[i];
        if (sa != sb) {puts("No"); continue;}
        if (M == 1) {
            if (sa != sb) puts("No");
            else {
                puts("Yes");
                for (int i = 1; i <= N - M; i++) printf("1 ");
                puts("");
            }
        }
        else if (N - M <= 20) {
            ans = 0;
            for (int i = 0; i < (1 << (N - M)); i++) {
                ta.clear();
                for (int j = 0; j < N; j++) ta.push_back(A[j + 1]);
                for (int j = 0; j < N - M; j++) {
                    if (!((i >> j) & 1)) ta.push_back(ta[0] ^ ta[1]), ta.erase(ta.begin()), ta.erase(ta.begin());
                    else ta.insert(ta.begin(), ta.back() ^ ta[ta.size() - 2]), ta.pop_back(), ta.pop_back();
                }
                f = 1;
                for (int j = 0; j < M; j++)
                    if (ta[j] != B[j + 1]) {f = 0; break;}
                if (f) {
                    ans = 1;
                    puts("Yes");
                    for (int j = 0; j < (N - M); j++) printf("%d ", ((i >> j) & 1) + 1);
                    puts("");
                    break;
                }
            }
            if (!ans) puts("No");
        }
        else puts("Yes");
    }
    return 0;
}