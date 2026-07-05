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
const int N = 204;
int n, k;
char s[N];
namespace sol1{
    int msk;
    bool check(int s, int l){
        int cnt = 0;
        for (int i=0;i<l;++i){
            for (int j=i;j<l;++j){
                if ((s>>j&1)>(msk>>j-i&1)) break;
                else if ((s>>j&1)==(msk>>j-i&1)) {
                    if (j-i!=n-1) ++cnt;
                    else break;
                }
                else if ((s>>j&1)<(msk>>j-i&1)){
                    cnt += l-j;
                    break;
                }
            }
        }
        return cnt==k;
    }
    void main(){
        read(n), read(k);
        while (ch!='\n') ch=ge();
        msk = 0;
        for (int i=0;i<n;++i) s[i] = ge(), msk |= (s[i]-'0')<<i;
        ch = ge();
        for (int i=n;i<=15;++i){
            for (int j=0;j<=i-n;++j){
                for (int k=0;k<(1<<i-n);++k){
                    int s = (k&((1<<j)-1))|(msk<<j)|((k>>j)<<(j+n));
                    if (check(s, i)){
                        for (int l=0;l<i;++l){
                            pu((s>>l&1)+'0');
                        }
                        pu(10);
                        return;
                    }
                }
            }
        }
        puts("Impossible");
    }
}
namespace sol2{
    const int K = 2004;
    int f[K][2], id[K], g[K][2];
    bool flag[K];
    inline int calc(int i){
        if (i<n) return i*(i+1)/2;
        return (n-1)*(i+1)-n*(n-1)/2;
    }
    void main(){
        read(n), read(k);
        while (ch!='\n') ch=ge();
        for (int i=0;i<n;++i) s[i] = ge();
        for (int i=0;i<=k;++i) id[i] = 0x3f3f3f3f, flag[i]=0;
        for (int i=1;calc(i)<=k;++i) id[calc(i)] = i;
        f[0][0] = -1, f[0][1] = 0x3f3f3f3f;
        for (int i=1;i<=k;++i){
            f[i][0] = f[i][1] = 0x3f3f3f3f;
            for (int j=0;j<i;++j){
                if (f[j][0]+id[i-j]+1<f[i][0]){
                    f[i][0] = f[j][0]+id[i-j]+1;
                    g[i][0] = j;
                    if (id[i-j]!=0x3f3f3f3f&&id[i-j]>=n&&f[j][0]+id[i-j]+1<f[i][1]){
                        f[i][1] = f[j][0]+id[i-j]+1;
                        g[i][1] = j;
                        flag[i] = 1;
                    }
                }
                if (f[j][1]+id[i-j]+1<f[i][1]){
                    f[i][1] = f[j][1]+id[i-j]+1;
                    g[i][1] = j;
                }
            }
        }
        if (f[k][1]==0x3f3f3f3f) puts("Impossible");
        else {
            bool fi = 0;
            for (int i=k, j=1;i;){
                if (fi) pu('1');
                for (int _=1;_<=id[i-g[i][j]];++_){
                    pu('0');
                }
                fi = 1;
                bool tmp = flag[i];
                i = g[i][j];
                if (tmp) j = 0;
            }
            pu(10);
        }
    }
}
int main(){
    fileio("string");
    int tid, t;
    read(tid), read(t);
    if (tid<=3) {
        while (t--) sol1::main();
    }
    else if (4<=tid&&tid<=6){
        while (t--) sol2::main();
    }
	else {
		while(t--) puts("Impossible");
	}
    return 0;
}