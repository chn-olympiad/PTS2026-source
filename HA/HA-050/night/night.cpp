#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll in(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')f=(c=='-')?(-1):(f),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
} 
void out(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)out(x/10);
	putchar((x%10)^48);
}
const ll N=255;
int k,t,n,m;
char s1[N],s2[N];
deque<char> q;
int ans[N],cnt;
bool DFS(int i){
	if(m+i==n){
		for(int j=0;j<m;j++){
			if(s2[j]!=q[j])return 0;
		}
		return 1;
	}
	int q1=q[1],q2=q[2],q3=q[n-i],q4=q[n-i+1];
	q.pop_front();
	q.pop_front();
	q.push_back(q1^q2);
	ans[++cnt]=1;
	if(DFS(i+1))return 1;
	cnt--;
	q.pop_back();
	q.push_front(q1);
	q.push_front(q2);
	q.push_front(q3^q4);
	q.pop_back();
	q.pop_back();
	ans[++cnt]=2;
	return DFS(i+1);
}
int main(){

	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=in();t=in();
	while(t--){
		n=in();m=in();
		scanf("%s%s",s1+1,s2);
		if(DFS(1)){
			printf("Yes\n");
			for(int i=1;i<=cnt;i++)out(ans[i]),putchar(' ');
		}else{
			printf("No\n");
		}
	}
	return 0;
}

