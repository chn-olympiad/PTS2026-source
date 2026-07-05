#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=255,bit=30;
const int mod=998244353;
int __,_,n,m,cnt[bit+2],x;
deque<int> a,b;
vector<int> v;
map<deque<int>,int> mp;
inline void add(int x){
	rep(o,0,bit) if((x>>o)&1) cnt[o]++;
}
inline void del(int x){
	rep(o,0,bit) if((x>>o)&1) cnt[o]--;
}
inline int ck(){
	int m=(int)a.size()-1;
	rep(o,0,m) if(a[o]!=b[o]) return 0;
	return 1;
}
inline int dfs(int x){
	if(x>n-m) return ck();
	if(mp[a]) return 0;
	mp[a]=1;
	int t1,t2;
	rep(o,0,bit) if(cnt[o]<0 || cnt[o]&1) return 0;
	t1=a.front();a.pop_front();
	t2=a.front();a.pop_front();
	a.push_back(t1^t2),del(t1),del(t2),add(t1^t2),v.push_back(1);
	if(dfs(x+1)) return 1;
	a.pop_back(),a.push_front(t2),a.push_front(t1),add(t1),add(t2),del(t1^t2),v.pop_back();
	t1=a.back();a.pop_back();
	t2=a.back();a.pop_back();
	a.push_front(t1^t2),del(t1),del(t2),add(t1^t2),v.push_back(2);
	if(dfs(x+1)) return 1;
	a.pop_front(),a.push_back(t2),a.push_back(t1),add(t1),add(t2),del(t1^t2),v.pop_back();
	return 0;
}
inline void solve(){
	scanf("%d%d",&n,&m),mp.clear(),v.clear();
	rep(o,0,bit) cnt[o]=0;
	while(!a.empty()) a.pop_front();
	while(!b.empty()) b.pop_front();
	rep(i,1,n) scanf("%d",&x),a.push_back(x),add(x);
	rep(i,1,m) scanf("%d",&x),b.push_back(x),del(x);
	if(dfs(1)){
		puts("Yes");
		for(int x:v) printf("%d ",x);
		puts("");
	}else puts("No");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&__,&_);
	while(_--) solve();
	return 0;
}
