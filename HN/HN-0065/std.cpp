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
int tree[N];
void input(int u,int x){
    for(;u <= n;u += lowbit(u))tree[u] += x;
}
int query(int u){
    int ans = 0;
    for(;u;u -= lowbit(u))ans += tree[u];
    return ans;
}
int sa[N] , rnk[N] , tp[N] , t[N] , h[N];
void Sort(int sz , int n){
    f(i , 0 , sz)t[i] = 0;
    f(i , 1 , n)t[rnk[i]] ++;
    f(i , 1  ,sz)t[i] += t[i-1];
    f(i , 1 , n)sa[ t[rnk[tp[i]]] -- ] = tp[i];
} 
void SA(string s , int n){
    f(i , 1 , n)
}
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
}
/*
Win@2026SX_Day1#AK!
*/