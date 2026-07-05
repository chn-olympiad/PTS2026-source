#include<bits/stdc++.h>
#define vi vector<int>
#define mst(a,x) memset(a,x,sizeof a)
using namespace std;
const int N=520,INF=0x3f3f3f3f;
int C;
int n,m,a[N],b[N],c[N];
namespace sol1 {
	void sol() {
		int k=n-m;
		if(n==1) {
			if(m==1&&a[1]==b[1]) {
				puts("Yes\n");
				return;
			}
			puts("No");
			return;
		}
		for(int i=0;i<1<<k;i++) {
			deque<int> q;
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=0;j<k;j++) {
				if(!(i>>j&1)) {
					int x=q.front();
					q.pop_front();
					int y=q.front();
					q.pop_front();
					q.push_back(x^y); 
				} else {
					int x=q.back();
					q.pop_back();
					int y=q.back();
					q.pop_back();
					q.push_front(x^y); 
				}
			}
			int ln=0,fg=1;
			while(q.size()) c[++ln]=q.front(),q.pop_front();
			for(int j=1;j<=m;j++) if(c[j]!=b[j]) fg=0;
			if(fg) {
				puts("Yes");
				for(int j=0;j<k;j++) printf("%d ",(i>>j&1)+1);
				puts("");
				return;
			}
		}
		puts("No");
	}
}
namespace sol2 {
	void sol() {
		int s=0;
		for(int i=1;i<=n;i++) s^=a[i];
		if(s!=b[1]) {
			puts("No");
			return;
		}
		puts("Yes");
		for(int i=1;i<n;i++) printf("1 ");
		puts("");
	}
}
//namespace sol3 {
//	int tt[N],F,s[N];
//	void chk() {
//		deque<int> q;
//		for(int j=1;j<=n;j++) q.push_back(a[j]);
//		int k=n-m;
//		for(int j=1;j<=k;j++) {
//			if(tt[j]==1) {
//				int x=q.front();
//				q.pop_front();
//				int y=q.front();
//				q.pop_front();
//				q.push_back(x^y); 
//			} else {
//				int x=q.back();
//				q.pop_back();
//				int y=q.back();
//				q.pop_back();
//				q.push_front(x^y); 
//			}
//		}
//		int ln=0,fg=1;
//		while(q.size()) c[++ln]=q.front(),q.pop_front();
//		for(int j=1;j<=m;j++) if(c[j]!=b[j]) fg=0;
//		if(fg) {
//			puts("Yes");
//			for(int j=1;j<=k;j++) printf("%d ",tt[j]);
//			puts(""),F=1;
//			return;
//		}
//	}
//	void sol() {
//		int k=n-m;
//		for(int i=1;i<=n;i++) s[i]=s[i-1]^a[i];
//		if(s[n]!=(b[1]^b[2])) return puts("No"),void();
//		for(int i=0;i<=n;i++) for(int j=0;i+j<n;j++) {
//			if((s[i]^s[n-j]^s[n])==b[1]&&j>=2) {
//				if(!i&&j>2&&j%3!=1) continue;
//				cerr<<i<<" "<<j<<"\n";
//				puts("Yes");
//				for(int j=1;j<=k;j++) printf("%d ",1);
//				puts("");
//				return;
//			}
//			if((s[i]^s[n-j]^s[n])==b[2]&&i>=2) {
//				if(!j&&i>2&&i%3!=1) continue;
//				puts("Yes");
//				for(int j=1;j<=k;j++) printf("%d ",1);
//				puts("");
//				return;
//			}
//		}
////		F=0;
////		for(int i=1;i<k;i++) {
////			tt[1]=1;
////			for(int j=2;j<=k;j++) {
////				if(j==i+1) tt[j]=tt[j-1];
////				else tt[j]=3-tt[j-1];
////			}
////			chk();
////			tt[1]=2;
////			for(int j=2;j<=k;j++) {
////				if(j==i+1) tt[j]=tt[j-1];
////				else tt[j]=3-tt[j-1];
////			}
////			chk();
////			if(F) return;
////		}
//		puts("No");
//	}
//}
void qwq() {
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=m;i++) scanf("%d",&b[i]);
	if(1<=C&&C<=2) return sol1::sol();
	if(m==1) return sol2::sol();
//	if(m==2) return sol3::sol();
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t=1;
	scanf("%d%d",&C,&t);
	while(t--) qwq();
}
/*
qwq
qwqwq
qwqwqwq

1 1
10 1
1 1 4 5 1 4 1 9 1 9
2

7 1
50 18
1 1 1 514626278 50373586 936979274 474203140 767672930 93812958 365873762 210442130 503072256 696984254 501807328 620485900 872654104 978138854 46234584 975465334 141154728 412545848 340891570 248563898 659168378 962522232 273803044 794839620 562812766 74009090 919176378 797730978 434038644 901846608 212203994 629345654 206062880 917276146 193489022 986410572 650882050 26373126 368475476 844638652 743931770 548184858 893520386 634862086 93238494 411137434 357692510
1 1 1 509633734 424009200 880239806 928888338 46234584 776924908 1060220256 635608412 10161004 484958972 206062880 1025830284 140825372 775341528 140391706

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
11 3

*/
