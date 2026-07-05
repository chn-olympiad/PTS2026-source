#include<bits/stdc++.h>
using namespace std;
const int N=260;
void file(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
}
int n,m,c,t,a[N],b[N];
void input(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
}
namespace sub1_2{
	int command=0;
	bool check(){
		deque<int>g;
		for(int i=1;i<=n;i++)g.push_back(a[i]);
		for(int i=0;i<n-m;i++){
			if((command>>i)&1){
				int a=g.front();g.pop_front();
				int b=g.front();g.pop_front();
				g.push_back(a^b);
			}
			else{
				int a=g.back();g.pop_back();
				int b=g.back();g.pop_back();
				g.push_front(a^b);
			}
		}
		for(int i=1;i<=m;i++){
			if(g.front()!=b[i])return false;
			g.pop_front();
		}
		return true;
	}
	void func(){
		for(command=0;command<(1<<(n-m));command++){
			if(check()){
				printf("Yes\n");
				for(int i=0;i<n-m;i++){
					if((command>>i)&1)printf("1 ");
					else printf("2 ");
				}
				printf("\n");
				return;
			}
		}
		printf("No\n");
	}
}
namespace sub3{
	void func(){
		int res=0;
		for(int i=1;i<=n;i++){
			res^=a[i];
		}
		if(res==b[1]){
			printf("Yes\n");
			for(int i=1;i<n;i++)printf("%d ",1);
		}
		else printf("No\n");
	}
}
int main(){
	file();
	scanf("%d%d",&c,&t);
	while(t--){
		input();
		if(c>=1 and c<=2)sub1_2::func();
		if(c==3)sub3::func();
	}
}
