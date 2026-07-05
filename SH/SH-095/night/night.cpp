#include<cstdio>
#include<deque>
using namespace std;
const int N=260;
int C,_,n,m;	int a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	for(scanf("%d%d",&C,&_);_--;){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		int xa=0,xb=0;
		for(int i=1;i<=n;i++)
			xa^=a[i];
		for(int i=1;i<=m;i++)
			xb^=b[i];
		if(xa!=xb){
			puts("No");	continue;
		}
		if(m==1){
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				printf("1 ");
			puts("");	continue;
		}
		if(n-m<=16){
			bool res=false;
			for(int s=0;s<(1<<(n-m));s++){
				static int path[N];
				for(int i=0;i<n-m;i++)
					path[i]=((s>>i)&1)+1;
				deque<int> q;
				for(int i=1;i<=n;i++)
					q.push_back(a[i]);
				for(int i=0,a,b;i<n-m;i++)
					if(path[i]==1){
						a=q.front();	q.pop_front();
						b=q.front();	q.pop_front();
						q.push_back(a^b);
					}
					else{
						a=q.back();	q.pop_back();
						b=q.back();	q.pop_back();
						q.push_front(a^b);
					}
				bool flag=true;
				for(int i=1;i<=m;i++)
					if(q[i-1]!=b[i]){
						flag=false;	break;
					}
				if(flag){
					res=true;	puts("Yes");
					for(int i=0;i<n-m;i++)
						printf("%d ",path[i]);
					puts("");	break;
				}
			}
			(!res)&&(puts("No"));	continue;
		}
		puts("Yes");
		for(int i=1;i<=n-m;i++)
			printf("1 ");
		puts("");
	}
}