#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i = a;i <= b;++i)
#define per(i,a,b) for(int i = b;i >= a;--i)
inline ll read(){
	ll x = 0,f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while('0' <= c && c <= '9')x = x * 10 + c - '0',c = getchar();
	return x * f;
}
void write(ll x){
	if(x < 0)x = -x;
	if(x > 9)write(x / 10);
	putchar(x % 10 + '0');
	return;
}
ll c,_;
void init(int C, int T) {
	c = C,_ = T;
    return;
}
set<ll> ed[505];
ll cnt[505],link[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	rep(i,1,m)cnt[v[i - 1]]++,cnt[u[i - 1]]++,link[u[i - 1]][v[i - 1]] = link[v[i - 1]][u[i - 1]] = 1;
	ll cnts = m;
	set<pair<ll,ll> > pq;
	rep(i,1,n)rep(j,1,n)link[i][j] = 1 - link[i][j];
	rep(i,1,n)cnt[i] = n - 1 - cnt[i];
	rep(i,1,n)pq.insert(make_pair(cnt[i],i));
	rep(i,1,n)rep(j,1,n){
		if(link[i][j]){
			ed[i].insert(j);
			ed[j].insert(i);
		}
	}
	while(1){
		set<pair<ll,ll> >::iterator it = pq.end();
		--it;
		pq.erase(*it);
		ll u = (*it).second;
		ll t = (*it).first;
		pq.insert(make_pair(t - 2,u));
		cnt[u] -= 2;
		set<ll>::iterator its = ed[u].begin();
		ll y = (*its);
		++its;
		ll z = (*its);
		if(link[y][z]){
			ed[y].erase(z);
			ed[z].erase(y);
			ed[u].erase(y);
			ed[u].erase(z);
			ed[y].erase(u);
			ed[z].erase(u);
			pq.erase(make_pair(cnt[y],y));
			pq.erase(make_pair(cnt[z],z));
			cnt[y] -= 2,cnt[z] -= 2;
			pq.insert(make_pair(cnt[y],y));
			pq.insert(make_pair(cnt[z],z));
			cnts += 3;
		}
		else{
			ed[y].insert(z);
			ed[z].insert(y);
			ed[u].erase(y);
			ed[u].erase(z);
			ed[y].erase(u);
			ed[z].erase(u);
			cnts++;
		}
		link[y][z] = 1 - link[y][z];
		link[u][z] = 1 - link[u][z];
		link[y][u] = 1 - link[y][u];
	}
	report(cnts);
}
