#include<bits/stdc++.h>
using namespace std;

#define int long long
#define siz(x) ((int)(x).size())
#define me(x,v) memset(x,v,sizeof(x))
#define L(i,l,r) for(int i=(l);i<=(r);i++)
#define R(i,r,l) for(int i=(r);i>=(l);i--)
#define p(a,b) pair<a,b>
#define ve(x) vector<x>
#define wr(...) printf(__VA_ARGS__)
#ifdef DGR
#define dwr(...) printf(__VA_ARGS__)
#else
#define dwr
#endif

#define el "\n"

using sint = signed;
using ll = long long;

char gc() {
	return getchar();
}
int rd() {
	int ret=0,sgn=0,c=gc();
	while(c<'0'||c>'9') {
		sgn|=(c=='-');
		c=gc();
	}
	while(c>='0'&&c<='9') {
		ret=ret*10+c-'0';
		c=gc();
	}
	return sgn?-ret:ret;
}

constexpr int N=1e6+7; 

int n,a[N],m,b[N];
deque<int> d;
ve(int) opt;

bool found;
void enm() {
	if(siz(d)==m){
		int i=0;
		for(int x:d){
			++i;
			if(x!=b[i]){
				return;
			}
		}
		found=1;
		return;
	}
	
	if(siz(d)<2){
		return;
	}
	
	int x,y;
	opt.push_back(1);
	x=d.front(),d.pop_front();
	y=d.front(),d.pop_front();
	d.push_back(x^y);
	enm(); 
	if(found){
		return;
	}
	d.pop_back();
	d.push_front(y),d.push_front(x);
	opt.pop_back();
	
	opt.push_back(2);
	x=d.back(),d.pop_back();
	y=d.back(),d.pop_back();
	d.push_front(x^y);
	enm();
	if(found){
		return;
	}
	d.pop_front();
	d.push_back(y),d.push_back(x); 
	opt.pop_back();
}

void task(){
	n=rd(),m=rd();
	d.clear();
	L(i,1,n){
		a[i]=rd();
		d.push_back(a[i]);
	}
	L(i,1,m){
		b[i]=rd();
	}
	found=0;
	opt.clear();
	enm();
	if(found){
		wr("Yes\n");
		for(int x:opt){
			wr("%lld ",x);
		}
		wr(el);
	}else{
		wr("No\n");
	}
}

sint main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	rd();
	int t=rd();
	while(t--){
		task();
	}
	return 0;
}
