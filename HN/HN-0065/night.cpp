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
const int N = 1e6 + 10;
int n , m , a[N] , b[N] , cnt[50];
void work(){
    cin >> n >> m;
    f(i , 1 , n)cin >> a[i];
    f(i , 1 , m)cin >> b[i];
    f(i , 0 , 29){
		cnt[i] = 0;
        f(j , 1 , n)cnt[i] += (a[j] >> i) & 1;
        f(j , 1 , m)cnt[i] -= (b[j] >> i) & 1;
        if(cnt[i] < 0 || cnt[i] & 1)return cout << "No\n" , void();
    }
    cout << "Yes\n";
    f(i , 1 , n - m)cout << 1 << " ";cout << "\n";
}
int ans[N] , st[N] , h , t;
bool dfs(int c){
	if(c > n - m){
		h = n * 2 , t = n + 1;
		f(i , 1 , n)st[i + n] = a[i];
		f(i , 1 , n - m){
			if(ans[i] == 2)st[--t] = st[h--] ^ st[h--];
			else st[++h] = st[t++] ^ st[t++];
		}
		//f(i , t , h)cout << st[i] << " ";cout << "\n";
		f(i , 1 , m)if(st[t+i-1] != b[i])return 0;
		return 1;
	}
	ans[c] = 1;
	if(dfs(c+1))return 1;
	else {
		ans[c] = 2;
		return dfs(c+1);
	}
}
void work1(){
	cin >> n >> m;
	f(i , 1 , n)cin >> a[i];
    f(i , 1 , m)cin >> b[i];
    if(!dfs(1))return cout << "No\n" , void();
    cout << "Yes\n";
    f(i , 1 , n - m)cout << ans[i] << " ";cout << "\n";
}
signed main(){
	fre("night");
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int c , T;cin >> c >> T;
    while(T --){
		if(1 <= c && c <= 2)work1();
		else work();
	}
}
/*
Win@2026SX_Day1#AK!
*/
