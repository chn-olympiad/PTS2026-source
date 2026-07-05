#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=520;
int c,T,n,m,a[N],b[N];
deque<int> d;
int path[N];
bool flag;
inline void dfs(int stp,deque<int> q) {
	if(flag) return ;
	if(stp>n-m) {
		bool flg=1;
		deque<int> tmp=q;
		for(int i=1;i<=m;i++) {
			if(b[i]!=tmp.front()) {
				flg=0;
				break;
			}
			tmp.pop_front();
		}
		if(flg) {
			flag=1;
			printf("Yes\n");
			for(int i=1;i<stp;i++)
				printf("%lld ",path[i]);
			printf("\n");
		}
		return ;
	}
	path[stp]=1; 
	int t1=q.front();
	q.pop_front();
	int t2=q.front();
	q.pop_front();
	q.push_back(t1^t2);
	dfs(stp+1,q);
	q.pop_back();
	q.push_front(t2);
	q.push_front(t1);
	
	path[stp]=2; 
	t1=q.back();
	q.pop_back();
	t2=q.back();
	q.pop_back();
	q.push_front(t1^t2);
	dfs(stp+1,q);
	q.pop_front();
	q.push_back(t2);
	q.push_back(t1);
	return ;
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--) {
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%lld",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%lld",&b[i]);
		if(n<m) {
			printf("No\n");
			continue;
		}
		if(n==m) {
			bool fl=1;
			for(int i=1;i<=n;i++) {
				if(a[i]!=b[i])
					fl=0;
			}
			if(fl) {
				printf("Yes\n\n");
				continue;
			}
		}
		if(c<=2) {
			d.clear();
			for(int i=1;i<=n;i++)
				d.push_back(a[i]);
			flag=0;
			dfs(1,d);
			if(!flag)
				printf("No\n");
			continue;
		}
		if(c==3) {
			int yh=0;
			for(int i=1;i<=n;i++)
				yh^=a[i];
			if(yh==b[1]) {
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("1 ");
				printf("\n");
			} else printf("No\n");
			continue;
		}
		if(4<=c&&c<=6) {
			int sum=0;
			for(int i=1;i<=n;i++)
				sum^=a[i];
			bool fp=0;
			for(int i=1;i<=n;i++) {
				int tem=0;
				for(int j=i;j<=n;j++) {
					tem^=a[j];
					int s1=tem,s2=sum^tem;
					if(s1==b[1]&&s2==b[2]) {
						bool ff=1;
						if((j-i+1)%2==1)	
							ff=0;
						if(ff) {
							fp=1;
							printf("Yes\n\n");
						}
						break;
					}
					if(s1==b[2]&&s2==b[1]) {
						bool ff=1;
						if((j-i+1)%2==1)	
							ff=0;
						if(ff) {
							fp=1;
							printf("Yes\n\n");
						}
						break;
					}
				}
				if(fp)
					break;
			}
			if(!fp)
				printf("No\n");
			continue;
		}
		if(c>=7)
			printf("No\n");
	}
	return 0;
}
