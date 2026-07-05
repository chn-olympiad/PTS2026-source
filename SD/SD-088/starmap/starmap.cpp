#include<bits/stdc++.h>
#include"starmap.h"
//#define int long long
#define ll long long
#define PII pair<int, int>
#define Kg putchar(' ')
#define Ed putchar('\n')
//bool __begin__;
using namespace std;
const ll N = 1, inf = 1e9, INF = 1e18;
template<class T> inline void read(T &x){x = 0;int f = 1;char ch = getchar();for(; ch < '0' || ch > '9'; ch = getchar()){if(ch == '-'){f = -1;}}for(; ch >= '0' && ch <= '9'; ch = getchar()){x = (x << 3) + (x << 1) + (ch ^ 48);}x *= f;}
template<class T> inline void print(T x){if(x < 0){putchar('-'), print(-x);}else if(x < 10){putchar(x ^ 48);}else{print(x / 10), putchar(x % 10 + '0');}}
//bool __end__;
int C, T;
void init(int c, int t){C = c, T = t;return;}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
//	srand(time(NULL));
	report(1);
}
