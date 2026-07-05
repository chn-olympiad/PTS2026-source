#include<bits/stdc++.h>
using namespace std;
#define N 1000100
#define M 1000100
int n,m,c,t;
int a[N],b[M];
inline int read(){
    int x = 0;
    char c = getchar();
    while('0'>c||'9'<c){
        c = getchar();
    }
    while('0'<=c&&c<='9'){
        x = x*10+c-'0';
        c = getchar();
    }
    return x;
}

inline void no(){
    putchar('N');
    putchar('o');
    putchar('\n');
}
inline void yes(){
    putchar('Y');
    putchar('e');
    putchar('s');
    putchar('\n');
}

deque<int> dq;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c = read();
    t = read();
    while(t--){
        n = read();
        m = read();
        for(int i = 1;i <= n;i++) a[i] = read();
        for(int i = 1;i <= m;i++) b[i] = read();
        if(m==1){
            int s = 0;
            for(int i = 1;i <= n;i++) s ^= a[i];
            if(s!=b[1]) no();
            else{
                yes();
                for(int i = 1;i < n;i++){
                    putchar('1');
                    putchar(' ');
                }
                putchar('\n');
            }
            continue;
        }
        bool possible = 1;
        for(int s = 0;s < (1<<(n-m));s++){
            dq.clear();
            for(int i = 1;i <= n;i++) dq.push_back(a[i]);
            for(int i = 1,w = 1;i <= n-m;i++,w <<= 1){
                if(s&w){
                    int a = dq.back();
                    dq.pop_back();
                    a = a^dq.back();
                    dq.pop_back();
                    dq.push_front(a);
                }
                else{
                    int a = dq.front();
                    dq.pop_front();
                    a = a^dq.front();
                    dq.pop_front();
                    dq.push_back(a);
                }
            }
            bool flag = 1;
            for(int i = 1;i <= m;i++){
                int a = dq.front();
                if(a!=b[i]){
                    flag = 0;
                    break;
                }
                dq.pop_front();
            }
            if(flag==0) flag = 0;
            else{
                yes();
                for(int i = 1,w = 1;i <= n-m;i++,w <<= 1){
                    putchar(min(1,(s&w))+1+'0');
                    putchar(' ');
                }
                putchar('\n');
                possible = 0;
                break;
            }
        }
        if(possible) no();
    }


    return 0;
}
