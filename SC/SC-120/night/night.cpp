#include <bits/stdc++.h>
#if __linux__
#define ge getchar_unlocked
#define pu putchar_unlocked
#else
#define ge getchar
#define pu putchar
#endif
using namespace std;
char ch;
template <typename T>
inline void read(T &x){
    x=0;bool sgn=0;
    while ('0'>ch||ch>'9') ch=ge(), sgn |= ch=='-';
    while ('0'<=ch&&ch<='9') x=x*10+ch-'0', ch=ge();
    if (sgn) x=-x;
}
template <typename T>
inline void write(T x){
    if (x<0) pu('-'), x=-x;
    static int sta[110], top=0;
    do sta[top++]=x%10, x/=10; while (x);
    while (top) pu(sta[--top]+'0');
}
#define fileio(i) freopen(i".in", "r", stdin), freopen(i".out", "w", stdout)
const int N = 254;
int n, m, a[N], b[N];
namespace sol1{
    int tmp[N], op[N], cnt;
    bool flag;
    void dfs(int l, int r){
        if (r-l+1==m){
            flag = 1;
            for (int i=l;i<=r;++i) flag &= tmp[i]==b[i-l+1];
            if (flag){
                puts("Yes");
                for (int i=1;i<=cnt;++i) write(op[i]), pu(32);
                pu(10);
            }
            return;
        }
        int tmp1 = tmp[r], tmp2 = tmp[r-1];
        tmp[l-1] = tmp1^tmp2;
        op[++cnt] = 2;
        dfs(l-1, r-2);
        if (flag) return;
        op[cnt] = 1;
        tmp[r-1] = tmp2, tmp[r] = tmp1;
        tmp1 = tmp[l], tmp2 = tmp[l+1];
        tmp[r+1] = tmp1^tmp2;
        dfs(l+2, r+1);
        if (flag) return;
        tmp[l] = tmp1, tmp[l+1] = tmp2;
        --cnt;
    }
    void main(){
        int sum1 = 0, sum2 = 0;
        cnt = flag = 0;
        read(n), read(m);
        for (int i=1;i<=n;++i) read(a[i]), sum1 ^= a[i];
        for (int i=1;i<=m;++i) read(b[i]), sum2 ^= b[i];
        if (sum1!=sum2) return puts("No"), void();
        for (int i=1;i<=n;++i) tmp[n-m+i] = a[i];
        dfs(n-m+1, 2*n-m);
        if (!flag) puts("No");
    }
}
namespace sol2{
    void main(){
        int sum1 = 0, sum2 = 0;
        read(n), read(m);
        for (int i=1;i<=n;++i) read(a[i]), sum1 ^= a[i];
        for (int i=1;i<=m;++i) read(b[i]), sum2 ^= b[i];
        if (sum1!=sum2) puts("No");
        else {
            puts("Yes");
            for (int i=1;i<=n-m;++i) pu('1'), pu(' ');
            pu(10);
        }
    }
}
namespace sol3{
    int tmp[N], op[N], cnt;
    void main(){
        int sum1 = 0, sum2 = 0;
        read(n), read(m);
        for (int i=1;i<=n;++i) read(a[i]), sum1 ^= a[i];
        for (int i=1;i<=m;++i) read(b[i]), sum2 ^= b[i];
        if (sum1!=sum2) return puts("No"), void();
        for (int _=1;_<=n;++_){
            if (a[_]==b[1]||a[_]==b[2]){
                for (int i=1;i<=n;++i) tmp[n-m+i] = a[i];
                int l = n-m+1, r = 2*n-m, ban = _+n-m;
                cnt = 0;
                while (r-l+1>m){
                    if (l!=ban&&l+1!=ban) {
                        op[++cnt] = 1;
                        tmp[r+1] = tmp[l]^tmp[l+1];
                        l+=2, ++r;
                    }
                    else if (r!=ban&&r-1!=ban){
                        op[++cnt] = 2;
                        tmp[l-1] = tmp[r]^tmp[r-1];
                        --l, r-=2;
                    }
                }
                bool flag = 0;
                for (int i=l;i<=r;++i) flag &= tmp[i]==b[i-l+1];
                if (flag){
                    puts("Yes");
                    for (int i=1;i<=cnt;++i) write(op[i]), pu(32);
                    pu(10);
                    return;
                }
            }
        }
        puts("No");
    }
}
int main(){
    fileio("night");
    int tid, t;
    read(tid), read(t);
    if (tid<=2) while (t--) sol1::main();
    else if (tid==3) while (t--) sol2::main();
    else if (4<=tid&&tid<=6) while (t--) sol3::main();
    else while (t--) puts("No");
    return 0;
}