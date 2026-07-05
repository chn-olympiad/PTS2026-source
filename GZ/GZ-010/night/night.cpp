#include<bits/stdc++.h>
using namespace std;
const int maxn=505;
int c,T,n,m,a[maxn],b[maxn];
deque<int>ans,answer;
bool discoverans=0;
void dfs(int x){
	if(x==n-m+1){
		int i=1;
		bool flag=1;
		for(auto it:ans){
//			printf("%d ",it);
			if(it!=b[i]){
				flag=0;
				break;
			}i++;
		}
//		printf("\n");
		if(flag){
			printf("Yes\n");
			for(auto it:answer)
				printf("%d ",it);
			printf("\n");
			discoverans=1;
		}
		return;
	}int f=ans.front();
	ans.pop_front();
	int s=ans.front();
	ans.pop_front();
	ans.push_back(f^s);
	answer.push_back(1);
	dfs(x+1);
	answer.pop_back();
	ans.pop_back();
	ans.push_front(s);
	ans.push_front(f);
	if(discoverans)return;
	f=ans.back();
	ans.pop_back();
	s=ans.back();
	ans.pop_back();
	ans.push_front(f^s);
//	printf("%d %d %d\n",f,s,f^s);
	answer.push_back(2);
	dfs(x+1);
	answer.pop_back();
	ans.pop_front();
	ans.push_back(s);
	ans.push_back(f);
	if(discoverans)return;
}bool check(int x){
	while(x){
		if(x%2)return 0;
		x/=2;
	}return 1;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
		if(c==3){
			int suoyoushuyihuodehe=0;
			for(int i=1;i<=n;i++){
				suoyoushuyihuodehe^=a[i];
			}if(suoyoushuyihuodehe==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++){
					printf("2 ");
				}printf("\n");
			}else{
				printf("No\n");
			}
		}if(c==1||c==2){
			discoverans=0;
			while(!ans.empty())ans.pop_front();
			while(!answer.empty())answer.pop_front();
			for(int i=1;i<=n;i++)ans.push_back(a[i]);
			dfs(1);
			if(discoverans==0)printf("No\n");
		}
		if(c==7||c==8||c==9||c==10||c==11){
			int i=4,now=0,cnt=0;
			for(int l=4;l<=n;l++){
				now^=a[l];
				cnt++;
				if(cnt%4&&now==b[i]){
//					printf("%d %d\n",cnt,now);
					now=0;
					cnt=0;
					i++;
				}
			}if(i==m+1)printf("Yes\n");
			else printf("No\n");
		}
		else{
			int ans1=0,ans2=0;
			for(int i=1;i<=n;i++)ans1^=a[i];
			for(int i=1;i<=m;i++)ans2^=b[i];
			if(ans1!=ans2)printf("No\n");
			else printf("Yes\n");
		}
		
	}
	return 0;
}
/*
2 5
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
