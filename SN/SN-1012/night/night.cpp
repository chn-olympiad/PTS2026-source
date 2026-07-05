//SN-1012 刘昱辰 西安市铁一中学
#include<bits/stdc++.h>
using namespace std;
const int MAXN=250;
int n,m,c,t,x,sum;
deque<int>a,b,ans;
bool flag;
void dfs(){
	if(flag) return;
	if(a==b){
		flag=true;
		return;
	}
	if(a.size()<=b.size()) return;
	if(a.size()>=2){
		int k1=a.front();
		a.pop_front();
		int k2=a.front();
		a.pop_front();
		a.push_back(k1^k2);
		ans.push_back(1);
		dfs();
		if(flag) return;
		ans.pop_back();
		a.pop_back();
		a.push_front(k2);
		a.push_front(k1);
		k1=a.back();
		a.pop_back();
		k2=a.back();
		a.pop_back();
		a.push_front(k1^k2);
		ans.push_back(2);
		dfs();
		if(flag) return;
		ans.pop_back();
		a.pop_front();
		a.push_back(k2);
		a.push_back(k1);
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		a.clear(),b.clear(),sum=0;
		for(int i=1;i<=n;i++) scanf("%d",&x),a.push_back(x),sum^=x;
		for(int i=1;i<=m;i++) scanf("%d",&x),b.push_back(x),sum^=x;
		if(a==b){
			printf("Yes\n\n");
			continue;
		}
		if(m>=n || sum!=0){
			printf("No\n");
			continue;
		}
		if(m==1 && sum==0){
			printf("Yes\n");
			for(int i=1;i<n;i++) printf("1 ");
			printf("\n");
			continue;
		}
		flag=false;
		dfs();
		if(flag){
			printf("Yes\n");
			while(!ans.empty()){
				printf("%d ",ans.front());
				ans.pop_front();
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	return 0;
}

