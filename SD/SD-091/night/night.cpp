#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=305;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
}

template<typename Type>
inline void read(Type &res){
	Type x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	res=x*f;
}

int TID,T;
int n,m,a[N],b[N];

namespace Subtask1{
	void Solve(){
		for(int i=0;i<(1<<(n-m));i++){
			deque<int> q;
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=0;j<n-m;j++){
				int c=i>>j&1;
				if(!c){
					int x=q.front(); q.pop_front();
					int y=q.front(); q.pop_front();
					q.push_back(x^y);
				} 
				else{
					int x=q.back(); q.pop_back();
					int y=q.back(); q.pop_back();
					q.push_front(x^y);
				}
			}
			bool ok=1;
			for(int j=1;j<=m;j++){
				ok&=q.front()==b[j];
				q.pop_front();
			}
			if(ok){
				puts("Yes");
				for(int j=0;j<n-m;j++){
					int c=i>>j&1;
					printf("%d ",c+1);
				}
				puts("");
				return;
			}
		}
		puts("No");
	}
}

namespace Subtask2{
	void Solve(){
		int s=0;
		for(int i=1;i<=n;i++) s^=a[i];
		if(s==b[1]){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
		}	
		else puts("No");
	}
}

void Solve(){
	read(n),read(m);
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=m;i++) read(b[i]);
	if(TID<=2) Subtask1::Solve();
	else if(TID==3) Subtask2::Solve(); 
}

signed main(){
	FileIO();
	read(TID),read(T);
	while(T--) Solve();
	return 0;
}

/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3s

*/

