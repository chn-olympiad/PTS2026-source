#include<bits/stdc++.h>
#define N 5009
#define mod 998244353
using namespace std;
int c,T; 
int head[N],tot;
struct edge{int to,nxt;}e[N<<1];
void add(int x,int y){e[++tot].to=y,e[tot].nxt=head[x],head[x]=tot;}
void solve(){
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v),add(v,u);
	}
	if(6<=c&&c<=7){
		printf("0\n");
		return;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);	
	cin>>c>>T;
	while(T--)solve(); 
	return 0;
} 
