#include<bits/stdc++.h>
#define int long long
#define f(i , l , r) for(int i = l;i <= r;i ++)
#define d(i , l , r) for(int i = r;i >= l;i --)
#define pii pair<int , int>
#define fi first
#define sc second
#define lowbit(x) ((x)&-(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
using namespace std;
const int N = 5000 + 10 , M = 100 + 10;
int n , k;
string s;
bool belong(int x,int y,int n,int m){
    int rx = x ^ (1 << n) - 1 , ry = y ^ (1 << m) - 1;
    f(i , 0 , m - n){
        if((x & y) == x && (rx & ry) == rx)return 1;
        x <<= 1 , rx <<= 1;
    }
    return 0;
}
int solve(int S , int len){
    f(x , 0 , (1 << len) - 1){
        if(belong(S , x , n , len)){
			// cout << len << " " << x << "\n";
			int ans = 0;
            f(l , 0 , len){
                f(r , l + 1 , len){
                    int t = ((x & (1 << r) - 1) ^ (x & (1 << l) - 1)) >> l;
                    if(n > r - l)ans += ((t << n - (r - l)) <= S);
                    else ans += (t < (S << (r - l) - n));
                }
            }
            if(ans == k)return x;
        }
    }
    return 0;
}
void work1(){
    cin >> n >> k >> s , s = " " + s;
    int S = 0;
    f(i , 1 , n)S = (S << 1 | (s[i] == '1'));
    //cout << S << "\n";
    int ans = 0 , id = 0;
    f(i , n , 15){
        ans = solve(S , i);
        if(ans){
			id = i;
			break;
		}
    }
    if(!id)return cout << "Impossible\n" , void();
    d(i , 0 , id - 1)cout << ((ans >> i) & 1);
    cout << "\n";
}
int f[N][N] , lst[N][N];
int calc2(int x){
	x --;
	if(x < n)return x * (x + 1) / 2;
	else return x * (x + 1) / 2 - (x - n + 1) * (x - n + 2) / 2;
}
int ans[N];
void work2(){
	cin >> n >> k >> s , s = " " + s;
	if(n * (n + 1) / 2 - 1 > k || n == 1 && k != 0)return cout << "Impossible\n" , void();
	memset(f , 0 , sizeof(f));
    memset(lst , 0 , sizeof(lst));
	f(i , n , k * 2 + n){
		if(calc2(i) <= k)f[i][calc2(i)] = 1 , lst[i][calc2(i)] = 0;
		f(j , 1 , n){
			int val = calc2(j);
			f(v , val , k)if(f[i-j][v-val])f[i][v] = 1 , lst[i][v] = i-j;
		}
		if(f[i][k]){
			int u = i , v = k;
			while(u){
				//cerr << u << " " << v << "\n";
				int l = lst[u][v];
				f(j , l + 2 , u)ans[j] = 0;
				ans[l+1] = 1;
				v -= calc2(u - l) , u = l;
			}
			ans[1] = 0;
			f(j , 1 , i)cout << ans[j];cout << "\n";
			return ;
		}
	}
}
int calc3(int l,int r){
	if(l > r || n == 1)return 0;
    return (l + min(l + n - 2 , r)) * (min(l + n - 2 , r) - l + 1) / 2 + (r - min(l + n - 2 , r)) * n;
}
int g[2][M*2][N] , lstg[2][M*2][N];
void work3(){
	//cerr << "ok\n";
	cin >> n >> k >> s , s = " " + s;
	if(n * (n + 1) / 2 - 1 > k)return cout << "Impossible\n" , void();
	memset(g , 0 , sizeof(g));
    memset(lstg , 0 , sizeof(lstg));
    int lim = sqrt(k) * 2 + n;
    g[0][0][0] = 1;
	f(i , 1 , lim){
		//cerr << i << "\n";
        int ccc = calc3(1 , i);
        if(ccc <= k){
            if(i >= n)g[1][i][ccc] = 1 , lstg[1][i][ccc] = -1;
            else g[0][i][ccc] = 1 , lstg[0][i][ccc] = -1;
        }
		f(j , 0 , i - 1){
			int val = calc3(j + 2 , i) + j + 1;
			f(v , val , k)if(g[0][j][v-val])g[0][i][v] = 1 , lstg[0][i][v] = j;
            f(v , val , k)if(g[1][j][v-val])g[1][i][v] = 1 , lstg[1][i][v] = j;
            if(i - j > n)f(v , val , k)if(g[0][j][v-val])g[1][i][v] = 1 , lstg[1][i][v] = j;
		}
		if(g[1][i][k]){
			int u = i , v = k , flg = 1;
			while(u > 0){
				//cerr << u << " " << v << "\n";
				int l = lstg[flg][u][v];
				f(j , l + 2 , u)ans[j] = 1;
				ans[l+1] = 0;
				v -= calc3(l + 2 , u) + l + 1 , flg = (i - l > n ? 0 : flg) , u = l;
			}
			//cout << i << "\n";
			d(j , 1 , i)cout << ans[j];cout << "\n";
			return ;
		}
	}
	cout << "Impossible\n" , void();
}
signed main(){
	fre("string");
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int c , T;cin >> c >> T;
    while(T --){
		if(4 <= c && c <= 6)work2();
        else if(7 <= c && c <= 9)work3();
		else work1();
	}
}
/*
Win@2026SX_Day1#AK!
* 
7 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111
* 
*/
