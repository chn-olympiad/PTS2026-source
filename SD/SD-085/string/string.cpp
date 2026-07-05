#include<bits/stdc++.h>
#include<cstdio>
#define ll long long
using namespace std;
const int N = 205;
int c,T,n,k,ls[N],l[N],lans[N],flag = -1;
ll f[3005];
char s[N];
bool TaskA = false;
bool check(int m){
	int ans = 0;
	for(int i = 1;i <= m;i++){
		int k = 1;
		bool samed = true;
		for(int j = i;j <= m;j++,k++){
			if(k > n){
				if(samed)
					break;
				else{
					ans++;
					continue;
				}
			}
			if(l[j] > ls[k])
				break;
			if(l[j] < ls[k])
				samed = false;
			if(!samed)
				ans++;
		}
	}
	if(ans == k)
		return true;
	return false;
}
void dfs(int i,bool m,int j){
	if(TaskA && i > 15)
		return;
	if(i > n*10+15)
		return;
	for(int num = 0;num <= 1;num++){
		l[i] = num;
		if(!m){
			if(l[i] == ls[j]){
				if(j == n)
					dfs(i+1,true,n);
				else
					dfs(i+1,false,j+1);
			}
			else
				dfs(i+1,false,1);
		}
		else
			dfs(i+1,true,n); 
	}
	if(!m)
		return;
	if(check(i)){
		if(flag == -1 || flag > i){
			flag = i;
			for(int r = 1;r <= i;r++)
				lans[r] = l[i];
		}
		return;
	}
} 
void taskA(){
	flag = -1;
	for(int i = 0;s[i] != '\0';i++)
		ls[i+1] = s[i]-'0';
	dfs(1,false,1);
	if(flag == -1)
		printf("Impossible\n");
	else{
		for(int i = 1;i <= flag;i++){
			printf("%d",lans[i]);
		} 
		printf("\n");
	}
} 
void taskB(){
	int now = (n+1)*n/2-1;
	if(now > k){
		printf("Impossible\n");
		return;
	}
	int need = k-now;
	for(int i = 1;i <= n;i++)
		printf("0"); 
	for(int i = 1;i <= need;i++){
		int j = i;
		while(j > 0){
			f[i]++;
			for(int r = 1;r < n;r++){
				if(r > j)
					break;
				j -= r;
				f[i]++;
			}
		}
	}
	int x = need/(n-1);
	int rx = x;
	int rn = need%(n-1);
	for(int i = 0;i <= x;i++)
		if(rx+f[rn] > i+f[need-(n-1)*i])
			rx = i,rn = need-(n-1)*i;
	for(int i = 1;i <= rx;i++)
		printf("0");
	int j = rn;
	while(j > 0){
		printf("1");
		for(int r = 1;r < n;r++){
			if(r > j)
				break;
			j -= r;
			printf("0");
		}
	}
	printf("\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	TaskA = false;
	while(T--){
		memset(f,0,sizeof f); 
		scanf("%d%d",&n,&k);
		scanf("%s",s);
		if(c == 0 || (c >= 1 && c <= 3)){
			TaskA = true;
		}
		if(c >= 4 && c <= 6){
			taskB();
			continue;
		}
		taskA();
	}
	return 0;
} 
