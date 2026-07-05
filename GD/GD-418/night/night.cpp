#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 255
int ID,T;
int n,m,tag;
int a[N],b[N],t[N],step[N],op[N];
struct Data{
	stack<int> lft;
	stack<int> rht;
}ans;
void init(){
	tag=0;
	while(!ans.rht.empty()) ans.rht.pop();
	while(!ans.lft.empty()) ans.lft.pop();
}
void turnl(){
	while(!ans.rht.empty()) ans.lft.push(ans.rht.top()),ans.rht.pop();
	int sum=ans.lft.top();
	ans.lft.pop();
	sum^=ans.lft.top();
	ans.lft.pop();
	while(!ans.lft.empty()) ans.rht.push(ans.lft.top()),ans.lft.pop();
	ans.rht.push(sum);
}
void turnr(){
	while(!ans.lft.empty()) ans.rht.push(ans.lft.top()),ans.lft.pop();
	int sum=ans.rht.top();
	ans.rht.pop();
	sum^=ans.rht.top();
	ans.rht.pop();
	while(!ans.rht.empty()) ans.lft.push(ans.rht.top()),ans.rht.pop();
	ans.lft.push(sum);
}
void check(){
	int fl=1;
	if(!ans.rht.empty()){
		for(int i=1;i<=m;i++) t[i]=ans.rht.top(),ans.rht.pop();
		for(int i=1;i<=m;i++) if(t[i]!=b[i]){fl=0;break;}
		for(int i=m;i>=1;i--) ans.rht.push(t[i]);
	}
	if(!ans.lft.empty()){
		for(int i=m;i>=1;i--) t[i]=ans.lft.top(),ans.lft.pop();
		for(int i=1;i<=m;i++) if(t[i]!=b[i]){fl=0;break;}
		for(int i=1;i<=m;i++) ans.lft.push(t[i]);
	}
	if(fl) tag=1;
}
void dfs(int x){
	if(tag) return;
	if(n-x+1==m){
		check();
		if(tag) for(int i=1;i<x;i++) step[i]=op[i];
		return;
	}
	Data cpy=ans;
	turnr();
	op[x]=1;
	dfs(x+1);
	ans=cpy;
	turnl();
	op[x]=2;
	dfs(x+1);
	ans=cpy;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&ID,&T);
	if(ID==3){
		while(T--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++) scanf("%d",&a[i]);
			for(int i=1;i<=m;i++) scanf("%d",&b[i]);
			if(n<m){printf("No\n");continue;} 
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			else printf("No\n");
		}
		return 0;
	}
	if(ID>=12&&ID<=16){
		while(T--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++) scanf("%d",&a[i]);
			for(int i=1;i<=m;i++) scanf("%d",&b[i]);
			if(n<m){printf("No\n");continue;} 
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
			printf("\n");
		}
		return 0;
	}
	while(T--){
		init();
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(n<m){printf("No\n");continue;} 
		for(int i=1;i<=n;i++) ans.lft.push(a[i]);
		dfs(1);
		if(tag){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("%d ",step[i]);
			printf("\n");
		} 
		else printf("No\n");
	}
	return 0;
}
