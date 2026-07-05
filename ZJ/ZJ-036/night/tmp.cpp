#include<bits/stdc++.h>
#define pb push_back
using namespace std;
inline int rd(){
	int x=0,y=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')y=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*y;
}
const int N=305;
int n,m,a[N],b[N],c[N];
signed main(){
	n=rd(),m=rd();
	for(int i=1;i<=n;i++)a[i]=rd();
	for(int i=1;i<=m;i++)b[i]=rd();
	deque<int>q;
	for(int i=1;i<=n;i++)q.pb(a[i]);
	for(int i=1;i<=n-m;i++)c[i]=rd();
	for(int i=1;i<=n-m;i++){
		for(auto x:q)cout<<x<<' ';cout<<'\n';
		if(c[i]==1){
			int x=q.front(),y;
			q.pop_front();
			y=q.front();
			q.pop_front();
			q.pb(x^y);
		}else{
			int x=q.back(),y;
			q.pop_back();
			y=q.back();
			q.pop_back();
			q.push_front(x^y);
		}
	}
	for(auto x:q)cout<<x<<' ';
	return 0;
}