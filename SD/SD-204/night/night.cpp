#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(auto i=(a);i<=(b);i++)
#define REP(i,a,b) for(auto i=(a);i>=(b);i--)
#define FORK(i,a,b,k) for(auto i=(a);i<=(b);i+=(k))
#define REPK(i,a,b,k) for(auto i=(a);i>=(b);i-=(k))
typedef long long ll;
typedef pair<int,int> pii;
typedef vector<int> vi;
#define mkpr make_pair
#define mktp make_tuple
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define pc putchar
#define gc getchar()
#define pln pc(10);
template<class T>
T gcd(T a,T b){
	return !b?a:gcd(b,a%b);
}
template<class T>
T lcm(T a,T b){
	return a/gcd(a,b)*b;
}
template<class T>
void ckmx(T& a,T b){
	a=max(a,b);
}
template<class T>
void ckmn(T& a,T b){
	a=min(a,b);
}
template<class T>
void read(T& x){
	x=0;
	int f=1;
	char ch=gc;
	while(!isdigit(ch)){
		if(ch=='-')f=-1;
		ch=gc;
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=gc;
	}
	x*=f;
}
void io(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
}
const int maxn=255;
int n,m;
deque<ll> c;
void solve(int testid){
	deque<ll> a,b;
	read(n);
	read(m);
	a.resize(n),b.resize(m);
	FOR(i,0,n-1)read(a[i]);
	FOR(i,0,m-1)read(b[i]);
	if(testid<=2){
		int all=(1<<n-m)-1;
		bool ok=0;
		FOR(s,0,all){
			c=a;
			FOR(i,1,n-m){
				if(s&(1<<i-1)){
					c.eb(c[0]^c[1]);
					c.pop_front();
					c.pop_front();
				}else{
					c.push_front(c.back()^c[c.size()-2]);
					c.pop_back();
					c.pop_back();
				}
			}
			if(c==b){
				ok=1;
				puts("Yes");
				FOR(i,1,n-m){
					if(s&(1<<i-1)){
						printf("1 ");
					}else{
						printf("2 ");
					}
				}
				pln
				break;
			}
		}
		if(!ok){
			puts("No");
		}
	}else if(testid==3){
		ll s=0;
		for(auto v:a)s^=v;
		if(s==b.front()){
			puts("Yes");
			FOR(i,1,n-m)printf("1 ");
			pln
		}else{
			puts("No");
		}
	}else{
		puts("Yes");
		FOR(i,1,n-m)printf("1 ");
		pln
	}
}
int main(){
	io();
	int c,T;
	read(c);
	read(T);
	FOR(_,1,T){
		solve(c);
	}
	return 0;
}

