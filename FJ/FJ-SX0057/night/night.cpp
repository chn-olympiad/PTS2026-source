#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const ll N=260;
ll c,_,n,m;
bool flag;
deque<ll> a,b;
ll ud[N],top;
void solve(deque<ll> q){
	if(flag) return ;
	if((ll)q.size()==m){
		for (int i=0;i<m;i++) if(q[i]!=b[i]) return ;
		flag=true;
		puts("Yes");
		for (int i=1;i<=top;i++) printf("%lld ",ud[i]);
		puts("");
		return ;
	}
	ud[++top]=1;
	deque<ll> tmp;
	ll num1,num2;
	tmp=q;
	num1=tmp.front();
	tmp.pop_front();
	num2=tmp.front();
	tmp.pop_front();
	tmp.push_back(num1^num2);
	solve(tmp);
	top--;
	ud[++top]=2;
	tmp=q;
	num1=tmp.back();
	tmp.pop_back();
	num2=tmp.back();
	tmp.pop_back();
	tmp.push_front(num1^num2);
	solve(tmp);
	top--;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();
	_=read();
	while(_--){
		flag=false;
		n=read();
		m=read();
		while(!a.empty()) a.pop_back();
		while(!b.empty()) b.pop_back();
		top=0;
		ll x;
		for (int i=1;i<=n;i++) {
			x=read();
			a.push_back(x);
		}
		for (int i=1;i<=m;i++) {
			x=read();
			b.push_back(x);
		}
		solve(a);
		if(!flag) puts("No");
	}
}
