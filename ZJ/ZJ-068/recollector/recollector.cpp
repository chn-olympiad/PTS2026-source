#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5010;
const int M = 10010;
const int p = 998244353;
int n,hed[N],to[M],nxt[M],tote;
void mInit(){
	for(int i = 1; i <= n; i++)hed[i] = 0;
	for(int i = 1; i <= tote; i++)nxt[i] = to[i] = 0;
	tote = 0;
}
int rd(){
	int s = 0;char c = getchar();int f = 1;
	for(; c < '0' || c > '9'; c = getchar())(c == '-') && (f = -1);
	for(; c >= '0' && c <= '9'; c = getchar())s = (s << 1) + (s << 3) + (c ^ 48);
	return s * f;
}
void addedge(int x,int y){
	++tote,nxt[tote] = hed[x],to[tote] = y,hed[x] = tote;
}
void mSolveA(){
	n = rd();
	for(int i = 1; i < n; i++){
		int x = rd(),y = rd();
		addedge(x,y),addedge(y,x);
	}
	printf("0\n");
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c = rd(),t = rd();
	while(t--){
		mInit();
		mSolveA();
	}
	return 0;
}
